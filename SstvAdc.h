#pragma once
// Captura de audio desde GPIO32 (ADC1_CH4) con I2S + DMA (ESP32 clasico, core Arduino 2.x).
// IMPORTANTE: mientras esta captura esta activa NO se puede llamar a analogRead() en ningun
// otro pin ADC1 (el driver I2S-ADC bloquea el ADC1). SstvScreen() ya lo respeta.
#include <Arduino.h>
#include <math.h>

namespace sstv {

// Convierte las palabras crudas del DMA (12 bits de ADC + 4 bits de canal) en muestras
// centradas en 0. Ademas detecta si el driver entrega las muestras intercambiadas por
// parejas (fallo conocido del I2S mono en algunas versiones del core) y lo corrige.
class RawFixer {
 public:
  void reset() {
    detect_ = false;
    swapped_ = false;
    dc_ = 0;
    dcInit_ = false;
    votesSwap_ = votesNorm_ = 0;
    seen_ = bad_ = 0;
    warned_ = false;
  }
  bool swapped() const { return swapped_; }
  // La deteccion de parejas intercambiadas solo tiene sentido a ~16 kHz (sin diezmado)
  void setSwapDetect(bool on) {
    detect_ = on;
    votesSwap_ = votesNorm_ = 0;
    if (!on) {
      swapped_ = false;
    }
  }

  // n debe ser PAR y <= kMax
  void process(const uint16_t *raw, size_t n, int16_t *out) {
    if (n > kMax) {
      n = kMax;
    }
    float *v = v_;   // buffer miembro: evita 2 KB de pila
    for (size_t i = 0; i < n; ++i) {
      v[i] = static_cast<float>(raw[i] & 0x0FFF);
      if ((raw[i] >> 12) != 4) {  // 4 = ADC1_CH4 (GPIO32)
        ++bad_;
      }
      ++seen_;
    }
    if (!warned_ && seen_ >= 2048) {
      warned_ = true;
      if (bad_ > seen_ / 10) {
        Serial.printf("[sstv] AVISO: formato de muestra inesperado (raw[0]=0x%04X). "
                      "Prueba SSTV_I2S_FORMAT en SstvConfig.h\n", raw[0]);
      }
    }

    // Suavidad del flujo: un tono limpio da diferencias pequenas entre muestras consecutivas
    // en el orden correcto, y grandes si las parejas estan intercambiadas.
    float mean = 0, rms = 0;
    float e = 0, dO = 0, dS = 0;
    if (detect_) {
      for (size_t i = 0; i < n; ++i) {
        mean += v[i];
      }
      mean /= static_cast<float>(n);
      for (size_t i = 0; i < n; ++i) {
        const float d = v[i] - mean;
        e += d * d;
      }
      rms = sqrtf(e / static_cast<float>(n));
    }
    if (detect_ && rms > 25.0f && n >= 8) {
      float prevO = v[0], prevS = v[1];
      for (size_t i = 1; i < n; ++i) {
        dO += fabsf(v[i] - prevO);
        prevO = v[i];
        const float si = (i & 1) ? v[i - 1] : v[i + 1];
        dS += fabsf(si - prevS);
        prevS = si;
      }
      const float ratio = dS / (dO + 1e-3f);
      if (ratio < 0.8f) {
        ++votesSwap_;
      } else if (ratio > 1.25f) {
        ++votesNorm_;
      }
      if (votesSwap_ >= 6 && !swapped_) {
        swapped_ = true;
        votesSwap_ = votesNorm_ = 0;
        Serial.println(F("[sstv] muestras del ADC intercambiadas por parejas: corregido"));
      } else if (votesNorm_ >= 6 && swapped_) {
        swapped_ = false;
        votesSwap_ = votesNorm_ = 0;
        Serial.println(F("[sstv] orden de muestras normal"));
      }
      if (votesSwap_ > 50) votesSwap_ = 50;
      if (votesNorm_ > 50) votesNorm_ = 50;
    }

    if (!dcInit_) {
      dc_ = v[0];
      dcInit_ = true;
    }
    for (size_t i = 0; i < n; ++i) {
      const float x = swapped_ ? ((i & 1) ? v[i - 1] : v[i + 1]) : v[i];
      dc_ += (x - dc_) * 0.002f;  // quita la polarizacion continua (~5 Hz de corte a 16 kHz)
      out[i] = static_cast<int16_t>(x - dc_);
    }
  }

  static constexpr size_t kMax = 520;

 private:
  float v_[kMax];
  float dc_ = 0;
  bool dcInit_ = false;
  bool swapped_ = false;
  bool detect_ = false;
  uint8_t votesSwap_ = 0, votesNorm_ = 0;
  uint32_t seen_ = 0, bad_ = 0;
  bool warned_ = false;
};

// El ADC por I2S puede entregar muestras a un ritmo MUY distinto del pedido (en tu placa ~88 kHz
// en lugar de 16 kHz). AdcTap mide el ritmo real durante ~1.5 s al arrancar, elige un factor de
// diezmado entero (promedio de D muestras, que ademas mejora la relacion senal/ruido) y entrega
// al decodificador muestras a ~16 kHz, indicando la frecuencia efectiva en fs().
class AdcTap {
 public:
  static constexpr uint32_t kFs = 16000;  // frecuencia objetivo para el decodificador (Hz)

  static AdcTap &instance();
  bool start();           // instala I2S-ADC y empieza a muestrear
  void stop();            // para y libera el ADC1 (analogRead vuelve a funcionar)
  bool pop(int16_t *s);   // siguiente muestra (centrada en 0) o false si no hay
  bool running() const { return running_; }
  float fs() const { return fsEff_; }   // frecuencia efectiva de las muestras entregadas (0 = midiendo)

 private:
  size_t refill();
  void finishMeasure(uint32_t nowUs);
  static constexpr size_t kBlock = 512;
  bool running_ = false;
  uint16_t raw_[kBlock + 2];
  int16_t out_[kBlock + 2];
  int16_t dout_[kBlock + 2];
  size_t rdPos_ = 0;
  size_t rdLen_ = 0;
  uint16_t carry_ = 0;
  bool haveCarry_ = false;
  RawFixer fix_;

  bool measuring_ = false;
  bool measStarted_ = false;
  uint32_t measT0_ = 0;
  uint32_t measCount_ = 0;
  float fsEff_ = 0;
  uint16_t dec_ = 1;
  int32_t decAcc_ = 0;
  uint16_t decN_ = 0;
};

}  // namespace sstv
