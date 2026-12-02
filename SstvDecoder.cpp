#include "SstvDecoder.h"

#include <math.h>
#include <string.h>

namespace sstv {

namespace {
constexpr float kPi = 3.14159265f;

constexpr float kLeaderMin = 0.25f;   // duracion minima del tono guia estable (s)

int16_t kCos[256];
int16_t kSin[256];
bool kLutReady = false;

void ensureLut() {
  if (kLutReady) {
    return;
  }
  for (int i = 0; i < 256; ++i) {
    const float a = 2.0f * kPi * static_cast<float>(i) / 256.0f;
    kCos[i] = static_cast<int16_t>(cosf(a) * 32767.0f);
    kSin[i] = static_cast<int16_t>(sinf(a) * 32767.0f);
  }
  kLutReady = true;
}

const char* labelOf(SstvMode m) {
  switch (m) {
    case SstvMode::MartinM1:
      return "Martin M1";
    case SstvMode::MartinM2:
      return "Martin M2";
    case SstvMode::ScottieS1:
      return "Scottie S1";
    case SstvMode::ScottieS2:
      return "Scottie S2";
    case SstvMode::Robot36:
      return "Robot 36";
    default:
      return "AUTO";
  }
}
}  // namespace

void SstvDecoder::setSampleRate(float fs) {
  fs_ = fs;
  dt_ = 1.0f / fs;
  mixInc_ = static_cast<uint32_t>(1900.0 * 4294967296.0 / static_cast<double>(fs));
  lpfA_ = 1.0f - expf(-2.0f * kPi * lpfHz_ / fs);
  smA_ = 1.0f - expf(-2.0f * kPi * smoothHz_ / fs);
  devA_ = 1.0f - expf(-1.0f / (0.015f * fs));
}

void SstvDecoder::begin() {
  if (inited_) {
    return;
  }
  ensureLut();
  setSampleRate(static_cast<float>(AdcTap::kFs));
  inited_ = true;
}

void SstvDecoder::start() {
  begin();
  stop();
  setSampleRate(static_cast<float>(AdcTap::kFs));
  mixPh_ = 0;
  iL_ = qL_ = iL2_ = qL2_ = prevI_ = prevQ_ = dc_ = 0;
  freq_ = freqSmooth_ = 1500;
  dev_ = 1000;
  afc_ = 0;
  lineReady_ = false;
  peakAcc_ = 0;
  peakN_ = 0;
  calDone_ = false;
  backToHunt();
  status_ = {};
  status_.prefer = prefer_;
  status_.mode = prefer_;
  status_.stage = 1;
  running_ = AdcTap::instance().start();
  status_.running = running_;
  if (!running_) {
    status_.stage = 0;
    phase_ = Phase::Idle;
    return;
  }
  Serial.println(F("[sstv] escuchando: leader / VIS / Martin / Scottie / Robot36"));
}

void SstvDecoder::stop() {
  running_ = false;
  AdcTap::instance().stop();
  status_.running = false;
  status_.stage = 0;
  phase_ = Phase::Idle;
}

void SstvDecoder::cyclePreferMode() {
  switch (prefer_) {
    case SstvMode::Unknown:
      prefer_ = SstvMode::MartinM1;
      break;
    case SstvMode::MartinM1:
      prefer_ = SstvMode::MartinM2;
      break;
    case SstvMode::MartinM2:
      prefer_ = SstvMode::ScottieS1;
      break;
    case SstvMode::ScottieS1:
      prefer_ = SstvMode::ScottieS2;
      break;
    case SstvMode::ScottieS2:
      prefer_ = SstvMode::Robot36;
      break;
    default:
      prefer_ = SstvMode::Unknown;
      break;
  }
  status_.prefer = prefer_;
  if (phase_ != Phase::Image) {
    status_.mode = prefer_;
  }
  Serial.printf("[sstv] modo fijado: %s\n", labelOf(prefer_));
}

float SstvDecoder::demod(int16_t s) {
  float x = static_cast<float>(s);
  dc_ = dc_ * 0.995f + x * 0.005f;
  x -= dc_;
  const uint8_t idx = static_cast<uint8_t>(mixPh_ >> 24);
  mixPh_ += mixInc_;
  const float i = x * static_cast<float>(kCos[idx]);
  const float q = x * static_cast<float>(-kSin[idx]);
  iL_ += lpfA_ * (i - iL_);
  qL_ += lpfA_ * (q - qL_);
  iL2_ += lpfA_ * (iL_ - iL2_);   // segunda etapa: mejor rechazo de la imagen espejo
  qL2_ += lpfA_ * (qL_ - qL2_);
  const float det = prevI_ * qL2_ - prevQ_ * iL2_;
  const float mag = prevI_ * iL2_ + prevQ_ * qL2_;
  prevI_ = iL2_;
  prevQ_ = qL2_;
  const float dph = atan2f(det, mag + 1e-3f);
  freq_ = 1900.0f + dph * (fs_ / (2.0f * kPi));
  if (freq_ < 700.0f) {
    freq_ = 700.0f;
  }
  if (freq_ > 2800.0f) {
    freq_ = 2800.0f;
  }
  freqSmooth_ += smA_ * (freq_ - freqSmooth_);
  dev_ += devA_ * (fabsf(freq_ - freqSmooth_) - dev_);
  return freq_;
}

void SstvDecoder::poll() {
  if (!running_) {
    return;
  }
  int16_t s = 0;
  uint16_t n = 0;
  uint32_t peak = 0;
  const uint32_t t0 = millis();
  while (n < 1200 && AdcTap::instance().pop(&s)) {
    if (!calDone_) {  // frecuencia de muestreo efectiva medida por AdcTap
      const float f = AdcTap::instance().fs();
      if (f > 1000.0f) {
        setSampleRate(f);
        calDone_ = true;
        Serial.printf("[sstv] decodificando a fs=%.0f Hz\n", f);
      }
    }
    const uint16_t a = static_cast<uint16_t>(s < 0 ? -s : s);
    if (a > peak) {
      peak = a;
    }
    demod(s);
    processFreq();
    ++n;
    if (lineReady_) {
      break;
    }
    if ((n & 127) == 0 && (millis() - t0) >= 20) {
      break;
    }
  }
  yield();

  if (n > 0) {
    peakAcc_ += peak;
    ++peakN_;
    if (peakN_ >= 12) {
      status_.peak = static_cast<uint16_t>(peakAcc_ / peakN_);
      status_.hasAudio = status_.peak > 40;
      peakAcc_ = 0;
      peakN_ = 0;
    }
  }

  status_.freqHz = static_cast<uint16_t>(freqSmooth_ + 0.5f);
  status_.line = line_;
  status_.running = running_;
  status_.prefer = prefer_;
  switch (phase_) {
    case Phase::Hunt:
      status_.stage = 1;
      break;
    case Phase::Leader:
    case Phase::Vis:
      status_.stage = 2;
      break;
    case Phase::Image:
      status_.stage = 3;
      break;
    default:
      status_.stage = 0;
      break;
  }
}

void SstvDecoder::backToHunt() {
  phase_ = Phase::Hunt;
  leaderT_ = 0;
  badT_ = 0;
  sumSm_ = 0;
  nSm_ = 0;
  afc_ = 0;
}

void SstvDecoder::toLeader() {
  float mean = nSm_ > 0 ? sumSm_ / static_cast<float>(nSm_) : 1900.0f;
  float off = mean - 1900.0f;
  if (off > 250.0f) {
    off = 250.0f;
  }
  if (off < -250.0f) {
    off = -250.0f;
  }
  afc_ = off;
  phase_ = Phase::Leader;
  lowT_ = 0;
  badT_ = 0;
  leaderAge_ = 0;
  Serial.printf("[sstv] tono guia detectado (desvio %+.0f Hz)\n", off);
}

void SstvDecoder::toVis(float lowT) {
  phase_ = Phase::Vis;
  visT_ = lowT;
  visBits_ = 0;
  visCount_ = 0;
  visParity_ = 0;
  visBitIdx_ = -1;
  bitAcc_ = 0;
  bitN_ = 0;
  Serial.println(F("[sstv] bit de inicio VIS - leyendo codigo"));
}

void SstvDecoder::processFreq() {
  const float sm = freqSmooth_;
  const float c = sm - afc_;
  switch (phase_) {
    case Phase::Idle:
      break;

    case Phase::Hunt: {
      const bool good = sm > 1700.0f && sm < 2100.0f && dev_ < devMax_;
      if (good) {
        leaderT_ += dt_;
        sumSm_ += sm;
        ++nSm_;
        badT_ = 0;
      } else {
        badT_ += dt_;
        if (badT_ > 0.040f) {
          leaderT_ = 0;
          sumSm_ = 0;
          nSm_ = 0;
          badT_ = 0;
        }
      }
      if (leaderT_ >= kLeaderMin) {
        toLeader();
      }
      break;
    }

    case Phase::Leader: {
      leaderAge_ += dt_;
      if (c < 1500.0f) {
        lowT_ += dt_;
        if (lowT_ >= 0.020f) {  // >20 ms bajo: bit de inicio (la ruptura dura solo 10 ms)
          toVis(lowT_);
        }
      } else {
        lowT_ = 0;
        const bool inLeader = c > 1750.0f && c < 2050.0f && dev_ < devMax_ * 1.5f;
        if (inLeader) {
          badT_ = 0;
        } else {
          badT_ += dt_;
        }
        if (badT_ > 0.080f) {
          backToHunt();
        }
      }
      if (leaderAge_ > 2.0f && phase_ == Phase::Leader) {
        backToHunt();
      }
      break;
    }

    case Phase::Vis: {
      visT_ += dt_;
      const float tb = visT_ - visLag_;  // tiempo desde el flanco real del bit de inicio
      const int k = static_cast<int>(floorf(tb / 0.030f)) - 1;  // -1 inicio, 0..6 datos, 7 paridad, 8 parada
      if (k >= 0 && k <= 7) {
        const float frac = tb - 0.030f * static_cast<float>(k + 1);
        if (frac >= 0.006f && frac < 0.024f) {
          bitAcc_ += c;
          ++bitN_;
        }
      }
      if (k != visBitIdx_) {
        if (visBitIdx_ >= 0 && visBitIdx_ <= 7 && bitN_ > 0) {
          const bool one = (bitAcc_ / static_cast<float>(bitN_)) < 1200.0f;
          if (visBitIdx_ < 7) {
            if (one) {
              visBits_ |= static_cast<uint8_t>(1u << visBitIdx_);
            }
            ++visCount_;
          } else {
            visParity_ = one ? 1 : 0;
          }
        }
        bitAcc_ = 0;
        bitN_ = 0;
        visBitIdx_ = static_cast<int8_t>(k);
      }
      if (tb >= 0.300f) {
        visFinish();
        segT_ = tb - 0.300f;
        lineT_ = segT_;
      }
      break;
    }

    case Phase::Image:
      imageSample();
      break;
  }
}

void SstvDecoder::visFinish() {
  uint8_t ones = 0;
  for (uint8_t i = 0; i < 7; ++i) {
    ones = static_cast<uint8_t>(ones + ((visBits_ >> i) & 1));
  }
  const bool parityOk = ((ones + visParity_) & 1) == 0;
  const uint8_t vis = visBits_ & 0x7F;
  SstvMode m = SstvMode::Unknown;
  switch (vis) {
    case 44:
      m = SstvMode::MartinM1;
      break;
    case 40:
      m = SstvMode::MartinM2;
      break;
    case 60:
      m = SstvMode::ScottieS1;
      break;
    case 56:
      m = SstvMode::ScottieS2;
      break;
    case 8:
      m = SstvMode::Robot36;
      break;
    default:
      break;
  }
  Serial.printf("[sstv] VIS %u paridad %s\n", vis, parityOk ? "ok" : "MAL");
  if (prefer_ != SstvMode::Unknown) {
    m = prefer_;  // el usuario fija el modo: se ignora el VIS
  } else if (!parityOk || m == SstvMode::Unknown) {
    backToHunt();
    return;
  }
  startImage(m);
}

void SstvDecoder::startImage(SstvMode m) {
  spec_ = specFor(m);
  buildSegs();
  seg_ = 0;
  segT_ = 0;
  lineT_ = 0;
  line_ = 0;
  leaderAge_ = 0;  // Scottie: elapsed time of the first-line starting sync
  lowRun_ = 0;
  syncArmed_ = true;
  syncLock_ = false;
  syncHits_ = 0;
  syncCorrSum_ = 0.0f;
  memset(sum_, 0, sizeof(sum_));
  memset(cnt_, 0, sizeof(cnt_));
  memset(g_, 0, sizeof(g_));
  memset(b_, 0, sizeof(b_));
  memset(rch_, 0, sizeof(rch_));
  memset(ryHold_, 128, sizeof(ryHold_));
  memset(byHold_, 128, sizeof(byHold_));
  accY_ = 0xFFFF;
  accN_ = 0;
  status_.mode = spec_.mode;
  status_.vis = spec_.vis;
  status_.lines = spec_.height;
  status_.finished = false;
  status_.line = 0;
  phase_ = Phase::Image;
  Serial.printf("[sstv] %s  VIS %u  %ux%u\n", modeName(), spec_.vis, spec_.width, spec_.height);
}

void SstvDecoder::buildSegs() {
  const float W = static_cast<float>(spec_.width);
  const float chanD = spec_.pixelS * W;
  nSeg_ = 0;
  float t = 0;
  auto add = [&](float dur, int8_t chan, float pixS) {
    segs_[nSeg_].dur = dur;
    segs_[nSeg_].start = t;
    segs_[nSeg_].pixS = pixS;
    segs_[nSeg_].chan = chan;
    ++nSeg_;
    t += dur;
  };
  if (spec_.robot) {
    syncPos_ = 0;
    add(spec_.syncS + spec_.porchS, -1, 0);
    add(0.088f, 0, 0.088f / W);
    add(spec_.sepS, -1, 0);
    lastChanSeg_ = nSeg_;
    add(0.044f, 1, 0.044f / W);
  } else if (spec_.scottie) {
    // sep, G, sep, B, sync+porche, R
    add(spec_.sepS, -1, 0);
    add(chanD, 0, spec_.pixelS);
    add(spec_.sepS, -1, 0);
    add(chanD, 1, spec_.pixelS);
    syncPos_ = t;
    add(spec_.syncS + spec_.porchS, -1, 0);
    lastChanSeg_ = nSeg_;
    add(chanD, 2, spec_.pixelS);
  } else {
    // Martin: sync+porche, G, sep, B, sep, R, sep
    syncPos_ = 0;
    add(spec_.syncS + spec_.porchS, -1, 0);
    add(chanD, 0, spec_.pixelS);
    add(spec_.sepS, -1, 0);
    add(chanD, 1, spec_.pixelS);
    add(spec_.sepS, -1, 0);
    lastChanSeg_ = nSeg_;
    add(chanD, 2, spec_.pixelS);
    add(spec_.sepS, -1, 0);
  }
  linePeriod_ = t;
}

void SstvDecoder::imageSample() {
  const float c = freqSmooth_ - afc_;

  // Scottie has an additional 9 ms starting sync before the first line only.
  // The repeating line schedule starts at the separator immediately after it.
  // Wait for that initial sync here; regular Scottie syncs are handled below,
  // between the Blue and Red components.
  if (spec_.scottie && line_ == 0 && !syncLock_) {
    leaderAge_ += dt_;
    if (leaderAge_ < spec_.syncS) {
      return;
    }
    leaderAge_ = 0;
    syncLock_ = true;
    lowRun_ = 0;
    syncArmed_ = true;
  }

  segT_ += dt_;
  lineT_ += dt_;

  // Sincronismo de linea: el pulso de 1200 Hz recoloca el reloj de linea (corrige la deriva)
  if (c < 1350.0f) {
    lowRun_ += dt_;
  } else {
    lowRun_ = 0;
    syncArmed_ = true;
  }
  // Detectar el pulso de sincronismo sin depender del segmento que indique
  // nuestro reloj interno. Si el reloj se ha desplazado, precisamente puede
  // creer que está leyendo un canal cuando realmente ha llegado el sync.
  if (syncArmed_ && lowRun_ >= 0.0025f) {
    syncArmed_ = false;

    // El detector confirma el tono bajo tras 2.5 ms. lowRun_ representa el
    // tiempo transcurrido desde ese comienzo detectado, por lo que se usa para
    // situar el reloj dentro del propio pulso.
    const float target = syncPos_ + edgeLag_ + lowRun_;
    const float corr = target - lineT_;

    // La ventana bloqueada de 6 ms era demasiado estrecha: con un pequeño
    // error de reloj de muestreo, la deriva acumulada podía superar ese margen
    // y el decodificador dejaba de corregir todas las líneas siguientes.
    // 40 ms permite recuperar la fase, pero rechaza tonos bajos fuera de la
    // zona temporal razonable del pulso de sincronismo.
    if (fabsf(corr) < 0.040f) {
      syncLock_ = true;

      // Recolocar la fase de línea en la posición real del pulso.
      lineT_ = target;
      if (lineT_ < 0.0f) {
        lineT_ = 0.0f;
      }

      // Recalcular el segmento y su tiempo interno después de corregir fase.
      uint8_t i = 0;
      while (i + 1 < nSeg_ && lineT_ >= segs_[i].start + segs_[i].dur) {
        ++i;
      }
      if (i != seg_) {
        seg_ = i;
        if (segs_[i].chan >= 0) {
          memset(sum_[segs_[i].chan], 0, sizeof(sum_[0]));
          memset(cnt_[segs_[i].chan], 0, sizeof(cnt_[0]));
        }
      }
      segT_ = lineT_ - segs_[seg_].start;
      ++syncHits_;
      syncCorrSum_ += corr;
    }
  }

  // avanzar por los segmentos de la linea
  for (uint8_t guard = 0; guard < 8; ++guard) {
    const Seg& sg = segs_[seg_];
    if (segT_ < sg.dur) {
      break;
    }
    segT_ -= sg.dur;
    if (sg.chan >= 0) {
      endChannel(sg.chan);
    }
    if (seg_ == lastChanSeg_) {
      if (spec_.robot) {
        emitRobotLine();
      } else {
        emitRgbLine();
      }
      if (line_ >= spec_.height) {
        finishFrame();
        return;
      }
    }
    ++seg_;
    if (seg_ >= nSeg_) {
      seg_ = 0;
      lineT_ -= linePeriod_;
    }
    if (segs_[seg_].chan >= 0) {
      memset(sum_[segs_[seg_].chan], 0, sizeof(sum_[0]));
      memset(cnt_[segs_[seg_].chan], 0, sizeof(cnt_[0]));
    }
  }

  const Seg& cur = segs_[seg_];
  if (cur.chan >= 0) {
    const float tp = segT_ - pixLag_;
    if (tp >= 0.0f) {
      uint16_t p = static_cast<uint16_t>(tp / cur.pixS);
      if (p >= spec_.width) {
        p = static_cast<uint16_t>(spec_.width - 1);
      }
      const uint16_t o =
          static_cast<uint16_t>((static_cast<uint32_t>(p) * kSstvOutW) / spec_.width);
      sum_[cur.chan][o] = static_cast<uint16_t>(sum_[cur.chan][o] + toneToGray(c));
      if (cnt_[cur.chan][o] < 255) {
        ++cnt_[cur.chan][o];
      }
    }
  }
}

void SstvDecoder::endChannel(int8_t chan) {
  uint8_t* dst = nullptr;
  if (spec_.robot) {
    if (chan == 0) {
      dst = g_;
    } else {
      dst = ((line_ & 1) == 0) ? ryHold_ : byHold_;
    }
  } else {
    dst = chan == 0 ? g_ : (chan == 1 ? b_ : rch_);
  }
  for (uint16_t o = 0; o < kSstvOutW; ++o) {
    const uint8_t n = cnt_[chan][o];
    if (n > 0) {
      dst[o] = static_cast<uint8_t>(sum_[chan][o] / n);
    }
  }
}

// Varias lineas de origen caen en la misma fila de salida (256 -> 240; Robot 36 va 1:1). Antes la ultima
// sobrescribia a la anterior y se perdian ~30 % de las lineas; ahora se promedian: cada emision lleva
// la media de las lineas acumuladas en esa fila, asi que quien la pinte (y la repinte) obtiene el
// promedio final sin necesidad de retrasar la salida.
void SstvDecoder::beginOutRow(uint16_t y) {
  if (y != accY_) {
    accY_ = y;
    accN_ = 0;
    memset(accR_, 0, sizeof(accR_));
    memset(accG_, 0, sizeof(accG_));
    memset(accB_, 0, sizeof(accB_));
  }
  if (accN_ < 255) {
    ++accN_;
  }
}

void SstvDecoder::putPixel(uint16_t x, uint8_t r, uint8_t g, uint8_t b) {
  accR_[x] = static_cast<uint16_t>(accR_[x] + r);
  accG_[x] = static_cast<uint16_t>(accG_[x] + g);
  accB_[x] = static_cast<uint16_t>(accB_[x] + b);
  const uint16_t n = accN_;
  out_.px[x] = rgb565(static_cast<uint8_t>(accR_[x] / n), static_cast<uint8_t>(accG_[x] / n),
                      static_cast<uint8_t>(accB_[x] / n));
}

void SstvDecoder::emitRgbLine() {
  const uint16_t y =
      static_cast<uint16_t>((static_cast<uint32_t>(line_) * kSstvOutH) / spec_.height);
  out_.y = y;
  beginOutRow(y);
  for (uint16_t x = 0; x < kSstvOutW; ++x) {
    putPixel(x, rch_[x], g_[x], b_[x]);
  }
  lineReady_ = true;
  ++line_;
}

void SstvDecoder::emitRobotLine() {
  const uint16_t y =
      static_cast<uint16_t>((static_cast<uint32_t>(line_) * kSstvOutH) / spec_.height);
  out_.y = y;
  beginOutRow(y);
  for (uint16_t x = 0; x < kSstvOutW; ++x) {
    const int Y = static_cast<int>(g_[x]);
    const int cr = static_cast<int>(ryHold_[x]) - 128;
    const int cb = static_cast<int>(byHold_[x]) - 128;
    int R = Y + cr;
    int B = Y + cb;
    int G = Y - cr / 2 - cb / 4;
    if (R < 0) R = 0;
    if (R > 255) R = 255;
    if (G < 0) G = 0;
    if (G > 255) G = 255;
    if (B < 0) B = 0;
    if (B > 255) B = 255;
    putPixel(x, static_cast<uint8_t>(R), static_cast<uint8_t>(G), static_cast<uint8_t>(B));
  }
  lineReady_ = true;
  ++line_;
}

void SstvDecoder::finishFrame() {
  status_.finished = true;
  status_.line = line_;
  Serial.println(F("[sstv] imagen completa"));
  backToHunt();
}

bool SstvDecoder::takeLine(SstvLine* out) {
  if (!lineReady_ || out == nullptr) {
    return false;
  }
  *out = out_;
  lineReady_ = false;
  return true;
}

const char* SstvDecoder::modeName() const {
  switch (status_.mode) {
    case SstvMode::MartinM1:
      return "Martin M1";
    case SstvMode::MartinM2:
      return "Martin M2";
    case SstvMode::ScottieS1:
      return "Scottie S1";
    case SstvMode::ScottieS2:
      return "Scottie S2";
    case SstvMode::Robot36:
      return "Robot 36";
    default:
      return "Escuchando";
  }
}

uint8_t SstvDecoder::toneToGray(float hz) {
  float v = (hz - 1500.0f) / 800.0f;
  if (v < 0.0f) {
    v = 0.0f;
  }
  if (v > 1.0f) {
    v = 1.0f;
  }
  return static_cast<uint8_t>(v * 255.0f + 0.5f);
}

uint16_t SstvDecoder::rgb565(uint8_t r, uint8_t g, uint8_t b) {
  return static_cast<uint16_t>(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
}

SstvDecoder::ModeSpec SstvDecoder::specFor(SstvMode m) {
  ModeSpec s{};
  s.mode = m;
  s.width = 320;
  s.scottie = false;
  s.robot = false;
  switch (m) {
    case SstvMode::MartinM1:
      s.vis = 44;
      s.height = 256;
      s.syncS = 0.004862f;
      s.porchS = 0.000572f;
      s.pixelS = 0.0004576f;
      s.sepS = 0.000572f;
      break;
    case SstvMode::MartinM2:
      s.vis = 40;
      s.height = 256;
      s.syncS = 0.004862f;
      s.porchS = 0.000572f;
      s.pixelS = 0.0002288f;
      s.sepS = 0.000572f;
      break;
    case SstvMode::ScottieS1:
      s.vis = 60;
      s.height = 256;
      s.syncS = 0.009f;
      s.porchS = 0.0015f;
      s.pixelS = 0.0004320f;
      s.sepS = 0.0015f;
      s.scottie = true;
      break;
    case SstvMode::ScottieS2:
      s.vis = 56;
      s.height = 256;
      s.syncS = 0.009f;
      s.porchS = 0.0015f;
      s.pixelS = 0.0002160f;
      s.sepS = 0.0015f;
      s.scottie = true;
      break;
    case SstvMode::Robot36:
      s.vis = 8;
      s.height = 240;
      s.syncS = 0.009f;
      s.porchS = 0.003f;
      s.pixelS = 0.0002750f;
      s.sepS = 0.0060f;  // separador 4.5 ms + porche 1.5 ms entre Y y crominancia
      s.robot = true;
      break;
    default:
      break;
  }
  return s;
}

}  // namespace sstv

