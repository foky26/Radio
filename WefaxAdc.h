#pragma once
// Captura de audio desde GPIO32 (ADC1_CH4) con I2S + DMA (ESP32 clasico, core Arduino 2.x).
//
// El ADC por I2S puede entregar muestras a un ritmo MUY distinto del pedido (en la placa de
// pruebas ~88 kHz en lugar de 16 kHz). Esta clase mide el ritmo real durante ~1.5 s al
// arrancar, elige un factor de diezmado entero (promedio de D muestras) y entrega muestras
// a ~16 kHz, indicando la frecuencia efectiva en fs().
//
// IMPORTANTE: mientras la captura esta activa NO se puede llamar a analogRead() en otro pin
// ADC1 (el driver I2S-ADC bloquea el ADC1).
#include <Arduino.h>
#include <driver/adc.h>
#include <driver/i2s.h>
#include <math.h>

// Formato I2S del ADC integrado (ejemplo oficial de Espressif). Si el log serie avisa de
// "formato de muestra inesperado", prueba con I2S_COMM_FORMAT_STAND_I2S.
#ifndef WEFAX_I2S_FORMAT
#define WEFAX_I2S_FORMAT I2S_COMM_FORMAT_STAND_MSB
#endif
// 11 dB: rango ~0.15..2.45 V; con la entrada polarizada a ~1.65 V es la opcion correcta.
#ifndef WEFAX_ADC_ATTEN
#define WEFAX_ADC_ATTEN ADC_ATTEN_DB_11
#endif

namespace wefax {

class AdcTap {
 public:
  static constexpr uint32_t kTargetFs = 16000;  // frecuencia objetivo tras el diezmado

  bool start() {
    if (running_) return true;
    i2s_config_t cfg = {};
    cfg.mode = static_cast<i2s_mode_t>(I2S_MODE_MASTER | I2S_MODE_RX | I2S_MODE_ADC_BUILT_IN);
    cfg.sample_rate = kTargetFs;
    cfg.bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT;
    cfg.channel_format = I2S_CHANNEL_FMT_ONLY_LEFT;
    cfg.communication_format = WEFAX_I2S_FORMAT;
    cfg.intr_alloc_flags = ESP_INTR_FLAG_LEVEL1;
    cfg.dma_buf_count = 16;   // 32 KB de DMA: aguanta ~180 ms a 88 kHz
    cfg.dma_buf_len = 1024;
    cfg.use_apll = false;
    cfg.tx_desc_auto_clear = false;
    cfg.fixed_mclk = 0;
    if (i2s_driver_install(kPort, &cfg, 0, nullptr) != ESP_OK) {
      Serial.println(F("[adc] i2s_driver_install fallo"));
      return false;
    }
    if (i2s_set_adc_mode(ADC_UNIT_1, kChannel) != ESP_OK) {
      Serial.println(F("[adc] i2s_set_adc_mode fallo"));
      i2s_driver_uninstall(kPort);
      return false;
    }
    adc1_config_width(ADC_WIDTH_BIT_12);
    adc1_config_channel_atten(kChannel, WEFAX_ADC_ATTEN);
    i2s_adc_enable(kPort);

    rdPos_ = rdLen_ = 0;
    haveCarry_ = false;
    dc_ = 0; dcInit_ = false; seen_ = bad_ = 0; warned_ = false;
    measuring_ = true; measStarted_ = false; measCount_ = 0;
    fsEff_ = 0; dec_ = 1; decAcc_ = 0; decN_ = 0;
    running_ = true;
    Serial.println(F("[adc] GPIO32 (I2S+DMA): midiendo frecuencia real de muestreo..."));
    return true;
  }

  void stop() {
    if (!running_) return;
    i2s_adc_disable(kPort);
    i2s_driver_uninstall(kPort);
    running_ = false;
  }

  bool running() const { return running_; }
  float fs() const { return fsEff_; }  // 0 mientras se mide

  // Siguiente muestra centrada en 0 (escala +-2048), o false si no hay.
  bool pop(int16_t *s) {
    if (!running_) return false;
    if (rdPos_ >= rdLen_) {
      // Refill at most once per call. During sample-rate measurement refill()
      // consumes raw DMA data but intentionally produces no decimated samples.
      // Looping here can keep the UI task draining DMA indefinitely instead of
      // returning to touch, display, and network servicing.
      if (refill() == 0 || rdLen_ == 0) return false;
    }
    *s = dout_[rdPos_++];
    return true;
  }

 private:
  static constexpr i2s_port_t kPort = I2S_NUM_0;        // el ADC integrado solo va con I2S0
  static constexpr adc1_channel_t kChannel = ADC1_CHANNEL_4;  // GPIO32
  static constexpr size_t kBlock = 512;

  size_t refill() {
    size_t n = 0;
    if (haveCarry_) { raw_[0] = carry_; n = 1; }
    size_t bytes = 0;
    if (i2s_read(kPort, raw_ + n, kBlock * sizeof(uint16_t), &bytes, 0) != ESP_OK) bytes = 0;
    n += bytes / 2;
    if (n & 1) { carry_ = raw_[n - 1]; haveCarry_ = true; --n; } else { haveCarry_ = false; }
    rdLen_ = rdPos_ = 0;
    if (n == 0) return 0;

    // palabra cruda -> muestra centrada (12 bits de dato + 4 bits de canal)
    for (size_t i = 0; i < n; ++i) {
      const float v = static_cast<float>(raw_[i] & 0x0FFF);
      if ((raw_[i] >> 12) != 4) ++bad_;  // 4 = ADC1_CH4
      ++seen_;
      if (!dcInit_) { dc_ = v; dcInit_ = true; }
      dc_ += (v - dc_) * 0.002f;          // quita la polarizacion continua
      out_[i] = static_cast<int16_t>(v - dc_);
    }
    if (!warned_ && seen_ >= 4096) {
      warned_ = true;
      if (bad_ > seen_ / 10) {
        Serial.printf("[adc] AVISO: formato de muestra inesperado (raw[0]=0x%04X). "
                      "Prueba WEFAX_I2S_FORMAT = I2S_COMM_FORMAT_STAND_I2S\n", raw_[0]);
      }
    }

    if (measuring_) {
      const uint32_t now = micros();
      if (!measStarted_) {            // el primer bloque (acumulado en el DMA) no cuenta
        measStarted_ = true; measT0_ = now; measCount_ = 0;
      } else {
        measCount_ += static_cast<uint32_t>(n);
        if (now - measT0_ >= 1500000UL) finishMeasure(now);
      }
      return n;
    }

    // diezmado por promedio de dec_ muestras
    size_t m = 0;
    for (size_t i = 0; i < n; ++i) {
      decAcc_ += out_[i];
      if (++decN_ >= dec_) {
        dout_[m++] = static_cast<int16_t>(decAcc_ / static_cast<int32_t>(dec_));
        decAcc_ = 0; decN_ = 0;
      }
    }
    rdLen_ = m;
    return n;
  }

  void finishMeasure(uint32_t nowUs) {
    const uint32_t el = nowUs - measT0_;
    const float rate = static_cast<float>(measCount_) * 1.0e6f / static_cast<float>(el);
    if (rate < 3000.0f || rate > 600000.0f) {
      Serial.printf("[adc] medida de frecuencia dudosa (%.0f Hz), repito\n", rate);
      measStarted_ = false; measCount_ = 0;
      return;
    }
    int d = static_cast<int>(rate / static_cast<float>(kTargetFs) + 0.5f);
    if (d < 1) d = 1;
    dec_ = static_cast<uint16_t>(d);
    fsEff_ = rate / static_cast<float>(dec_);
    decAcc_ = 0; decN_ = 0;
    measuring_ = false;
    Serial.printf("[adc] frecuencia real: %.0f Hz -> diezmado x%u, fs efectiva %.0f Hz\n",
                  rate, static_cast<unsigned>(dec_), fsEff_);
  }

  bool running_ = false;
  uint16_t raw_[kBlock + 2];
  int16_t out_[kBlock + 2];
  int16_t dout_[kBlock + 2];
  size_t rdPos_ = 0, rdLen_ = 0;
  uint16_t carry_ = 0;
  bool haveCarry_ = false;
  float dc_ = 0;
  bool dcInit_ = false;
  uint32_t seen_ = 0, bad_ = 0;
  bool warned_ = false;
  bool measuring_ = false, measStarted_ = false;
  uint32_t measT0_ = 0, measCount_ = 0;
  float fsEff_ = 0;
  uint16_t dec_ = 1;
  int32_t decAcc_ = 0;
  uint16_t decN_ = 0;
};

}  // namespace wefax
