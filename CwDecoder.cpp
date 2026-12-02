#include "CwDecoder.h"

#include <math.h>
#include <string.h>

#include "RttyAdc.h"

// Objeto global definido en el .ino
extern rtty::AdcTap rttyAdc;

namespace {
constexpr float kPi = 3.14159265f;
constexpr uint16_t kBlk = 32;
constexpr uint16_t kWarmBlocks = 200;   // ~0,45 s: aprende el nivel de ruido antes de decodificar

char morseLookup(uint16_t bits, uint8_t n) {
  struct Entry {
    uint16_t bits;
    uint8_t n;
    char c;
  };
  static const Entry kTab[] = {
      {0b01, 2, 'A'},    {0b1000, 4, 'B'}, {0b1010, 4, 'C'}, {0b100, 3, 'D'},   {0b0, 1, 'E'},
      {0b0010, 4, 'F'},  {0b110, 3, 'G'},  {0b0000, 4, 'H'}, {0b00, 2, 'I'},    {0b0111, 4, 'J'},
      {0b101, 3, 'K'},   {0b0100, 4, 'L'}, {0b11, 2, 'M'},   {0b10, 2, 'N'},    {0b111, 3, 'O'},
      {0b0110, 4, 'P'},  {0b1101, 4, 'Q'}, {0b010, 3, 'R'},  {0b000, 3, 'S'},   {0b1, 1, 'T'},
      {0b001, 3, 'U'},   {0b0001, 4, 'V'}, {0b011, 3, 'W'},  {0b1001, 4, 'X'},  {0b1011, 4, 'Y'},
      {0b1100, 4, 'Z'},  {0b01111, 5, '1'}, {0b00111, 5, '2'}, {0b00011, 5, '3'}, {0b00001, 5, '4'},
      {0b00000, 5, '5'}, {0b10000, 5, '6'}, {0b11000, 5, '7'}, {0b11100, 5, '8'}, {0b11110, 5, '9'},
      {0b11111, 5, '0'}, {0b010101, 6, '.'}, {0b110011, 6, ','}, {0b001100, 6, '?'},
      {0b10001, 5, '/'}, {0b100001, 6, '-'}, {0b01010, 5, '+'}, {0b111000, 6, ':'},
  };
  for (uint8_t i = 0; i < sizeof(kTab) / sizeof(kTab[0]); ++i) {
    if (kTab[i].n == n && kTab[i].bits == bits) {
      return kTab[i].c;
    }
  }
  return 0;
}
}  // namespace

void CwDecoder::begin() {}

void CwDecoder::setPitch(uint16_t hz) {
  if (hz < 400) hz = 400;
  if (hz > 1200) hz = 1200;
  pitch_ = hz;
  goCoef_ = 2.0f * cosf(2.0f * kPi * static_cast<float>(pitch_) / fs_);
}

void CwDecoder::setSampleRate(float fs) {
  if (fs < 1000.0f) {
    return;
  }
  fs_ = fs;
  dtBlk_ = static_cast<float>(kBlk) / fs_;
  setPitch(pitch_);
}

void CwDecoder::nudgePitch(int16_t delta) {
  setPitch(static_cast<uint16_t>(static_cast<int16_t>(pitch_) + delta));
}

void CwDecoder::start() {
  stop();
  setPitch(pitch_);
  env_ = 0;
  noise_ = 1.0f;
  onS_ = offS_ = 0;
  unitS_ = 0.060f;
  idle_ = true;
  trained_ = false;
  pendingN_ = 0;
  peakTone_ = 0;
  bits_ = 0;
  nBits_ = 0;
  keyed_ = false;
  q0_ = 0;
  q1_ = 0;
  blk_ = 0;
  textLen_ = 0;
  text_[0] = 0;
  wpm_ = 18;
  hasAudio_ = false;
  peakN_ = peakAcc_ = 0;
  calDone_ = false;          // se vuelve a leer la frecuencia de muestreo real de rttyAdc
  warm_ = 0;                 // calentamiento: aprender el ruido antes de aceptar marcas
  running_ = true;
  Serial.printf("[cw] RADIO  pitch %u Hz\n", pitch_);
}

void CwDecoder::stop() {
  running_ = false;
}

void CwDecoder::poll() {
  if (!running_) {
    return;
  }
  int16_t s = 0;
  uint16_t n = 0;
  const uint32_t t0 = millis();
  float q0 = q0_;
  float q1 = q1_;
  float coeff = goCoef_;

  while (n < 800 && rttyAdc.pop(&s)) {
    if (!calDone_) {         // frecuencia de muestreo efectiva medida por AdcTap
      const float f = rttyAdc.fs();
      if (f > 1000.0f) {
        setSampleRate(f);
        coeff = goCoef_;
        calDone_ = true;
        Serial.printf("[cw] decodificando a fs=%.0f Hz\n", f);
      }
    }
    const float x = static_cast<float>(s);
    if (tap_) {
      tap_(x);
    }
    const float q2 = coeff * q1 - q0 + x;
    q0 = q1;
    q1 = q2;
    ++blk_;
    const uint16_t a = static_cast<uint16_t>(s < 0 ? -s : s);
    peakAcc_ += a;
    ++peakN_;
    if (blk_ >= kBlk) {
      const float mag = q1 * q1 + q0 * q0 - coeff * q1 * q0;
      pushMag(mag < 0 ? 0 : mag, dtBlk_);
      q0 = q1 = 0;
      blk_ = 0;
    }
    ++n;
    if ((n & 127) == 0 && (millis() - t0) >= 18) {
      break;
    }
  }
  q0_ = q0;
  q1_ = q1;
  yield();
  if (peakN_ >= 400) {
    hasAudio_ = (peakAcc_ / peakN_) > 60;
    peakAcc_ = 0;
    peakN_ = 0;
  }
}

void CwDecoder::pushMag(float mag, float dt) {
  // Envolvente del tono (suavizada ~3 ms: menos falsas marcas con ruido sin perder precision a 40 WPM)
  env_ = env_ * 0.60f + mag * 0.40f;

  // Nivel de ruido: media movil mientras no hay marca (con la marca activa solo puede bajar). Antes
  // seguia los MINIMOS de la envolvente, quedaba muy por debajo de la media real y el ruido sostenido
  // se tomaba por marcas.
  if (!keyed_) {
    noise_ += 0.01f * (env_ - noise_);
  } else if (env_ < noise_) {
    noise_ = noise_ * 0.80f + env_ * 0.20f;
  }
  if (noise_ < 1.0f) {
    noise_ = 1.0f;
  }

  // Calentamiento al arrancar: noise_ empieza en 1 y tardaria casi un segundo en subir hasta el ruido
  // real, tiempo en el que el propio ruido se tomaria por una marca larga. Se aprende rapido y no se
  // decodifica nada hasta terminar.
  if (warm_ < kWarmBlocks) {
    noise_ = (warm_ == 0) ? env_ : (noise_ * 0.90f + env_ * 0.10f);
    if (noise_ < 1.0f) {
      noise_ = 1.0f;
    }
    ++warm_;
    peakTone_ = 0;
    keyed_ = false;
    onS_ = offS_ = 0;
    idle_ = true;
    return;
  }

  if (env_ > peakTone_) {
    peakTone_ = env_;
  } else {
    peakTone_ *= 0.995f;
  }

  const float absMin    = 2.0e5f;
  const float gateNoise = noise_ * 4.0f + absMin;
  const float gatePeak  = peakTone_ * 0.25f;
  const float gateOn    = (gatePeak > gateNoise) ? gatePeak : gateNoise;
  const float gateOff   = gateOn * 0.55f;

  if (peakTone_ < absMin) {
    keyed_ = false;
    onS_ = 0;
    offS_ = 0;
    idle_ = true;
    return;
  }

  bool on = keyed_ ? (env_ > gateOff) : (env_ > gateOn);
  if (on && peakTone_ > 0.0f && env_ < (peakTone_ * 0.10f)) {
    on = false;
  }

  if (!on) {
    offS_ += dt;
    // Hueco que sigue a la ultima marca registrada. Solo mientras keyed_ == false: si no, el silencio
    // que sigue a la marca siguiente (aun sin registrar) sobrescribiria el hueco real.
    if (!trained_ && pendingN_ > 0 && !keyed_) {
      pendingGap_[pendingN_ - 1] = offS_;
    }
    if (offS_ > 0.90f) {
      if (!trained_ && pendingN_ > 0) {
        trainFromPending();
      } else {
        flushChar();
      }
      if (trained_) {
        addChar(' ');   // silencio largo = fin de palabra (a <=9 WPM el hueco entre palabras supera 0,9 s)
      }
      idle_ = true;
      pendingN_ = 0;
      keyed_ = false;
      onS_ = 0;
      bits_ = 0;
      nBits_ = 0;
      return;
    }
    const float closeS = trained_ ? unitS_ * 0.38f : 0.016f;
    const float minOn  = trained_ ? unitS_ * 0.22f : 0.020f;
    if (keyed_ && offS_ > closeS) {
      if (!idle_ && onS_ >= minOn) {
        if (!trained_) {
          noteMark(onS_);
          if (pendingN_ >= 8) {
            trainFromPending();
          }
        } else {
          const bool dash = onS_ > unitS_ * 2.0f;
          if (nBits_ < 8) {
            bits_ = static_cast<uint16_t>((bits_ << 1) | (dash ? 1 : 0));
            ++nBits_;
          }
          const float u = dash ? onS_ / 3.0f : onS_;
          if (u >= 0.016f && u <= 0.160f) {
            setUnit(unitS_ * 0.70f + u * 0.30f);
          }
        }
      }
      keyed_ = false;
      onS_ = 0;
    }
    if (trained_ && offS_ > unitS_ * 2.0f && nBits_ > 0) {
      flushChar();
    }
    if (!trained_ && pendingN_ >= 4 && offS_ > 0.32f) {
      trainFromPending();
    }
    return;
  }

  if (env_ > peakTone_) {
    peakTone_ = env_;
  }
  onS_ += dt;
  if (idle_) {
    if (onS_ < 0.010f) {
      return;
    }
    idle_ = false;
    keyed_ = true;
    offS_ = 0;
    return;
  }
  if (!keyed_) {
    if (offS_ > unitS_ * 5.0f) {
      flushChar();
      addChar(' ');
    } else if (offS_ > unitS_ * 1.8f) {
      flushChar();
    }
    keyed_ = true;
    onS_ = dt;
  }
  offS_ = 0;
}

void CwDecoder::flushChar() {
  if (nBits_ == 0) {
    return;
  }
  const char c = lookup(bits_, nBits_);
  bits_ = 0;
  nBits_ = 0;
  if (c != 0) {
    addChar(c);
  }
}

void CwDecoder::addChar(char c) {
  if (c == ' ' && (textLen_ == 0 || text_[textLen_ - 1] == ' ')) {
    return;
  }
  if (textLen_ >= sizeof(text_) - 2) {
    memmove(text_, text_ + 16, textLen_ - 16);
    textLen_ = static_cast<uint8_t>(textLen_ - 16);
  }
  text_[textLen_++] = c;
  text_[textLen_] = 0;
}

char CwDecoder::lookup(uint16_t bits, uint8_t n) { return morseLookup(bits, n); }

void CwDecoder::setUnit(float u) {
  if (u < 0.018f) {
    u = 0.018f;
  }
  if (u > 0.150f) {
    u = 0.150f;
  }
  unitS_ = u;
  const int w = static_cast<int>(1.2f / unitS_ + 0.5f);
  wpm_ = static_cast<uint8_t>(w < 8 ? 8 : (w > 50 ? 50 : w));
}

void CwDecoder::noteMark(float onS) {
  if (pendingN_ >= kPending) {
    trainFromPending();
    if (trained_) {
      const bool dash = onS > unitS_ * 2.0f;
      if (nBits_ < 8) {
        bits_ = static_cast<uint16_t>((bits_ << 1) | (dash ? 1 : 0));
        ++nBits_;
      }
    }
    return;
  }
  pendingOn_[pendingN_] = onS;
  pendingGap_[pendingN_] = 0;
  ++pendingN_;
}

void CwDecoder::trainFromPending() {
  if (pendingN_ == 0) {
    trained_ = true;
    return;
  }
  float mn = pendingOn_[0];
  float mx = pendingOn_[0];
  for (uint8_t i = 1; i < pendingN_; ++i) {
    if (pendingOn_[i] < mn) {
      mn = pendingOn_[i];
    }
    if (pendingOn_[i] > mx) {
      mx = pendingOn_[i];
    }
  }
  float u = mn;
  if (mx > mn * 2.05f) {
    u = mn;
  } else if (mn > 0.090f) {
    u = mn / 3.0f;
  }
  setUnit(u);
  trained_ = true;

  bits_ = 0;
  nBits_ = 0;
  for (uint8_t i = 0; i < pendingN_; ++i) {
    const bool dash = pendingOn_[i] > unitS_ * 2.0f;
    if (nBits_ < 8) {
      bits_ = static_cast<uint16_t>((bits_ << 1) | (dash ? 1 : 0));
      ++nBits_;
    }
    const float g = pendingGap_[i];
    if (g > unitS_ * 5.0f) {
      flushChar();
      addChar(' ');
    } else if (g > unitS_ * 1.8f) {
      flushChar();
    }
  }
  pendingN_ = 0;
}