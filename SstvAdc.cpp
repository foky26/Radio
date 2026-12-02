#include "SstvAdc.h"

#include <driver/adc.h>
#include <driver/i2s.h>

#include "SstvConfig.h"

namespace sstv {

namespace {
constexpr i2s_port_t kPort = I2S_NUM_0;              // el ADC integrado solo funciona con I2S0
constexpr adc1_channel_t kChannel = ADC1_CHANNEL_4;  // GPIO32
}  // namespace

AdcTap &AdcTap::instance() {
  static AdcTap tap;
  return tap;
}

bool AdcTap::start() {
  if (running_) {
    return true;
  }
  i2s_config_t cfg = {};
  cfg.mode = static_cast<i2s_mode_t>(I2S_MODE_MASTER | I2S_MODE_RX | I2S_MODE_ADC_BUILT_IN);
  cfg.sample_rate = kFs;
  cfg.bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT;
  cfg.channel_format = I2S_CHANNEL_FMT_ONLY_LEFT;
  cfg.communication_format = SSTV_I2S_FORMAT;
  cfg.intr_alloc_flags = ESP_INTR_FLAG_LEVEL1;
  cfg.dma_buf_count = 16;   // 32 KB de DMA: aguanta ~180 ms a 88 kHz
  cfg.dma_buf_len = 1024;
  cfg.use_apll = false;
  cfg.tx_desc_auto_clear = false;
  cfg.fixed_mclk = 0;

  if (i2s_driver_install(kPort, &cfg, 0, nullptr) != ESP_OK) {
    Serial.println(F("[sstv] i2s_driver_install fallo"));
    return false;
  }
  if (i2s_set_adc_mode(ADC_UNIT_1, kChannel) != ESP_OK) {
    Serial.println(F("[sstv] i2s_set_adc_mode fallo"));
    i2s_driver_uninstall(kPort);
    return false;
  }
  adc1_config_width(ADC_WIDTH_BIT_12);
  adc1_config_channel_atten(kChannel, SSTV_ADC_ATTEN);
  i2s_adc_enable(kPort);

  rdPos_ = rdLen_ = 0;
  haveCarry_ = false;
  fix_.reset();
  measuring_ = true;
  measStarted_ = false;
  measCount_ = 0;
  fsEff_ = 0;
  dec_ = 1;
  decAcc_ = 0;
  decN_ = 0;
  running_ = true;
  Serial.println(F("[sstv] ADC GPIO32 (I2S+DMA): midiendo frecuencia real de muestreo..."));
  return true;
}

void AdcTap::stop() {
  if (!running_) {
    return;
  }
  i2s_adc_disable(kPort);  // libera el bloqueo del ADC1
  i2s_driver_uninstall(kPort);
  running_ = false;
  rdPos_ = rdLen_ = 0;
}

void AdcTap::finishMeasure(uint32_t nowUs) {
  const uint32_t el = nowUs - measT0_;
  const float rate = static_cast<float>(measCount_) * 1.0e6f / static_cast<float>(el);
  if (rate < 3000.0f || rate > 600000.0f) {  // medida absurda: repetir
    Serial.printf("[sstv] medida de frecuencia dudosa (%.0f Hz), repito\n", rate);
    measStarted_ = false;
    measCount_ = 0;
    return;
  }
  int d = static_cast<int>(rate / static_cast<float>(kFs) + 0.5f);
  if (d < 1) {
    d = 1;
  }
  dec_ = static_cast<uint16_t>(d);
  fsEff_ = rate / static_cast<float>(dec_);
  decAcc_ = 0;
  decN_ = 0;
  fix_.setSwapDetect(dec_ == 1);
  measuring_ = false;
  Serial.printf("[sstv] frecuencia real del ADC: %.0f Hz -> diezmado x%u, fs efectiva %.0f Hz\n",
                rate, static_cast<unsigned>(dec_), fsEff_);
}

size_t AdcTap::refill() {
  size_t n = 0;
  if (haveCarry_) {
    raw_[0] = carry_;
    n = 1;
  }
  size_t bytes = 0;
  // timeout 0: devuelve solo lo que ya haya en el DMA
  if (i2s_read(kPort, raw_ + n, kBlock * sizeof(uint16_t), &bytes, 0) != ESP_OK) {
    bytes = 0;
  }
  n += bytes / 2;
  if (n & 1) {  // numero par de muestras (necesario para detectar parejas)
    carry_ = raw_[n - 1];
    haveCarry_ = true;
    --n;
  } else {
    haveCarry_ = false;
  }
  rdLen_ = rdPos_ = 0;
  if (n == 0) {
    return 0;
  }
  fix_.process(raw_, n, out_);

  if (measuring_) {
    const uint32_t now = micros();
    if (!measStarted_) {          // el primer bloque (acumulado en el DMA) no cuenta
      measStarted_ = true;
      measT0_ = now;
      measCount_ = 0;
    } else {
      measCount_ += static_cast<uint32_t>(n);
      if (now - measT0_ >= 1500000UL) {
        finishMeasure(now);
      }
    }
    return n;
  }

  // diezmado por promedio de dec_ muestras
  size_t m = 0;
  for (size_t i = 0; i < n; ++i) {
    decAcc_ += out_[i];
    if (++decN_ >= dec_) {
      dout_[m++] = static_cast<int16_t>(decAcc_ / static_cast<int32_t>(dec_));
      decAcc_ = 0;
      decN_ = 0;
    }
  }
  rdLen_ = m;
  return n;
}

bool AdcTap::pop(int16_t *s) {
  if (!running_) {
    return false;
  }
  for (;;) {
    if (rdPos_ < rdLen_) {
      *s = dout_[rdPos_++];
      return true;
    }
    if (refill() == 0) {
      return false;
    }
  }
}

}  // namespace sstv
