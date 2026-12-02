#pragma once
// Motor DSP del decodificador RTTY (sin dependencias de hardware).
//  - Demodulador FSK: dos detectores de energia (marca/espacio) con oscilador complejo + paso bajo
//  - Decodificador asincrono 5 bits Baudot (ITA2) con sincronismo por flanco del bit de inicio
//  - Analizador de espectro (banco de Goertzel con ventana Hann) y sintonia automatica
#include <math.h>
#include <stdint.h>
#include <string.h>

namespace rtty {

static const char kLetters[32] = {
  '\0','E','\n','A',' ','S','I','U','\r','D','R','J','N','F','C','K',
  'T','Z','L','W','H','Y','P','Q','O','B','G','\0','M','X','V','\0'};
static const char kFigures[32] = {
  '\0','3','\n','-',' ','\'','8','7','\r','$','4','\a',',','!',':','(',
  '5','"',')','2','#','6','0','1','9','?','&','\0','.','/',';','\0'};

static const float kBaudTable[3] = {45.45f, 50.0f, 75.0f};
static const int kShiftTable[3] = {170, 425, 850};

// ---------------------------------------------------------------------------------------------
class Demod {
 public:
  Demod() { reset(); }

  void setSampleRate(float fs) {
    fs_ = fs;
    update();
  }
  void setBaud(float baud) {
    baud_ = baud;
    update();
  }
  // lowHz/highHz: frecuencias de las dos barras. reverse=false: marca=baja, espacio=alta
  void setTones(float lowHz, float highHz, bool reverse) {
    markHz_ = reverse ? highHz : lowHz;
    spaceHz_ = reverse ? lowHz : highHz;
    update();
  }
  void setUsos(bool on) { usos_ = on; }

  void reset() {
    cm_ = 1; sm_ = 0; cs_ = 1; ss_ = 0;
    im1_ = qm1_ = im2_ = qm2_ = is1_ = qs1_ = is2_ = qs2_ = 0;
    b_ = 0; rho_ = 0; open_ = false; mark_ = true; prevMark_ = true;
    st_ = IDLE; markRun_ = 0; n_ = 0; figs_ = false; d_ = 0;
    nOk_ = nErr_ = 0;
  }

  // Procesa una muestra. Devuelve un caracter (>=0) cuando se completa uno, o -1.
  int process(float x) {
    float t = cm_ * cM_ - sm_ * sM_;
    sm_ = cm_ * sM_ + sm_ * cM_;
    cm_ = t;
    t = cs_ * cS_ - ss_ * sS_;
    ss_ = cs_ * sS_ + ss_ * cS_;
    cs_ = t;
    if ((++renorm_ & 1023) == 0) {
      float m = 1.0f / sqrtf(cm_ * cm_ + sm_ * sm_);
      cm_ *= m; sm_ *= m;
      m = 1.0f / sqrtf(cs_ * cs_ + ss_ * ss_);
      cs_ *= m; ss_ *= m;
    }
    const float xm = x * cm_, ym = x * sm_, xs = x * cs_, ys = x * ss_;
    im1_ += a_ * (xm - im1_);  qm1_ += a_ * (ym - qm1_);
    im2_ += a_ * (im1_ - im2_); qm2_ += a_ * (qm1_ - qm2_);
    is1_ += a_ * (xs - is1_);  qs1_ += a_ * (ys - qs1_);
    is2_ += a_ * (is1_ - is2_); qs2_ += a_ * (qs1_ - qs2_);
    const float pm = im2_ * im2_ + qm2_ * qm2_;
    const float ps = is2_ * is2_ + qs2_ * qs2_;
    const float tot = pm + ps;
    d_ = (pm - ps) / (tot + 1.0f);

    b_ += bA_ * (x * x - b_);
    const float rho = tot / (b_ + 1.0f);
    rho_ += rA_ * (rho - rho_);
    if (!open_ && rho_ > kOpen) open_ = true;
    if (open_ && rho_ < kClose) open_ = false;

    prevMark_ = mark_;
    if (!open_) {
      mark_ = true;
    } else if (d_ > kHyst) {
      mark_ = true;
    } else if (d_ < -kHyst) {
      mark_ = false;
    }
    ++n_;
    return uart();
  }

  // 0..1: fraccion de la potencia de audio que cae en las dos barras (indicador de ajuste)
  float fit() const {
    float f = rho_ / 0.45f;
    return f < 0 ? 0 : (f > 1 ? 1 : f);
  }
  bool squelchOpen() const { return open_; }
  bool markState() const { return mark_; }
  float dValue() const { return d_; }
  uint32_t charsOk() const { return nOk_; }
  uint32_t charsErr() const { return nErr_; }
  float bwFactor = 0.85f;  // ancho de banda de cada etapa = bwFactor * baudios

 private:
  enum St : uint8_t { IDLE, START, DATA, STOP };
  static constexpr float kOpen = 0.10f, kClose = 0.05f, kHyst = 0.10f;

  void update() {
    const float twoPi = 6.2831853f;
    cM_ = cosf(twoPi * markHz_ / fs_);
    sM_ = sinf(twoPi * markHz_ / fs_);
    cS_ = cosf(twoPi * spaceHz_ / fs_);
    sS_ = sinf(twoPi * spaceHz_ / fs_);
    a_ = 1.0f - expf(-twoPi * bwFactor * baud_ / fs_);
    bA_ = 1.0f - expf(-1.0f / (0.05f * fs_));
    rA_ = 1.0f - expf(-1.0f / (0.04f * fs_));
    spb_ = fs_ / baud_;
  }

  int uart() {
    int out = -1;
    switch (st_) {
      case IDLE:
        if (mark_) {
          if (markRun_ < 1000000) ++markRun_;
        } else {
          if (prevMark_ && markRun_ >= 0.4f * spb_) {
            st_ = START; edge_ = n_; acc_ = 0;
          }
          markRun_ = 0;
        }
        break;
      case START: {
        const float e = (float)(n_ - edge_) / spb_;
        if (e >= 0.35f && e < 0.65f) acc_ += d_;
        if (e >= 0.65f) {
          if (acc_ < 0) { st_ = DATA; bit_ = 0; bits_ = 0; acc_ = 0; }
          else { st_ = IDLE; markRun_ = 0; }
        }
        break;
      }
      case DATA: {
        const float e = (float)(n_ - edge_) / spb_;
        const float c = 1.5f + (float)bit_;
        if (e >= c - 0.25f && e < c + 0.25f) acc_ += d_;
        if (e >= c + 0.25f) {
          if (acc_ > 0) bits_ |= (uint8_t)(1u << bit_);
          ++bit_; acc_ = 0;
          if (bit_ >= 5) st_ = STOP;
        }
        break;
      }
      case STOP: {
        const float e = (float)(n_ - edge_) / spb_;
        if (e >= 6.25f && e < 6.75f) acc_ += d_;
        if (e >= 6.75f) {
          if (acc_ > 0) { out = decode(bits_); ++nOk_; markRun_ = (uint32_t)(0.6f * spb_); }
          else { ++nErr_; markRun_ = 0; }
          st_ = IDLE;
        }
        break;
      }
    }
    return out;
  }

  int decode(uint8_t code) {
    if (code == 27) { figs_ = true; return -1; }
    if (code == 31) { figs_ = false; return -1; }
    char c = figs_ ? kFigures[code] : kLetters[code];
    if (usos_ && code == 4) figs_ = false;
    if (c == '\0' || c == '\a') return -1;
    return (unsigned char)c;
  }

  float fs_ = 16000, baud_ = 45.45f, markHz_ = 2125, spaceHz_ = 2295;
  float cM_ = 1, sM_ = 0, cS_ = 1, sS_ = 0, a_ = 0.01f, bA_ = 0.001f, rA_ = 0.001f, spb_ = 350;
  float cm_, sm_, cs_, ss_;
  float im1_, qm1_, im2_, qm2_, is1_, qs1_, is2_, qs2_;
  float b_, rho_, d_;
  bool open_, mark_, prevMark_, figs_, usos_ = false;
  uint32_t renorm_ = 0, n_ = 0, edge_ = 0, markRun_ = 0, nOk_ = 0, nErr_ = 0;
  St st_ = IDLE;
  uint8_t bit_ = 0, bits_ = 0;
  float acc_ = 0;
};

// ---------------------------------------------------------------------------------------------
// Analizador de espectro: ultimas N muestras con ventana Hann, banco de Goertzel
class Spectrum {
 public:
  static constexpr int N = 1024;
  static constexpr int BINS = 152;

  void setup(float fs, float f0, float f1) {
    fs_ = fs; f0_ = f0; df_ = (f1 - f0) / (float)(BINS - 1);
    for (int i = 0; i < N; ++i) win_[i] = 0.5f - 0.5f * cosf(6.2831853f * (float)i / (float)(N - 1));
    for (int b = 0; b < BINS; ++b) coeff_[b] = 2.0f * cosf(6.2831853f * (f0_ + df_ * (float)b) / fs_);
    wr_ = 0; filled_ = 0;
  }
  void push(float x) { ring_[wr_] = x; wr_ = (wr_ + 1) & (N - 1); if (filled_ < N) ++filled_; }
  bool ready() const { return filled_ >= N; }
  float f0() const { return f0_; }
  float df() const { return df_; }
  float binFreq(int b) const { return f0_ + df_ * (float)b; }

  void compute(float *pw) {
    for (int i = 0; i < N; ++i) tmp_[i] = ring_[(wr_ + i) & (N - 1)] * win_[i];
    for (int b = 0; b < BINS; ++b) {
      const float c = coeff_[b];
      float s1 = 0, s2 = 0;
      for (int i = 0; i < N; ++i) {
        const float s0 = tmp_[i] + c * s1 - s2;
        s2 = s1; s1 = s0;
      }
      const float p = s1 * s1 + s2 * s2 - c * s1 * s2;
      pw[b] = p > 0 ? p : 0;
    }
  }

 private:
  float fs_ = 16000, f0_ = 300, df_ = 18;
  float ring_[N], win_[N], tmp_[N], coeff_[BINS];
  int wr_ = 0, filled_ = 0;
};

// Busca la pareja de picos (bajo, bajo+shift) mas fuerte. Devuelve true si hay senal.
inline bool autoTune(const float *pw, int bins, float f0, float df, float *lowHz, int *shiftIdx, float *qualityDb = nullptr) {
  // nivel de ruido: mediana aproximada (media de la mitad inferior)
  float tmp[Spectrum::BINS];
  for (int i = 0; i < bins; ++i) tmp[i] = pw[i];
  for (int i = 1; i < bins; ++i) {  // insercion (152 elementos: barato)
    float v = tmp[i]; int j = i - 1;
    while (j >= 0 && tmp[j] > v) { tmp[j + 1] = tmp[j]; --j; }
    tmp[j + 1] = v;
  }
  float noise = 0;
  for (int i = 0; i < bins / 2; ++i) noise += tmp[i];
  // la media de la mitad inferior de una distribucion exponencial es ~0.307 de la media total
  noise = (noise / (float)(bins / 2)) * 3.26f + 1e-3f;

  // espectro suavizado (3 bins) para no depender del rizado del ruido
  float sm[Spectrum::BINS];
  sm[0] = pw[0]; sm[bins - 1] = pw[bins - 1];
  for (int i = 1; i + 1 < bins; ++i) sm[i] = 0.25f * pw[i - 1] + 0.5f * pw[i] + 0.25f * pw[i + 1];

  float best = 0; int bi = -1, bs = -1;
  for (int s = 0; s < 3; ++s) {
    const int ds = (int)floorf((float)kShiftTable[s] / df + 0.5f);
    for (int i = 1; i + ds + 2 < bins; ++i) {
      if (sm[i] < sm[i - 1] || sm[i] < sm[i + 1]) continue;  // i debe ser maximo local
      // el segundo pico cae en ds +-2 bins (la frecuencia no es multiplo del bin)
      float mj = 0;
      for (int j = i + ds - 2; j <= i + ds + 2; ++j) if (j > 0 && j < bins && sm[j] > mj) mj = sm[j];
      const float sc = sm[i] < mj ? sm[i] : mj;
      if (sc > best) { best = sc; bi = i; bs = s; }
    }
  }
  if (qualityDb) *qualityDb = (bi >= 0) ? 10.0f * log10f(best / noise + 1e-9f) : -99.0f;
  if (bi < 0 || best < noise * 5.0f) return false;  // < 7 dB sobre el ruido medio: no hay senal
  // interpolacion parabolica del pico bajo
  float y0 = log10f(sm[bi - 1] + 1e-3f), y1 = log10f(sm[bi] + 1e-3f), y2 = log10f(sm[bi + 1] + 1e-3f);
  float den = y0 - 2 * y1 + y2;
  float delta = (fabsf(den) > 1e-6f) ? 0.5f * (y0 - y2) / den : 0;
  if (delta > 0.5f) delta = 0.5f;
  if (delta < -0.5f) delta = -0.5f;
  *lowHz = f0 + df * ((float)bi + delta);
  *shiftIdx = bs;
  return true;
}

}  // namespace rtty
