#pragma once
// Decodificador SSTV (Martin M1/M2, Scottie S1/S2, Robot 36) - basado en el de Fennec.
// Entrada: muestras de audio de AdcTap (GPIO32). Salida: lineas RGB565 de 320 px (imagen de 320x240).
#include <Arduino.h>

#include "SstvAdc.h"

namespace sstv {

constexpr uint16_t kSstvOutW = 320;   // variante 320x240: salida a resolucion nativa (antes 224x176)
constexpr uint16_t kSstvOutH = 240;

enum class SstvMode : uint8_t {
  Unknown = 0,
  MartinM1,
  MartinM2,
  ScottieS1,
  ScottieS2,
  Robot36,
};

struct SstvLine {
  uint16_t y = 0;
  uint16_t px[kSstvOutW] = {};
};

struct SstvStatus {
  bool running = false;
  bool hasAudio = false;
  bool finished = false;
  SstvMode mode = SstvMode::Unknown;
  uint16_t vis = 0;
  SstvMode prefer = SstvMode::Unknown;
  uint16_t line = 0;
  uint16_t lines = 0;
  uint16_t freqHz = 0;
  uint16_t peak = 0;
  uint8_t stage = 0;  // 0 parado, 1 buscando, 2 cabecera (leader/VIS), 3 imagen
};

class SstvDecoder {
 public:
  void begin();
  void start();   // (re)inicia la escucha y la captura de audio
  void stop();    // para la captura y libera el ADC
  void poll();    // llamar muy a menudo (cada pocos ms)

  void cyclePreferMode();
  bool takeLine(SstvLine* out);
  SstvStatus status() const { return status_; }
  bool active() const { return running_; }
  const char* modeName() const;

  // Solo para pruebas en PC: sin captura real
  void setSampleRate(float fs);

 private:
  enum class Phase : uint8_t { Idle, Hunt, Leader, Vis, Image };

  struct Seg {
    float dur;     // duracion (s)
    float start;   // inicio dentro de la linea (s)
    float pixS;    // duracion de un pixel (s), solo canales
    int8_t chan;   // -1 = hueco, 0..2 = canal
  };

  struct ModeSpec {
    SstvMode mode;
    uint16_t vis;
    uint16_t width;
    uint16_t height;
    float syncS;
    float porchS;
    float pixelS;
    float sepS;
    bool scottie;
    bool robot;
  };

  float demod(int16_t s);
  void processFreq();
  void toLeader();
  void toVis(float lowT);
  void visFinish();
  void startImage(SstvMode m);
  void buildSegs();
  void imageSample();
  void endChannel(int8_t chan);
  void emitRgbLine();
  void emitRobotLine();
  void beginOutRow(uint16_t y);
  void putPixel(uint16_t x, uint8_t r, uint8_t g, uint8_t b);
  void finishFrame();
  void backToHunt();
  static uint8_t toneToGray(float hz);
  static uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b);
  static ModeSpec specFor(SstvMode m);

  // --- configuracion / estado general ---
  bool running_ = false;
  bool inited_ = false;
  float fs_ = 16000.0f;
  float dt_ = 1.0f / 16000.0f;
  uint32_t mixInc_ = 0;
  float lpfA_ = 0.1f;
  float smA_ = 0.08f;
  float devA_ = 0.005f;
  SstvMode prefer_ = SstvMode::Unknown;
  Phase phase_ = Phase::Idle;

  // --- demodulador ---
  uint32_t mixPh_ = 0;
  float iL_ = 0, qL_ = 0, iL2_ = 0, qL2_ = 0, prevI_ = 0, prevQ_ = 0;
  float dc_ = 0;
  float freq_ = 1500, freqSmooth_ = 1500;
  float dev_ = 1000;     // desviacion media de la frecuencia instantanea (estabilidad del tono)
  float afc_ = 0;        // desplazamiento de sintonia medido en el leader

  // --- cabecera ---
  float leaderT_ = 0, badT_ = 0, leaderAge_ = 0, sumSm_ = 0;
  uint32_t nSm_ = 0;
  float lowT_ = 0;
  float visT_ = 0;
  float bitAcc_ = 0;
  uint16_t bitN_ = 0;
  uint8_t visBits_ = 0;
  uint8_t visCount_ = 0;
  uint8_t visParity_ = 0;
  int8_t visBitIdx_ = -1;

  // --- imagen ---
  ModeSpec spec_{};
  Seg segs_[8] = {};
  uint8_t nSeg_ = 0;
  uint8_t seg_ = 0;
  uint8_t lastChanSeg_ = 0;
  float segT_ = 0;
  float lineT_ = 0;
  float linePeriod_ = 0;
  float syncPos_ = 0;
  float lowRun_ = 0;
  bool syncArmed_ = true;
  bool syncLock_ = false;
  uint16_t line_ = 0;
  uint16_t sum_[3][kSstvOutW] = {};
  uint8_t cnt_[3][kSstvOutW] = {};
  uint8_t g_[kSstvOutW] = {};
  uint8_t b_[kSstvOutW] = {};
  uint8_t rch_[kSstvOutW] = {};
  uint8_t ryHold_[kSstvOutW] = {};
  uint8_t byHold_[kSstvOutW] = {};

  // promedio de las lineas de origen que caen en la misma fila de salida (256 lineas -> 240 filas; Robot 36 va 1:1)
  uint16_t accY_ = 0xFFFF;
  uint8_t accN_ = 0;
  uint16_t accR_[kSstvOutW] = {};
  uint16_t accG_[kSstvOutW] = {};
  uint16_t accB_[kSstvOutW] = {};

  bool lineReady_ = false;
  SstvLine out_{};
  SstvStatus status_{};
  uint32_t peakAcc_ = 0;
  uint16_t peakN_ = 0;

  // calibracion de la frecuencia de muestreo real
  bool calDone_ = false;

 public:
  // constantes de ajuste (ver SstvDecoder.cpp)
  float lpfHz_ = 450.0f;     // corte de cada etapa del paso bajo de banda base
  float smoothHz_ = 800.0f;  // corte del suavizado de la frecuencia
  float devMax_ = 120.0f;    // umbral de estabilidad del tono guia
  float edgeLag_ = 0.0f;   // retardo del detector de flanco de sincronismo
  float visLag_ = 0.0f;    // retardo del detector del bit de inicio VIS
  float pixLag_ = 0.0f;    // retardo de la cadena demoduladora respecto al pixel
  uint32_t syncHits_ = 0;
  float syncCorrSum_ = 0;
};

}  // namespace sstv
