#pragma once
// Motor DSP del decodificador WeFax (radiofax meteorologico). Sin dependencias de hardware.
//
//  Senal: subportadora FM en audio, negro = 1500 Hz, blanco = 2300 Hz (centro 1900 Hz).
//  Estructura de una transmision:
//    1) tono de inicio: 300 Hz (IOC 576) o 675 Hz (IOC 288), ~5 s  (AM sobre negro/blanco)
//    2) fasado: lineas blancas con un pulso negro del 5 % al principio de cada linea (~30 s)
//    3) imagen: lineas de 60 / 90 / 120 / 240 por minuto; pixeles por linea = pi * IOC
//    4) tono de fin: 450 Hz, ~5 s
//
//  Funcionamiento:
//    - Dos demoduladores FM (mezcla a 1900 Hz + paso bajo + derivada de fase): uno estrecho para
//      la imagen y los pulsos, y uno ancho para los tonos de inicio/fin (negro<->blanco rapido)
//    - Detector de tonos con banco de Goertzel (tolera +-2.4 % de error en la frecuencia de
//      muestreo y la corrige con el tono de inicio)
//    - Detector de pulsos de fasado -> bloqueo de la linea (LPM, fase y reloj): PLL durante el
//      fasado y ajuste por regresion de todos los pulsos al empezar la imagen
//    - Cada linea se reduce a 320 columnas por promedio en el tiempo; varias lineas se promedian
//      en una fila (pi*IOC/320 lineas por fila) para conservar la proporcion de la imagen
//    - Durante la imagen, la correlacion entre lineas consecutivas corrige la inclinacion
//      (deriva del reloj) automaticamente
//  Valores por defecto: 120 LPM, IOC 576.
#include <math.h>
#include <stdint.h>
#include <string.h>
#include <Arduino.h>

namespace wefax {

static const int COLS = 320;

// MANUAL image-clock calibration. Positive values lengthen the line period;
// negative values shorten it. The previous +200 ppm adjustment worsened the
// clockwise lean, so the correction is now applied in the opposite direction.
// AUTO is deliberately not affected by this calibration.
static const double kManualImageClockBiasPpm = -200.0;

struct RowMsg {
uint16_t y;
bool final;
uint8_t px[COLS];
};

// atan2 rapido (error < 1e-4 rad)
inline float fastAtan2(float y, float x) {
const float ax = x < 0 ? -x : x, ay = y < 0 ? -y : y;
const float mx = ax > ay ? ax : ay, mn = ax > ay ? ay : ax;
const float a = mn / (mx + 1e-20f);
const float s = a * a;
float r = ((-0.0464964749f * s + 0.15931422f) * s - 0.327622764f) * s * a + a;
if (ay > ax) r = 1.57079637f - r;
if (x < 0) r = 3.14159274f - r;
if (y < 0) r = -r;
return r;
}

class Decoder {
public:
enum State : uint8_t { IDLE = 0, STARTTONE, PHASING, IMAGE, STOPPED, WAIT_SYNC };
static const int kDefaultLpm = 120;
static const int kDefaultIoc = 576;

Decoder() { reset(); }

// frecuencia de muestreo (Hz) de las muestras que se entregan a process()
void setSampleRate(float fs) {
fsBase_ = fs;
fsScale_ = 1.0f;
applyFs();
}

// ---- configuracion (valores elegidos por el usuario) ----
void setLpm(int lpm) { userLpm_ = lpm; if (!locked_) { lpm_ = lpm; if (state_ == IMAGE || state_ == WAIT_SYNC) applyPeriod(); } }
void setIoc(int ioc) { userIoc_ = ioc; if (!locked_) ioc_ = ioc; }
void setAuto(bool a) { auto_ = a; }
void setAutoSlant(bool a) { autoSlant_ = a; }
int lpm() const { return lpm_; }
int ioc() const { return ioc_; }
bool autoMode() const { return auto_; }

void reset() {
state_ = IDLE;
locked_ = false;
manualSync_ = false;
lpm_ = userLpm_ = kDefaultLpm;
ioc_ = userIoc_ = kDefaultIoc;
c_ = 1; s_ = 0;
i1_ = q1_ = i2_ = q2_ = pI_ = pQ_ = 0;
wi1_ = wq1_ = wi2_ = wq2_ = wpI_ = wpQ_ = 0;
fSm_ = 1900; g_ = 127; gP_ = 127; gDc_ = 127;
afc_ = 0; wMean_ = 2300; bMean_ = 1500; wN_ = bN_ = 0; gOff_ = 1500; gSpan_ = 800;
wfMean_ = 1900; hiSum_ = loSum_ = 0; hiN_ = loN_ = 0;
tNow_ = 0; T_ = 0.5; lineStart_ = 0; trimPpm_ = 0; autoTrimPpm_ = 0;
clearLineAcc();
resetTones();
inWhite_ = inBlack_ = inPulse_ = false;
whiteDur_ = blackDur_ = 0;
whiteEnd_ = blackEnd_ = -10;
whiteStart_ = blackStart_ = tf_ = 0;
pulseIsBlack_ = true;
evCount_ = 0; evHead_ = 0;
for (int i = 0; i < kEv; ++i) ev_[i].used = true;
phLines_ = 0; miss_ = 0; pendingValid_ = false; phIdx_ = 0; phN_ = 0;
imgLine_ = 0; curRow_ = -1; rowN_ = 0; qH_ = qT_ = 0;
memset(rowSum_, 0, sizeof(rowSum_));
resetSlant();
toneKind_ = 0;
setT(60.0 / lpm_);
}

// Start manual reception by acquiring the same phasing sequence used by AUTO.
// The selected LPM/IOC are kept; START is not treated as an arbitrary line boundary.
void startManual() {
manualSync_ = true;
locked_ = false;
lpm_ = userLpm_;
ioc_ = userIoc_;
state_ = WAIT_SYNC;
setT(60.0 / lpm_ * (1.0 + trimPpm_ * 1e-6));
lineStart_ = tNow_;
clearImage();
clearLineAcc();
resetSlant();
qH_ = qT_ = 0;
evHead_ = evCount_ = 0;
for (int i = 0; i < kEv; ++i) ev_[i].used = true;
phLines_ = miss_ = phIdx_ = phN_ = 0;
pendingValid_ = false;
inWhite_ = inBlack_ = inPulse_ = false;
whiteDur_ = blackDur_ = 0;
whiteEnd_ = blackEnd_ = -10;
whiteStart_ = blackStart_ = tf_ = tNow_;
pulseIsBlack_ = true;
}
void stopRx() {
  if (state_ == IMAGE) finishImage();
  else { state_ = IDLE; restoreUser(); }
}
void clearImage() {
imgLine_ = 0; curRow_ = -1; rowN_ = 0;
memset(rowSum_, 0, sizeof(rowSum_));
}
// Ajuste fino manual de la inclinacion (ppm sobre el periodo de linea)
void trim(float ppm) {
trimPpm_ += ppm;
setT(T_ * (1.0 + (double)ppm * 1e-6));
}
float trimPpm() const { return trimPpm_; }
float autoTrimPpm() const { return autoTrimPpm_; }
// Restablece el ajuste de inclinacion para empezar una imagen nueva desde cero.
void resetTrim() {
trimPpm_ = 0.0f;
autoTrimPpm_ = 0.0f;
setT(60.0 / lpm_);
resetSlant();
}
// El borde izquierdo real de la imagen esta ahora en la columna 'col': desplaza la fase
void shiftPhaseCols(int col) {
if (state_ != IMAGE && state_ != PHASING) return;
lineStart_ += (double)col / COLS * T_;
havePrev_ = false;
}

// ---- proceso ----
void process(float x) {
tNow_ += dt_;

// oscilador local a 1900 Hz
float t = c_ * cD_ - s_ * sD_;
s_ = c_ * sD_ + s_ * cD_;
c_ = t;
if ((++renorm_ & 1023) == 0) {
  const float m = 1.0f / sqrtf(c_ * c_ + s_ * s_);
  c_ *= m; s_ *= m;
}
const float i = x * c_, q = -x * s_;

// demodulador estrecho (imagen, pulsos): 450 Hz, suavizado 1200 Hz
i1_ += a_ * (i - i1_);  q1_ += a_ * (q - q1_);
i2_ += a_ * (i1_ - i2_); q2_ += a_ * (q1_ - q2_);
const float det = pI_ * q2_ - pQ_ * i2_;
const float mag = pI_ * i2_ + pQ_ * q2_;
pI_ = i2_; pQ_ = q2_;
float f = 1900.0f + fastAtan2(det, mag + 1e-3f) * (fs_ * 0.15915494f);
if (f < 900.0f) f = 900.0f;
if (f > 2900.0f) f = 2900.0f;
fSm_ += aS_ * (f - fSm_);
float g = (fSm_ - gOff_) * (255.0f / gSpan_);
if (g < 0) g = 0;
if (g > 255) g = 255;
g_ = g;

// demodulador ancho (tonos de inicio/fin: negro<->blanco a 300-675 Hz): 1000 Hz
wi1_ += aW_ * (i - wi1_);  wq1_ += aW_ * (q - wq1_);
wi2_ += aW_ * (wi1_ - wi2_); wq2_ += aW_ * (wq1_ - wq2_);
const float wdet = wpI_ * wq2_ - wpQ_ * wi2_;
const float wmag = wpI_ * wi2_ + wpQ_ * wq2_;
wpI_ = wi2_; wpQ_ = wq2_;
float wf = 1900.0f + fastAtan2(wdet, wmag + 1e-3f) * (fs_ * 0.15915494f);
if (wf < 900.0f) wf = 900.0f;
if (wf > 2900.0f) wf = 2900.0f;
float gw = (wf - gOff_) * (255.0f / gSpan_);
if (gw < 0) gw = 0;
if (gw > 255) gw = 255;

toneDetect(gw, wf);
pulseDetect(g);

if (state_ == PHASING) {
  // niveles blanco/negro del fasado para calibrar offset y escala
  if (g > 200.0f) { wMean_ += 0.002f * (fSm_ - wMean_); ++wN_; }
  else if (g < 55.0f) { bMean_ += 0.004f * (fSm_ - bMean_); ++bN_; }
}
if (state_ == PHASING || state_ == IMAGE) lineSample(g);


}

bool takeRow(RowMsg *m) {
portENTER_CRITICAL(&mux_);
if (qH_ == qT_) {
portEXIT_CRITICAL(&mux_);
return false;
}
*m = q_[qH_];
qH_ = (qH_ + 1) % kQ;
portEXIT_CRITICAL(&mux_);
return true;
}

// ---- estado para la interfaz ----
State state() const { return state_; }
bool locked() const { return locked_; }
float freqHz() const { return fSm_; }
float whiteHz() const { return wMean_; }
float blackHz() const { return bMean_; }
float afcHz() const { return afc_; }
int phasingLines() const { return phLines_; }
uint32_t imageLines() const { return imgLine_; }
int currentRow() const { return curRow_; }
uint8_t toneKind() const { return toneKind_; }   // 0 ninguno, 1 inicio 300, 2 inicio 675, 3 fin 450
float toneRho(int k) const { return (k >= 0 && k < 3) ? rho_[k] : 0; }
int pulseEvents() const { return evCount_; }
float periodS() const { return (float)T_; }
float linesPerRow() const { return 3.14159265f * (float)ioc_ / COLS; }
float sampleRateUsed() const { return fs_; }

private:
static const int kEv = 16;
static const int kQ = 6;
static const int kBank = 7;
static const int kPh = 160;
struct Ev { double t; float w; bool used; };

portMUX_TYPE mux_ = portMUX_INITIALIZER_UNLOCKED;

void applyFs() {
fs_ = fsBase_ * fsScale_;
dt_ = 1.0 / (double)fs_;
update();
}

void update() {
const float twoPi = 6.2831853f;
cD_ = cosf(twoPi * 1900.0f / fs_);
sD_ = sinf(twoPi * 1900.0f / fs_);
a_ = 1.0f - expf(-twoPi * 450.0f / fs_);
aW_ = 1.0f - expf(-twoPi * 1000.0f / fs_);
aS_ = 1.0f - expf(-twoPi * 1200.0f / fs_);
aP_ = 1.0f - expf(-1.0f / (0.0012f * fs_));
aDc_ = 1.0f - expf(-1.0f / (0.03f * fs_));
aMean_ = 1.0f - expf(-1.0f / (0.015f * fs_));
blkN_ = (int)(0.2f * fs_ + 0.5f);
static const float tf[3] = {300.0f, 450.0f, 675.0f};
for (int k = 0; k < 3; ++k)
for (int b = 0; b < kBank; ++b)
gc_[k][b] = 2.0f * cosf(twoPi * tf[k] * (1.0f + 0.008f * (float)(b - 3)) / fs_);
}

void setT(double T) {
T_ = T;
colsPerSec_ = COLS / T_;
}
void applyPeriod() { setT(60.0 / lpm_ * (1.0 + trimPpm_ * 1e-6)); }
void restoreUser() { lpm_ = userLpm_; ioc_ = userIoc_; locked_ = false; manualSync_ = false; }
void resetGoertzel() {
memset(gs1_, 0, sizeof(gs1_));
memset(gs2_, 0, sizeof(gs2_));
eAcc_ = 0; nBlk_ = 0;
}
void resetTones() {
resetGoertzel();
for (int k = 0; k < 3; ++k) { cnt_[k] = 0; rho_[k] = 0; mEst_[k] = 1.0f; }
}
void clearLineAcc() {
memset(colSum_, 0, sizeof(colSum_));
memset(colN_, 0, sizeof(colN_));
}
void resetSlant() {
havePrev_ = false; slantLines_ = 0; slantN_ = 0; slantAcc_ = 0;
}

// ---------------- tonos de inicio / fin ----------------
void toneDetect(float g, float wf) {
const float hp = g - gDc_;
gDc_ += aDc_ * (g - gDc_);
// niveles negro/blanco medidos con el tono de inicio (conmuta entre ambos): medias de las
// muestras por encima / por debajo de la media movil
wfMean_ += aMean_ * (wf - wfMean_);
if (wf > wfMean_) { hiSum_ += wf; ++hiN_; } else { loSum_ += wf; ++loN_; }
for (int k = 0; k < 3; ++k)
for (int b = 0; b < kBank; ++b) {
const float s0 = hp + gc_[k][b] * gs1_[k][b] - gs2_[k][b];
gs2_[k][b] = gs1_[k][b];
gs1_[k][b] = s0;
}
eAcc_ += hp * hp;
if (++nBlk_ >= blkN_) endBlock();
}

void endBlock() {
const float N = (float)nBlk_;
const float sigma = sqrtf(eAcc_ / N);
sigma_ = sigma;
bool hit[3];
for (int k = 0; k < 3; ++k) {
float p[kBank];
int bm = 0;
for (int b = 0; b < kBank; ++b) {
p[b] = gs1_[k][b] * gs1_[k][b] + gs2_[k][b] * gs2_[k][b] - gc_[k][b] * gs1_[k][b] * gs2_[k][b];
if (p[b] > p[bm]) bm = b;
}
const float rho = p[bm] / (N * eAcc_ + 1e-3f);
rho_[k] = rho;
hit[k] = (rho > 0.1f && sigma > 8.0f);
// multiplicador de frecuencia aparente (interpolacion parabolica entre bins)
float m = 1.0f + 0.008f * (float)(bm - 3);
if (bm > 0 && bm < kBank - 1) {
const float den = p[bm - 1] - 2.0f * p[bm] + p[bm + 1];
if (den < -1e-6f) {
float d = 0.5f * (p[bm - 1] - p[bm + 1]) / den;
if (d > 0.5f) d = 0.5f;
if (d < -0.5f) d = -0.5f;
m += 0.008f * d;
}
}
mEst_[k] = m;
if (hit[k]) { if (cnt_[k] < 100) ++cnt_[k]; } else cnt_[k] = 0;
}
const float hiSum = hiSum_, loSum = loSum_;
const int hiN = hiN_, loN = loN_;
hiSum_ = loSum_ = 0; hiN_ = loN_ = 0;
resetGoertzel();
toneKind_ = cnt_[0] >= 2 ? 1 : (cnt_[2] >= 2 ? 2 : (cnt_[1] >= 2 ? 3 : 0));

if (auto_ && (state_ == IDLE || state_ == STOPPED)) {
  if (cnt_[0] >= 3) { state_ = STARTTONE; ioc_ = 576; startAge_ = 0; }
  else if (cnt_[2] >= 3) { state_ = STARTTONE; ioc_ = 288; startAge_ = 0; }
}
if (state_ == STARTTONE) {
  startAge_ += 0.2f;
  if (startAge_ > 25.0f) { state_ = IDLE; restoreUser(); }
  // el tono de inicio conmuta entre negro y blanco: calibra los niveles aunque la radio este desafinada
  if ((cnt_[0] >= 2 || cnt_[2] >= 2) && hiN > 200 && loN > 200) {
    const float hi = hiSum / (float)hiN, lo = loSum / (float)loN;
    float span = hi - lo;
    if (span > 450.0f && span < 1100.0f) {
      if (span < 500.0f) span = 500.0f;
      if (span > 1000.0f) span = 1000.0f;
      gOff_ += 0.4f * (lo - gOff_);
      gSpan_ += 0.4f * (span - gSpan_);
      afc_ = gOff_ - 1500.0f;
    }
  }
  // el tono de inicio es exactamente 300/675 Hz: sirve para calibrar la frecuencia de muestreo
  const int kt = cnt_[0] >= 3 ? 0 : (cnt_[2] >= 3 ? 2 : -1);
  if (kt >= 0 && fabsf(mEst_[kt] - 1.0f) > 0.01f) {
    fsScale_ *= powf(1.0f / mEst_[kt], 0.5f);
    if (fsScale_ > 1.03f) fsScale_ = 1.03f;
    if (fsScale_ < 0.97f) fsScale_ = 0.97f;
    applyFs();
  }
} else if (state_ == IMAGE) {
  if (cnt_[1] >= 3 && auto_) finishImage();   // tono de fin de 450 Hz
}


}

// ---------------- pulsos de fasado ----------------
void pulseDetect(float g) {
  gP_ += aP_ * (g - gP_);

  // Track long white and black runs. Stations can send either a black pulse
  // in a white phasing line or a white gap in a black phasing line.
  if (gP_ > 170.0f) {
    if (!inWhite_) { inWhite_ = true; whiteStart_ = tNow_; }
  } else if (inWhite_ && gP_ < 150.0f) {
    inWhite_ = false;
    whiteDur_ = tNow_ - whiteStart_;
    whiteEnd_ = tNow_;
  }

  if (gP_ < 100.0f) {
    if (!inBlack_) { inBlack_ = true; blackStart_ = tNow_; }
  } else if (inBlack_ && gP_ > 155.0f) {
    inBlack_ = false;
    blackDur_ = tNow_ - blackStart_;
    blackEnd_ = tNow_;
  }

  if (!inPulse_) {
    // Short black mark after a long white run.
    if (gP_ < 100.0f && whiteDur_ >= 0.06 && (tNow_ - whiteEnd_) < 0.02) {
      inPulse_ = true;
      pulseIsBlack_ = true;
      tf_ = tNow_;
      whiteDur_ = 0;
    }
    // Short white gap after a long black run (opposite phasing polarity).
    else if (gP_ > 170.0f && blackDur_ >= 0.06 && (tNow_ - blackEnd_) < 0.02) {
      inPulse_ = true;
      pulseIsBlack_ = false;
      tf_ = tNow_;
      blackDur_ = 0;
    }
  } else {
    const bool pulseEnded = pulseIsBlack_ ? (gP_ > 155.0f) : (gP_ < 100.0f);
    if (pulseEnded) {
      inPulse_ = false;
      const double w = tNow_ - tf_;
      if (w >= 0.005 && w <= 0.15) {
        // t is the pulse centre. In the phasing signal this centre marks the
        // seam between consecutive fax lines.
        pushEvent(0.5 * (tf_ + tNow_), (float)w);
      }
    }
  }
}

void pushEvent(double t, float w) {
ev_[evHead_ % kEv].t = t;
ev_[evHead_ % kEv].w = w;
ev_[evHead_ % kEv].used = false;
++evHead_;
if (evCount_ < kEv) ++evCount_;
const bool autoAcquire = auto_ && (state_ == IDLE || state_ == STARTTONE || state_ == STOPPED);
const bool manualAcquire = manualSync_ && state_ == WAIT_SYNC;
if (autoAcquire || manualAcquire) tryLock();
}

Ev &evAt(int back) { return ev_[(evHead_ - 1 - back + kEv * 4) % kEv]; }   // 0 = el ultimo

void tryLock() {
  if (evCount_ < 5) return;
  double t[5];
  // The centre of the phasing mark/gap is the line seam. Do not infer the
  // seam from a fixed 2.5%-of-line pulse width.
  for (int k = 0; k < 5; ++k) t[k] = evAt(4 - k).t;
  double d[4], srt[4];
  for (int k = 0; k < 4; ++k) { d[k] = t[k + 1] - t[k]; srt[k] = d[k]; }
  for (int a = 0; a < 4; ++a) for (int b = a + 1; b < 4; ++b) if (srt[b] < srt[a]) { double v = srt[a]; srt[a] = srt[b]; srt[b] = v; }
  const double m = 0.5 * (srt[1] + srt[2]); // Median of four line intervals
  if (m < 0.2 || m > 1.2) return;
  for (int k = 0; k < 4; ++k) if (fabs(d[k] - m) > 0.08 * m) return;
  for (int k = 0; k < 5; ++k) { const double wr = evAt(4 - k).w / m; if (wr < 0.02 || wr > 0.12) return; }
  static const int lp[4] = {60, 90, 120, 240};
  const bool manualAcquire = manualSync_ && state_ == WAIT_SYNC;
  const bool autoAcquire = auto_ && (state_ == IDLE || state_ == STARTTONE || state_ == STOPPED);
  if (!manualAcquire && !autoAcquire) return;

  int best = -1;
  double bestErr = 1e9;
  if (manualAcquire) {
    // MANUAL must validate against the user's selected speed, not silently change it.
    best = userLpm_;
    bestErr = fabs(60.0 / (double)best - m) / m;
  } else {
    for (int k = 0; k < 4; ++k) {
      const double e = fabs(60.0 / lp[k] - m) / m;
      if (e < bestErr) { bestErr = e; best = lp[k]; }
    }
  }
  if (best < 0 || bestErr > 0.12) return;

  // Lock to the centre of the phasing mark/gap: this is the seam between lines.
  const double T0 = (t[4] - t[0]) / 4.0;
  lpm_ = best;
  ioc_ = manualAcquire ? userIoc_ : ioc_;
  locked_ = true;
  setT(T0);
  lineStart_ = t[4] + T0;     // next line seam after the last detected pulse
  for (int k = 0; k < kEv; ++k) ev_[k].used = true;
  state_ = PHASING;
  phLines_ = 0; miss_ = 0; pendingValid_ = false;
  wN_ = bN_ = 0; wMean_ = gOff_ + gSpan_; bMean_ = gOff_;
  
  // puntos de la regresion del reloj de linea
  phN_ = 0; phIdx_ = 0;
  for (int k = 0; k < 5; ++k) addPhPoint(k - 5, t[k]);
  clearLineAcc();
  clearImage();
  resetSlant();
}

void addPhPoint(int k, double t) {
if (phN_ >= kPh) {
memmove(phK_, phK_ + 1, sizeof(phK_[0]) * (kPh - 1));
memmove(phT_, phT_ + 1, sizeof(phT_[0]) * (kPh - 1));
--phN_;
}
phK_[phN_] = k;
phT_[phN_] = t;
++phN_;
}

// ajuste por minimos cuadrados t = t0 + k*T
bool regression(double *t0, double *T) {
if (phN_ < 12) return false;
double sk = 0, st = 0, skk = 0, skt = 0;
const double n = (double)phN_;
for (int i = 0; i < phN_; ++i) { const double k = phK_[i]; sk += k; st += phT_[i]; skk += k * k; skt += k * phT_[i]; }
const double den = n * skk - sk * sk;
if (fabs(den) < 1e-9) return false;
*T = (n * skt - sk * st) / den;
*t0 = (st - *T * sk) / n;
return true;
}

int findPulse(double expectedLineStart, double win) {
  int best = -1;
  double bd = win;
  for (int k = 0; k < kEv; ++k) {
    if (ev_[k].used) continue;
    const double wr = ev_[k].w / T_;
    // Accept realistic station-to-station pulse-width variation.
    if (wr < 0.02 || wr > 0.12) continue;
    const double d = fabs(ev_[k].t - expectedLineStart);
    if (d < bd) { bd = d; best = k; }
  }
  return best;
}

// ---------------- lineas ----------------
void lineSample(float g) {
  double lt = tNow_ - lineStart_;

  // Close the previous line before assigning this sample. The first sample
  // at/after a line boundary must belong to column zero of the next line.
  if (lt >= T_) {
    endLine();
    if (state_ != PHASING && state_ != IMAGE) return;
    lt = tNow_ - lineStart_;
  }

  if (lt >= 0.0 && lt < T_) {
    int c = (int)(lt * colsPerSec_);
    if (c < 0) c = 0;
    if (c >= COLS) c = COLS - 1;
    colSum_[c] += g;
    if (colN_[c] < 65535) ++colN_[c];
  }
}

void endLine() {
float avg[COLS];
float last = 128.0f;
for (int c = 0; c < COLS; ++c) {
avg[c] = colN_[c] ? colSum_[c] / (float)colN_[c] : last;
last = avg[c];
}
clearLineAcc();
if (state_ == PHASING) phasingLine(avg);
else if (state_ == IMAGE) { slantTrack(avg); commit(avg); }
// phasingLine()/slantTrack() may refine T_ for the next line. Advance using
// that corrected period so the next sampling window follows the updated clock.
if (state_ == PHASING || state_ == IMAGE) lineStart_ += T_;
}

void phasingLine(const float *avg) {
  // lineStart_ is the line seam; the centre of each phasing mark/gap is
  // compared directly against this reference.
  const double expectedStart = lineStart_;
  const int k = findPulse(expectedStart, (phLines_ < 3 ? 0.06 : 0.035) * T_);
  const int idx = phIdx_++;
  
  if (k >= 0) {
    const double pulseTime = ev_[k].t;
    const double e = pulseTime - expectedStart;
    ev_[k].used = true;
    addPhPoint(idx, pulseTime);
    lineStart_ += 0.25 * e;               // PLL: fase
    setT(T_ + 0.010 * e);                 // PLL: periodo 
    ++phLines_;
    miss_ = 0;
    pendingValid_ = false;
    
    // calibracion de niveles (negro/blanco)
    if (wN_ > 3000 && bN_ > 150) {
      float span = wMean_ - bMean_;
      if (span < 500.0f) span = 500.0f;
      if (span > 1000.0f) span = 1000.0f;
      gOff_ += 0.15f * (bMean_ - gOff_);
      gSpan_ += 0.15f * (span - gSpan_);
      afc_ = gOff_ - 1500.0f;               
    }
  } else {
    // 3. Reducimos el umbral de aborto de 5 a 2 líneas para que no se resetee tan fácilmente
    if (phLines_ < 2) { state_ = IDLE; restoreUser(); return; }   
    ++miss_;
    if (miss_ == 1) {
      memcpy(pending_, avg, sizeof(pending_));
      pendingValid_ = true;
    } else {                              // dos lineas sin pulso: empieza la imagen
      double t0, Tr;
      if (regression(&t0, &Tr) && fabs(Tr - T_) < 0.01 * T_) {
        setT(Tr);
        // Regression is fitted to pulse centres, which mark the line seams.
        lineStart_ = t0 + (double)idx * Tr;
      }

      // Apply the measured MANUAL clock bias only after phasing has ended.
      // The pulse PLL therefore remains referenced to the real phasing marks and
      // cannot slowly cancel the calibration while it is still tracking them.
      // endLine() advances lineStart_ by T_ after this function returns; compensate
      // the current start by (rawPeriod - correctedPeriod) so that this advance
      // lands exactly on the next boundary predicted by the phasing pulses.
      if (manualSync_ && kManualImageClockBiasPpm != 0.0) {
        const double measuredPeriod = T_;
        const double correctedPeriod = measuredPeriod *
            (1.0 + kManualImageClockBiasPpm * 1.0e-6);
        lineStart_ += measuredPeriod - correctedPeriod;
        setT(correctedPeriod);
      }

      state_ = IMAGE;
      imgLine_ = 0; curRow_ = -1; rowN_ = 0;
      memset(rowSum_, 0, sizeof(rowSum_));
      resetSlant();
      if (pendingValid_) commit(pending_);
      commit(avg);
      pendingValid_ = false;
    }
  }
}

// ---------------- correccion automatica de la inclinacion ----------------
// Solo en modo manual (sin fasado). Una deriva del reloj desplaza TODA la linea por igual de una
// linea a la siguiente, mientras que el movimiento del contenido (diagonales, circulos) cambia de
// un tramo a otro: se mide el desplazamiento en 4 tramos y solo se acepta si coinciden.
static float segShift(const float *cur, const float *prev, int c0, int c1, float *conf) {
float mean = 0;
for (int c = c0; c < c1; ++c) mean += prev[c];
mean /= (float)(c1 - c0);
float var = 0;
for (int c = c0; c < c1; ++c) var += fabsf(prev[c] - mean);
var /= (float)(c1 - c0);
*conf = 0;
if (var < 14.0f) return 0;
float sad[7];
for (int s = -3; s <= 3; ++s) {
float a = 0;
for (int c = c0; c < c1; ++c) a += fabsf(cur[c + s] - prev[c]);
sad[s + 3] = a;
}
int bi = 0;
for (int k = 1; k < 7; ++k) if (sad[k] < sad[bi]) bi = k;
const float ref = 0.5f * (sad[0] + sad[6]);
const float cf = (ref - sad[bi]) / (ref + 1e-3f);
if (bi == 0 || bi == 6 || cf < 0.3f) return 0;
const float den = sad[bi - 1] - 2.0f * sad[bi] + sad[bi + 1];
float fr = (den > 1e-6f) ? 0.5f * (sad[bi - 1] - sad[bi + 1]) / den : 0.0f;
if (fr > 0.5f) fr = 0.5f;
if (fr < -0.5f) fr = -0.5f;
*conf = cf;
return (float)(bi - 3) + fr;
}

void slantTrack(const float *cur) {
// AUTO keeps the pulse-derived line clock locked, so image correlation must not
// fight its phasing PLL. MANUAL also acquires phasing, but once it enters IMAGE
// there are no longer sync pulses; retain the original MANUAL slant tracker.
if (!autoSlant_ || (locked_ && !manualSync_)) return;
if (!havePrev_) { memcpy(prev_, cur, sizeof(prev_)); havePrev_ = true; return; }
float v[4];
int n = 0;
for (int sgm = 0; sgm < 4; ++sgm) {
float cf;
const float sh = segShift(cur, prev_, 8 + sgm * 76, 8 + (sgm + 1) * 76, &cf);
if (cf > 0) v[n++] = sh;
}
if (n >= 3) {
for (int a = 0; a < n; ++a) for (int b = a + 1; b < n; ++b) if (v[b] < v[a]) { float t = v[a]; v[a] = v[b]; v[b] = t; }
if (v[n - 1] - v[0] < 0.8f) {          // los tramos coinciden: es deriva del reloj, no contenido
slantAcc_ += v[n / 2];
++slantN_;
}
}
memcpy(prev_, cur, sizeof(prev_));
if (++slantLines_ >= 32) {
if (slantN_ >= 8) {
const float d = slantAcc_ / (float)slantN_;                // columnas de desplazamiento por linea
if (fabsf(d) > 0.02f && fabsf(d) < 2.0f) {
const float k = 0.4f * d / (float)COLS;                   // fraccion del periodo
if (fabsf(autoTrimPpm_ + k * 1e6f) < 6000.0f) {
setT(T_ * (1.0 + (double)k));
autoTrimPpm_ += k * 1e6f;
}
}
}
slantLines_ = 0; slantN_ = 0; slantAcc_ = 0;
}
}

void commit(const float *avg) {
const float lpr = linesPerRow();
const int r = (int)floorf((float)imgLine_ / lpr);
if (r != curRow_) {
if (curRow_ >= 0 && rowN_ > 0) emitRow(curRow_, true);
curRow_ = r;
memset(rowSum_, 0, sizeof(rowSum_));
rowN_ = 0;
}
for (int c = 0; c < COLS; ++c) rowSum_[c] += avg[c];
++rowN_;
++imgLine_;
emitRow(curRow_, false);
}

void emitRow(int r, bool fin) {
portENTER_CRITICAL(&mux_);
RowMsg &m = q_[qT_];
m.y = (uint16_t)r;
m.final = fin;
for (int c = 0; c < COLS; ++c) {
float v = rowSum_[c] / (float)(rowN_ > 0 ? rowN_ : 1);
if (v < 0) v = 0;
if (v > 255) v = 255;
m.px[c] = (uint8_t)(v + 0.5f);
}
qT_ = (qT_ + 1) % kQ;
if (qT_ == qH_) qH_ = (qH_ + 1) % kQ;     // cola llena: descarta la mas antigua
portEXIT_CRITICAL(&mux_);
}

void finishImage() {
if (curRow_ >= 0 && rowN_ > 0) emitRow(curRow_, true);
state_ = STOPPED;
restoreUser();                            // vuelve a los valores elegidos (por defecto 120 LPM / IOC 576)
}

// ---- estado ----
State state_ = IDLE;
bool locked_ = false, auto_ = true, autoSlant_ = true;
bool manualSync_ = false;
int lpm_ = kDefaultLpm, ioc_ = kDefaultIoc, userLpm_ = kDefaultLpm, userIoc_ = kDefaultIoc;
float fsBase_ = 16000, fsScale_ = 1.0f, fs_ = 16000;
double dt_ = 1.0 / 16000.0;

// demoduladores
float c_ = 1, s_ = 0, cD_ = 1, sD_ = 0, a_ = 0.1f, aW_ = 0.2f, aS_ = 0.2f, aP_ = 0.05f, aDc_ = 0.002f, aMean_ = 0.005f;
float wfMean_ = 1900, hiSum_ = 0, loSum_ = 0;
int hiN_ = 0, loN_ = 0;
float i1_, q1_, i2_, q2_, pI_, pQ_, fSm_, g_, gP_, gDc_;
float wi1_ = 0, wq1_ = 0, wi2_ = 0, wq2_ = 0, wpI_ = 0, wpQ_ = 0;
uint32_t renorm_ = 0;
float afc_ = 0, wMean_ = 2300, bMean_ = 1500, gOff_ = 1500, gSpan_ = 800;
uint32_t wN_ = 0, bN_ = 0;

// tonos
int blkN_ = 3000, nBlk_ = 0;
float gc_[3][kBank], gs1_[3][kBank], gs2_[3][kBank], eAcc_ = 0;
int cnt_[3];
float rho_[3], mEst_[3], sigma_ = 0;
uint8_t toneKind_ = 0;
float startAge_ = 0;

// pulsos / eventos
bool inWhite_ = false, inBlack_ = false, inPulse_ = false;
bool pulseIsBlack_ = true;
double whiteStart_ = 0, whiteDur_ = 0, whiteEnd_ = -10;
double blackStart_ = 0, blackDur_ = 0, blackEnd_ = -10, tf_ = 0;
Ev ev_[kEv];
int evHead_ = 0, evCount_ = 0;
int phK_[kPh];
double phT_[kPh];
int phN_ = 0, phIdx_ = 0;

// linea / imagen
double tNow_ = 0, T_ = 0.5, lineStart_ = 0, colsPerSec_ = 640.0;
float trimPpm_ = 0, autoTrimPpm_ = 0;
float colSum_[COLS];
uint16_t colN_[COLS];
float pending_[COLS];
bool pendingValid_ = false;
int phLines_ = 0, miss_ = 0;
uint32_t imgLine_ = 0;
int curRow_ = -1, rowN_ = 0;
float rowSum_[COLS];
RowMsg q_[kQ];
int qH_ = 0, qT_ = 0;

// inclinacion automatica
float prev_[COLS];
bool havePrev_ = false;
int slantLines_ = 0, slantN_ = 0;
float slantAcc_ = 0;
};

}  // namespace wefax
