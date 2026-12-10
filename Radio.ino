//  WeFax integrado: boton WEFAX en la pagina DECODERS (L_FORTH, slot 8). Rotary = SL, BACK vuelve, memoria dinamica.
//  Logo de Harduino (sprite 265x120) eliminado de todas las pantallas.
//  V.5.2b  17.09.2022 Added a squelch function By Lyle Hancock Replaced the "CHIP" button with "SQLCH"
//  V.5.2a  15.05.2022 Fully RDS services - RDS Station  name - RDS News & info - RDS Time station Mod.by IU4ALH ;
//                     led colors on S-Meter bar

//  V4.0    23-02-2022 Binns MOD full rebuilding design and functionaly. See owerview on youtube channel:
//  V3.4    24-11-2021 Bug support.
//  V3.4    24-11-2021 Memory added for BFO in each band when crystal is in use.
//  V3.3    02-11-2021
//  V3.2.6b 29-10-2021  5351 calibration
//  V3.2.4  03-10-2021 100 Hz & 10 Hz added in SSB. Many changes in control interface. Bug support.
//                    SI5351 added, replacing crystal and also used as BFO. All steps and bandwidth per modulation
//                    are now stored in memory.
//  V3.2.3  29-09-2021 Added Sprite buttons from Jim Yasuda.
//  This sketch is based on the si4735 Library of Ricardo PU2CLR. Thanks for the very nice work.

//  This sketch uses  a 2.8 inch 240*320 touch-screen with ILI9341, ESP32 WROOM-32 and Rotary Encoder.
//  The radio is fully controlled by the (Touch)Screen and Rotary Encoder
//  This sketch uses the Rotary Encoder Class implementation from Ben Buxton (the source code is included
//  together with this sketch).
//  For the touch-screen the library TFT_eSPI is used. The configuration setup-file: setup1_ILI9341 is also
//  included.
//  Also a schematic drawing is available.j

//  ABOUT SSB PATCH:
//  First of all, it is important to say that the SSB patch content is not part of this library. The paches used here were made available by Mr.
//  Vadim Afonkin on his Dropbox repository. It is important to note that the author of the SI473x library does not encourage anyone to use the SSB patches
//  content for commercial purposes. In other words, this library only supports SSB patches, the patches themselves are not part of this library.
//  This sketch will download a SSB patch to your SI4735 device (patch_init.h). It will take about 8KB of the Arduino memory.
//  In this context, a patch is a piece of software used to change the behavior of the SI4735 device.
//  There is little information available about patching the SI4735. The following information is the understanding of the author of
//  this project and it is not necessarily correct. A patch is executed internally (run by internal MCU) of the device.
//  Usually, patches are used to fixes bugs or add improvements and new features of the firmware installed in the internal ROM of the device.
//  Patches to the SI4735 are distributed in binary form and have to be transferred to the internal RAM of the device by
//  the host MCU (in this case Arduino). Since the RAM is volatile memory, the patch stored into the device gets lost when you turn off the system.
//  Consequently, the content of the patch has to be transferred again to the device each time after turn on the system or reset the device.

//  ATTENTION: The author of this project does not guarantee that procedures shown here will work in your development environment.
//  Given this, it is at your own risk to continue with the procedures suggested here.
//  This library works with the I2C communication protocol and it is designed to apply a SSB extension PATCH to CI SI4735-D60.
//  Once again, the author disclaims any liability for any damage this procedure may cause to your SI4735 or other devices, like an ATS-25 that you are using.
//  This sketch SHOULD work with the Chinese KIT ATS-25 sold on AliExpress, eBay etc.
//  The author of this sketch and Arduino Library does not know the seller of this kit and does not have a commercial relationship with any commercial product that uses the Arduino Library.
//  It is important you understand that there is no guarantee that this sketch will work correctly in your current product.
//  SO, DO NOT TRY IT IF YOU DON'T KNOW WHAT ARE YOU DOING. YOU MUST BE ABLE TO GO BACK TO THE PREVIOUS VERSION IF THIS SKETCH DOES NOT WORK FOR YOU.

//  Library TFT_eSPI you may download from here : https://github.com/Bodmer/TFT_eSPI
//  Library Rotary is provided with the program
//  Library SI4735 you may download from here   : https://github.com/pu2clr/SI4735
//
//  *********************************
//  **   Display connections etc.  **
//  *********************************
//  |------------|------------------|------------|------------|------------|
//  |Display 2.8 |      ESP32       |   Si4735   |  Encoder   |  Beeper    |
//  |  ILI9341   |                  |            |            |            |        Encoder        1,2,3
//  |------------|------------------|------------|------------|------------|        Encoder switch 4,5
//  |   Vcc      |     3V3     | 01 |    Vcc     |            |            |        pin 33 with 18K to 3.3 volt and 18K to ground.
//  |   GND      |     GND     | 02 |    GND     |     2,4    |            |       
//  |   CS       |     15      | 03 |            |            |            |        
//  |   Reset    |      4      | 04 |            |            |            |        Emmitor to ground
//  |   D/C      |      2      | 05 |            |            |            |
//  |   SDI      |     23      | 06 |            |            |            |        Encoder        1,2,3
//  |   SCK      |     18      | 07 |            |            |            |        Encoder switch 4,5
//  |   LED Coll.|     14 2K   | 08 |            |            |            |        Display LED
//  |   SDO      |             | 09 |            |            |            |        Emmitor  V2 BC557 to 3.3 V
//  |   T_CLK    |     18      | 10 |            |            |            |        Base with 2K to pin 14 (Display_Led)
//  |   T_CS     |      5      | 11 |            |            |            |        Collector to led pin display
//  |   T_DIN    |     23      | 12 |            |            |            |
//  |   T_DO     |     19      | 13 |            |            |            |
//  |   T_IRQ    |     34      | 14 |            |            |            |
//  |            |     12      |    |   Reset    |            |            |
//  |            |     21      |    |    SDA     |            |            |
//  |            |     22      |    |    SCL     |            |            |
//  |            |     16      |    |            |      1     |            |
//  |            |     17      |    |            |      3     |            |
//  |            |     33      |    |            |      5     |            |
//  |            |     32 2K   |    |            |            |     In     |
//  |            |     27 Mute |    |see schematics           |            |
//  |------------|-------------|----|------------|------------|------------|


// ---------------- Hardware pin assignment (ESP32 WROOM-32) ----------------
#define ESP32_I2C_SDA    21
#define ESP32_I2C_SCL    22
#define RESET_PIN        12
#define ENCODER_PIN_A    17
#define ENCODER_PIN_B    16
#define ENCODER_SWITCH   33
#define BAT_INFO         13

#define DISPLAY_LED      14
#define AUDIO_MUTE       27

// ---------------- SSTV decoder screen layout (pixels) ----------------
#define SSTV_PIC_W      224
#define SSTV_PIC_H      176
#define SSTV_STATUS_Y   180
#define SSTV_BTN_Y      200

// ---------------- Display ----------------
// Horizontal layout is the boot default; the vertical layout is switched from the SETUP menu.
// Touch calibration data (TFT_eSPI format) for the vertical and horizontal rotations:
#define SCREEN_H      1
uint16_t calDataV[5] = { 258, 3566, 413, 3512, 4 };
uint16_t calDataH[5] = {  196, 3433, 312, 3451, 1 };

// ---------------- Oscillator ----------------
// Keep IhaveCrystal to use the Si4735 crystal, or comment it out and enable the line below
// to use an external SI5351 as clock / BFO.
// #define IhaveSI5351
#define IhaveCrystal

// ---------------- Cyrillic bitmap fonts used by the tftRus* text helpers ----------------
#include "Tahoma_10x12_ru.h"
#include "Tahoma_15x16_ru.h"

// tftRus helpers: transparent colour, text alignment, font styles and font ids.
#define TFT_TRANS   -1

#define BL_T      -1
#define BC_T       0
#define BR_T       1

#define REG_T      0
#define BOL_T      1
#define NRG_T      2
#define NBL_T      3
#define CUR_T      4
#define CUB_T      5
#define NCR_T      6
#define NCB_T      7

#define T1012_T    0
#define T1516_T    1

// Current state of the tftRus text renderer (changed through the tftRusSet* functions).
float tftRusSize          = 1;
uint16_t tftRusColor      = 0xFFFF;
int32_t tftRusBack        = 0x0000;
int tftRusDatum           = 0;
int tftRusStyle           = 0;
int tftRusFont            = 0;
int tftRusBeginChar       = 0;
int tftRusContChar        = 0;

int tftRusWidth           = 10;
bool tftRusBottomCut      = false;
int tftRusCursiveLevel    = 4;

// ---------------- Libraries and project headers ----------------
#include <TFT_eSPI.h>
#include <WiFi.h>
#include <SPI.h>
#include <SI4735.h>
#include "EEPROM.h"
#include "Rotary.h"
#include "CwDecoder.h"

#include <WebServer.h>
#include <WebSocketsServer.h>
#include <ESPmDNS.h>

#ifdef IhaveSI5351

#endif

#include "DSEG7_Classic_Mini_Regular_34.h"
#include "TFT_Colors.h"
#include "BtnStyleForward.h"
// Size of a standard button. Buttons are drawn as vector graphics (no bitmaps needed).
// Page navigation uses two adjacent 40 px buttons: previous ("<") then next (">").
const uint16_t But_Width  = 80;
const uint16_t But_Height = 40;
#define NAV_HIT_W    40
// Builds an RGB565 colour from 8-bit components at compile time.
#define UI_RGB(r, g, b)  ((uint16_t)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3)))

#include "SstvConfig.h"
#include "SstvDecoder.h"
#include "RttyAdc.h"
#include "RttyDsp.h"
#include "WefaxAdc.h"
#include "WefaxDsp.h"
#include <Preferences.h>
#include <new>

#include "WebPage.h"

// ---------------- Buttons ----------------
// Visual states: NORMAL = idle, JAM = pressed / active, SELECT = toggled on (shows a LED), BLOCK = disabled.
#define B_NORMAL  0
#define B_JAM     1
#define B_SELECT  2
#define B_BLOCK   3

// One entry of the button table in key.h.
// num = id returned by jamButton(), layout = screen / page that owns it, type = colour family,
// followed by the top-left corner for the vertical and the horizontal orientation.
struct But {
  const uint8_t     num;
  const uint8_t  layout;
  const uint8_t    type;
  const char      *Name;
  const uint16_t  xPosV;
  const uint16_t  yPosV;
  const uint16_t  xPosH;
  const uint16_t  yPosH;
};

#include "key.h"

// Number of buttons in the table and a per-button "disabled" flag.
const int lastBut = (sizeof but / sizeof(But)) - 1;
bool butBlock[lastBut + 1];

// The page switch buttons are labelled "<" and ">". Returns -1 / +1 for them, 0 for any other button.
static inline int navSide(const char *nm) {
  if (nm[0] != 0 && nm[1] == 0) {
    if (nm[0] == '<') return -1;
    if (nm[0] == '>') return 1;
  }
  return 0;
}

// Touch width of a button: 80 px for normal buttons, 40 px for each page switch half.
static inline uint16_t butHitW(int id) {
  return navSide(but[id].Name) ? NAV_HIT_W : But_Width;
}

// Colours of one button look: vertical gradient (top -> bottom), border, accent (bottom bar / LED) and label.
struct BtnStyle {
  uint16_t top;
  uint16_t bottom;
  uint16_t border;
  uint16_t accent;
  uint16_t text;
};

// Style table indexed as [type][state]; types B_BLUE, B_GREEN, B_GOLD; states NORMAL, JAM, SELECT, BLOCK.
static const BtnStyle btnStyles[3][4] = {
  {
    { UI_RGB(24, 56, 90),  UI_RGB(12, 30, 52),  UI_RGB(38, 84, 128),  UI_RGB(0, 190, 240),  UI_RGB(210, 242, 255) },
    { UI_RGB(0, 172, 228), UI_RGB(0, 128, 186), UI_RGB(150, 232, 255), UI_RGB(255, 255, 255), UI_RGB(0, 18, 32) },
    { UI_RGB(10, 74, 98),  UI_RGB(6, 48, 70),   UI_RGB(0, 190, 240),  UI_RGB(0, 230, 140),  UI_RGB(255, 255, 255) },
    { UI_RGB(14, 20, 28),  UI_RGB(10, 15, 22),  UI_RGB(26, 36, 48),   UI_RGB(26, 36, 48),   UI_RGB(62, 78, 96) }
  },
  {
    { UI_RGB(20, 70, 54),  UI_RGB(10, 42, 33),  UI_RGB(30, 122, 90),  UI_RGB(0, 230, 140),  UI_RGB(176, 255, 220) },
    { UI_RGB(0, 214, 128), UI_RGB(0, 162, 96),  UI_RGB(170, 255, 220), UI_RGB(255, 255, 255), UI_RGB(0, 28, 16) },
    { UI_RGB(10, 86, 62),  UI_RGB(6, 56, 40),   UI_RGB(0, 230, 140),  UI_RGB(0, 230, 140),  UI_RGB(255, 255, 255) },
    { UI_RGB(14, 22, 20),  UI_RGB(10, 16, 15),  UI_RGB(26, 40, 36),   UI_RGB(26, 40, 36),   UI_RGB(62, 86, 78) }
  },
  {
    { UI_RGB(70, 54, 18),  UI_RGB(44, 33, 10),  UI_RGB(142, 110, 30), UI_RGB(255, 196, 0),  UI_RGB(255, 228, 140) },
    { UI_RGB(255, 202, 44),UI_RGB(212, 152, 0), UI_RGB(255, 240, 170),UI_RGB(255, 255, 255), UI_RGB(40, 26, 0) },
    { UI_RGB(92, 68, 12),  UI_RGB(62, 44, 6),   UI_RGB(255, 196, 0),  UI_RGB(255, 196, 0),  UI_RGB(255, 240, 160) },
    { UI_RGB(22, 20, 14),  UI_RGB(16, 15, 10),  UI_RGB(44, 40, 26),   UI_RGB(44, 40, 26),   UI_RGB(86, 80, 62) }
  }
};

// Safe accessor: out-of-range values fall back to a normal blue button.
static inline const BtnStyle &btnStyle(uint8_t type, uint8_t state) {
  return btnStyles[type > B_GOLD ? B_BLUE : type][state > B_BLOCK ? B_NORMAL : state];
}

// Linear blend between two RGB565 colours (t = 0..255); used for the button gradient.
static inline uint16_t btnLerp565(uint16_t a, uint16_t b, int t) {
  const int ar = a >> 11, ag = (a >> 5) & 63, ab = a & 31;
  const int br = b >> 11, bg = (b >> 5) & 63, bb = b & 31;
  const int r = ar + (((br - ar) * t) / 255);
  const int g = ag + (((bg - ag) * t) / 255);
  const int bl = ab + (((bb - ab) * t) / 255);
  return (uint16_t)((r << 11) | (g << 5) | bl);
}

// ---------------- Retro (analog dial) screen: broadcast band buttons and scale parameters ----------------
typedef struct
{
  const char      *BandName;
  const char      *BandNameRU;
  const char      *RetroBandTime;
  const char      *RetroBandTimeRU;
  const uint16_t  xPosV;
  const uint16_t  yPosV;
  const uint16_t  xPosH;
  const uint16_t  yPosH;
  const int       band;
  const float     minimumFreq;
  const float     maximumFreq;
  float           currentFreq;
  const float     scale;
  const float     mark;
  const float     hardStep;
  const float     softStep;
} RetroBand ;

RetroBand bandRetro[] {
  "FM",   "FM",   "",             "",                 10, 40,   240,200,    0,  87.50, 108.00,  87.50,   50,    1, 10,   10,
  "VHF",  "VHF",  "",             "",                 10, 80,   240,150,    0,  64.00,  87.00,  64.00,   50,    1, 10,    1,
  "LW",   "DV",   "",             "",                150, 40,   240, 40,    1,    153,    279,    153,   10,    9,  1,    1,
  "MW",   "СВ",   "",             "",                150, 80,   240, 90,    2,    522,   1701,    522,    1,   90,  9,    1,
  "SW1",  "КВ1",  "NIGHT WINTER", "Notte Inverno",      10,120,     0, 40,   29,   1800,   5060,   2300,    1,  100,  5,    1,
  "SW2",  "КВ2",  "NIGHT",        "Notte",             10,160,     0, 80,   29,   5300,   7600,   5900,    1,  100,  5,    1,
  "SW3",  "КВ3",  "MOSTLY NIGHT", "Soprattutto Notte",  10,200,     0,120,   29,   9400,  12160,   9400,    1,  100,  5,    1,
  "SW4",  "КВ4",  "MOSTLY DAY",   "Soprattutto Giorno",  10,240,     0,160,   29,  13570,  18168,  13570,    1,  100,  5,    1,
  "SW5",  "КВ5",  "DAY",          "Giorno",             10,280,     0,200,   29,  18900,  26100,  18900,    1,  100,  5,    1,
  };
const int lastBandRetro  = (sizeof bandRetro / sizeof (RetroBand)) - 1;

// ---------------- Station presets: groups (cities) and stations ----------------
typedef struct
{
  const uint16_t groupIdx;
  const char    *PresetName;
} Group ;

typedef struct
{
  const float    memoryIdx;
  char          *MemoryName;
  char          *memoryGroup;
} Memory ;

#include "Preset.h"

const int lastGroup  = (sizeof group / sizeof (Group)) - 1;
const int lastMemory = (sizeof memory / sizeof (Memory)) - 1;

uint16_t PresetId;
uint16_t prevPresetId;
int lastPreset;

typedef struct
{
  float      presetIdx;
  char      *PresetName;
  int        presetPos;
} Preset ;

// Horizontal scrolling of long preset names.
int textScroll;
long elapsedScroll;
int directScroll = 0;

// SSB patch uploaded to the Si4735 at start-up.
#include "patch_full.h"

const uint16_t size_content = sizeof ssb_patch_content;

// Band types understood by the Si4735 library.
#define FM_BAND_TYPE 0
#define MW_BAND_TYPE 1
#define SW_BAND_TYPE 2
#define LW_BAND_TYPE 3

// ---------------- Timing and behaviour options (milliseconds) ----------------
#define MIN_ELAPSED_TIME             100
#define MIN_ELAPSED_RSSI_TIME        500
#define MIN_ELAPSED_AudMut_TIME        0

// Interface tuning switches (set to 0 to get the original behaviour).
#define UI_FAST_RESPONSE       1
#define UI_MIN_PAUSE_MS       60
#define FAST_PAGE_SWITCH       1
#define LOOP_IDLE_DELAY_MS     1
#define SQUELCH_SINGLE_WRITE   1
#define MIN_ELAPSED_RDS_TIME           5
#define DEFAULT_VOLUME                15
#define MIN_ELAPSED_VOLbut_TIME     1000
#define CLK_Xtal                    SI5351wire_CLK0

// Modulation ids.
#define FM          0
#define LSB         1
#define USB         2
#define AM          3
#define CW          4

#define TFT_GREY 0x5AEB
#define TFT_LIGTHYELLOW 0xFF10

// ---------------- Runtime state flags ----------------
// Each *but flag marks a pop-up / adjustment mode that was opened from a button.
bool MuestraRSSI= true;

bool bfoTr          = false;
bool bfoOn          = false;
bool ssbLoaded      = false;
bool FirstLayer     = true;
bool FirstTime      = true;
bool SecondLayer    = false;
bool ThirdLayer     = false;
bool ForthLayer     = false;

// WiFi station configuration screen (runs asynchronously so radio/DSP work can continue).
bool wifiScreen = false;
// The saved network (SSID + password) lives in the flash (NVS, namespace "wifi"); see the WiFi section of the remote control code.
Preferences wifiPrefs;
enum WifiUiPage : uint8_t { WIFI_UI_SCAN, WIFI_UI_LIST, WIFI_UI_PASSWORD, WIFI_UI_CONNECTING, WIFI_UI_CONNECTED };
WifiUiPage wifiUiPage = WIFI_UI_SCAN;
String wifiNetworks[24];
int wifiNetworkRSSI[24];
bool wifiNetworkSecure[24];
int wifiNetworkCount = 0;
int wifiListOffset = 0;
String wifiSelectedSSID;
String wifiPassword;
String wifiMessage;
bool wifiSymbolMode = false;
bool wifiUpperCase = false;
uint32_t wifiConnectStarted = 0;
const uint32_t WIFI_CONNECT_TIMEOUT_MS = 20000;
bool HamBand        = false;
bool Modebut        = false;
bool FREQbut        = false;
bool Decipoint      = false;
bool STEPbut        = false;
bool encsw          = false;
bool BroadBand;
bool BandWidth;
bool MISCbut        = false;
bool PRESbut        = false;
bool VOLbut         = false;
bool AudioMut       = false;
bool Mutestat       = false;
bool AGCgainbut     = false;
volatile bool writingEeprom = false;

// Squelch state.
bool SquelchUsesRSSI = true;
bool SQUELCHbut = false;
long SQUELCHbutOnTime       = millis();
int previousSquelch;
int currentSquelch;
int SignalQuality = 0;
long squelchDecay            = 0;
#define squelchDecayTime     500
bool squelch = false;
uint8_t currentSQUELCHStep     =  1;
uint8_t MaxSQUELCH             = 50;
uint8_t MinSQUELCH             =  0;
uint8_t encoderBtnState        =  0;
#define MIN_ELAPSED_SQUELCHbut_TIME     1000

bool batVolt        = true;
long elapsedBat     = 0;

// Band scanner state.
bool  SCANbut             = false;
int   currentScanFreq;
int   posScanFreq;
int   posScan;
int   posScanLast;
float SCANstep;
bool  SCANpause = true;
float currentScanLine;
int   ScanValueRSSI[320];
int   ScanValueSNR[320];
bool  ScanMark[320];
uint8_t ScanScaleLine[320];
uint8_t ScanMarkSNR       = 3;
int   ScanBeginBand;
int   ScanEndBand;
uint8_t ScanAGC;
bool  ScanEmpty           = true;
float deltaScanLine       = 0;
float currentMinScanStep;
float currentMaxScanStep;
int   countScanSignal     = 3;
float signalScale;
bool  prevScaleLine       = false;

// Retro (analog dial) screen state.
bool  RETRObut            = false;
float currentRetroFreq;
float currentRetroScale;
const uint8_t RetroStationPos[] = {43, 55, 67, 79, 91, 103, 131, 143, 155, 167, 179, 191};
uint8_t RETROband         = 0;
bool  bandRETRObut        = false;
bool  cityRETRObut        = false;
int   cityRetroRotary     = 0;
int   scrollRetro         = 0;
int   bandHamRetro;

// Memory editor state.
bool  MEMObut             = false;
int   currentMemo         = 0;
bool  MEMOadd             = false;
bool  MEMOdel             = false;
char  addMemoName[21];
uint16_t addMemoFreq;
uint8_t addMemoBand;
uint8_t addMemoMode;
uint8_t posMemoName;
uint8_t charMemoName;
long elapsedCursor        = millis();
bool  presetBank          = false;

// SETUP menu state.
bool    SETUPbut          = false;
int     pageSetup         = 0;
uint8_t maxPageSetup      = 5;

// Temporary "PRE" snapshot of frequency, band, mode, BFO, step and bandwidth.
bool      PREtap          = false;
bool      PRE             = false;
uint16_t  PREfreq;
uint8_t   PREband;
uint8_t   PREmode;
int       PREbfo;
uint8_t   PREstep;
uint8_t   PREbw;
long      elapsedPRE      = millis();

// Options edited in the SETUP menu (prev* hold the value being edited until it is saved).
bool VHFon;
bool langRetroEN;
bool digitLigth;
bool beeperOn;
bool memoPreset;
bool batShow;
bool loadMemory;
bool loadDefault;
bool saverOn;
uint8_t saverTime;
bool displayOff;
float minSCANstep;
float maxSCANstep;
bool  autoSCANstep;
int  SCANscale;
bool SCANaccuracy;
bool screenV;
bool displayPower;
uint16_t boolOpt;
bool RDSalways;
bool seekAccuracy;

bool prevdigitLigth;
bool prevlangRetroEN;
bool prevVHFon;
bool prevbeeperOn;
bool prevloadMemory;
bool prevbatShow;
bool prevmemoPreset;
bool prevloadDefault;
bool prevsaverOn;
uint8_t prevsaverTime;
bool prevdisplayOff;
float prevminSCANstep;
float prevmaxSCANstep;
bool prevautoSCANstep;
bool prevSCANaccuracy;
bool prevscreenV;
bool prevdisplayPower;
bool prevRDSalways;
bool prevseekAccuracy;

// Screen saver state.
long elapsedSaver = millis();
bool Saver = false;

// Serial remote control: remoteInSaver is true while saver() runs; remoteWake makes the idle wait loops finish after a command.
bool remoteInSaver = false;
bool remoteWake = false;
// Declared here because saver() checks this flag before the remote protocol block.
bool remoteHasPending = false;
int saverX;
int saverY;
int posSaver = 0;

// Touch / audio flags.
bool pressed;
bool presStat;
bool audioMuteOn  = true;
bool audioMuteOff = false;
bool RDS          = true;
bool SEEK         = false;
bool bright       = false;
bool CWShift      = false;
bool fstShift     = false;
bool calibratSI5351 = false;

// BFO, signal quality and rotary encoder values.
int currentBFO;
int currentBFOmanu;
int previousBFO     = 0;
int previousBFOmanu = 0;
int OldRSSI;
int NewRSSI;
int NewSNR;
int encBut;
uint8_t AGCgain;
int PrevRSSI        = 0;
int strongup        = 0;

long elapsedRSSI        = millis();
long elapsedAudMut      = millis();
long stationNameElapsed = millis();
long VOLbutOnTime       = millis();

// Written by the encoder interrupt, consumed by encoderCheck().
volatile int encoderCount  = 0;
volatile int encoderButton = 0;

bool volDisp               = false;

uint16_t previousFrequency;
// Current values and limits of the adjustable parameters (BFO step, presets, AGC, volume).
uint8_t currentBFOStep     = 25;
uint8_t currentPRES        =  0;
int     previousPRES;
uint8_t currentPRESStep    =  1;

uint8_t currentAGCgain     =  1;
uint8_t previousAGCgain    =  1;
uint8_t currentAGCgainStep =  1;
uint8_t MaxAGCgain;
uint8_t MaxAGCgainFM       = 26;
uint8_t MaxAGCgainAM       = 37;
uint8_t MinAGCgain         =  1;

int     currentVOL         =  0;
int     previousVOL        =  0;
uint8_t currentVOLStep     =  1;
uint8_t MaxVOL             = 63;
uint8_t MinVOL             =  0;

// Selected bandwidth / step indexes and current mode.
uint8_t bwIdxSSB;
uint8_t bwIdxAM;
uint8_t bwIdxFM;
uint8_t ssIdxMW;
uint8_t ssIdxAM;
uint8_t ssIdxFM;
uint8_t bandIdx;
uint8_t currentMode        = FM;
uint8_t previousMode       =  0;
uint16_t x = 0, y = 0;
uint8_t encoderStatus;
uint16_t freqstep;
uint8_t freqstepnr         = 0;
int freqDec                = 0;

// Backlight PWM (LEDC) settings and brightness range (a smaller value is brighter).
const int LedFreq          = 5000;
const int LedResol         = 8;
const int LedChannelforTFT = 0;
uint16_t currentBrightness;
uint16_t previousBrightness = 65535;
uint16_t MaxBrightness     = 16;
uint16_t MinBrightness     = 256;
uint8_t stepsizesynth      = 10;

// Frequency display values.
float DisplayfreqNew       = 0;
float Displayfreq          = 0;
float currentFrequency     = 0;
float dpfrq                = 0;
float fact                 = 1;
float RSSIfact             = 3;

// Text shown for bandwidth, modulation and AGC.
String BWtext;
String Modtext;
String AGCgainbuttext;

// Last RDS strings shown, to repaint only when they change.
String oldProgram="";
String oldStation="";
String oldRdsTime="";
#define RDS_MSG_MAXCHARS 35

// RDS radio text scroll: messages longer than RDS_MSG_MAXCHARS are shown as a circular marquee.
#define RDS_SCROLL_MS        300
#define RDS_SCROLL_START_MS  1500
#define RDS_SCROLL_GAP       "   "
String rdsFullText = "";
int rdsScrollPos = 0;
unsigned long rdsScrollTime = 0;

// RDS radio text stability filter. The Si4735 library rewrites its text buffer 4 characters at a time and never clears it,
// so while a message is being received (or when one group arrives with a wrongly corrected character) the text read from it
// changes for a moment and then goes back. A new text is only painted when it is stable:
//  - a normal change must be read identical twice in a row;
//  - a suspicious change (only one 4-character segment differs from what is on screen, or an empty text) must stay
//    identical for RDS_GLITCH_HOLD_MS before it replaces the message.
// Set RDS_DEBUG to 1 to print the candidates and accepted messages on the serial port.
#define RDS_GLITCH_HOLD_MS   8000
#define RDS_DEBUG            0
String rdsCandidate = "";
uint8_t rdsCandidateCount = 0;
unsigned long rdsCandidateSince = 0;

// Labels of the selectable bandwidths and steps.
const char *bandwidthSSB[] = {"1.2", "2.2", "3.0", "4.0", "0.5", "1.0"};
const char *bandwidthAM[]  = {"6.0", "4.0", "3.0", "2.0", "1.0", "1.8", "2.5"};
const char *bandwidthFM[]  = {"AUTO", "110", "84", "60", "40"};
const char *stepsize[]     = {"1", "5", "9", "10"};
const char *stepsizeFM[]   = {"100", "10"};

const char *Keypathtext[]  = {"1", "2", "3", "4", "5", "6", "7", "8", "9", ".", "0", "OK", "DEL", "CLS", "X"};
const char *bandModeDesc[] = {"FM", "LSB", "USB", "AM", "CW"};

// Scratch buffers and RDS text storage.
char buffer[64];
char buffer1[64];

char *stationName;
char bufferStatioName[50];

char *rdsMsg;
char bufferRdsMsg[100];

char *rdsTime;
char bufferRdsTime[32];

// SI5351 clock value and calibration.
unsigned long FreqSI5351 = 3276800;
unsigned long calibratvalSI5351;

// Screen positions of the S-meter, volume bar and frequency display.
int Xsmtr   =   0;
int Ysmtr   =  80;

int XVolInd =   0;
int YVolInd = 135;

int XFreqDispl  =   0;
int YFreqDispl  =   0;

// Button ids per page. They match the ids used in key.h.
// Page 1 (TUNE):
#define B_HAM       0
#define B_BFO       1
#define B_FREQ      2
#define B_AGC       3
#define B_MUTE      4
#define B_VOL       5
#define B_MODE      6
#define B_BANDW     7
#define B_STEP      8
#define B_BAND      9
#define B_ATT      10
#define B_NEXT     11

// Page 2 (TOOLS):
#define B_SEEKUP    0
#define B_SEEKDN    1
#define B_INFO      2
#define B_RDS       3
#define B_FM        4
#define B_MEMO      5
#define B_LIGHT     6
#define B_SETUP     7
#define B_SQUELCH   8
#define B_SCAN      9
#define B_RETRO    10
#define B_BACK     11
#define B_PREV     12

// ---------------- Band table ----------------
// One row per band: name, type, preferred modulation, limits, current frequency, step and BFO memory.
typedef struct
{
  const char *bandName;
  uint8_t  bandType;
  uint16_t prefmod;
  uint16_t minimumFreq;
  uint16_t maximumFreq;
  uint16_t currentFreq;
  uint8_t  currentStep;
  int          lastBFO;
  int      lastmanuBFO;

} Band;

Band band[] = {
  {   "FM", FM_BAND_TYPE,  FM,  6400, 10800,  9920, 10, 0, 0},
  {   "LW", LW_BAND_TYPE,  AM,   100,   514,   198,  9, 0, 0},
  {   "MW", MW_BAND_TYPE,  AM,   514,  1800,  1395,  9, 0, 0},
  { "800M", LW_BAND_TYPE,  AM,  280,   470,   284,  1, 0, 0},
  { "630M", SW_BAND_TYPE, LSB,   470,   480,   475,  1, 0, 0},
  { "160M", SW_BAND_TYPE, LSB,  1800,  2000,  1850,  1, 0, 0},
  { "120M", SW_BAND_TYPE,  AM,  2000,  3200,  2400,  5, 0, 0},
  {  "90M", SW_BAND_TYPE,  AM,  3200,  3500,  3300,  5, 0, 0},
  {  "80M", SW_BAND_TYPE, LSB,  3500,  3900,  3630,  1, 0, 0},
  {  "75M", SW_BAND_TYPE,  AM,  3900,  5300,  3950,  5, 0, 0},
  {  "60M", SW_BAND_TYPE, USB,  5300,  5900,  5375,  1, 0, 0},
  {  "49M", SW_BAND_TYPE,  AM,  5900,  7000,  6000,  5, 0, 0},
  {  "40M", SW_BAND_TYPE, LSB,  7000,  7500,  7074,  1, 0, 0},
  {  "41M", SW_BAND_TYPE,  AM,  7200,  9000,  7210,  5, 0, 0},
  {  "31M", SW_BAND_TYPE,  AM,  9000, 10000,  9600,  5, 0, 0},
  {  "30M", SW_BAND_TYPE, USB, 10000, 10200, 10099,  1, 0, 0},
  {  "25M", SW_BAND_TYPE,  AM, 10200, 13500, 11700,  5, 0, 0},
  {  "22M", SW_BAND_TYPE,  AM, 13500, 14000, 13700,  5, 0, 0},
  {  "20M", SW_BAND_TYPE, USB, 14000, 14500, 14074,  1, 0, 0},
  {  "19M", SW_BAND_TYPE,  AM, 14500, 17500, 15700,  5, 0, 0},
  {  "17M", SW_BAND_TYPE,  AM, 17500, 18000, 17600,  5, 0, 0},
  {  "16M", SW_BAND_TYPE, USB, 18000, 18500, 18100,  1, 0, 0},
  {  "15M", SW_BAND_TYPE,  AM, 18500, 21000, 18950,  5, 0, 0},
  {  "14M", SW_BAND_TYPE, USB, 21000, 21500, 21074,  1, 0, 0},
  {  "13M", SW_BAND_TYPE,  AM, 21500, 24000, 21500,  5, 0, 0},
  {  "12M", SW_BAND_TYPE, USB, 24000, 25500, 24940,  1, 0, 0},
  {  "11M", SW_BAND_TYPE,  AM, 25500, 26100, 25800,  5, 0, 0},
  {   "CB", SW_BAND_TYPE,  AM, 26100, 28000, 27200,  1, 0, 0},
  {  "10M", SW_BAND_TYPE, USB, 28000, 30000, 28500,  1, 0, 0},
  {   "SW", SW_BAND_TYPE,  AM,   100, 30000, 15500,  5, 0, 0}
};

// Row index of every band in band[].
#define BAND_FM     0
#define BAND_LW     1
#define BAND_MW     2
#define BAND_800M   3
#define BAND_630M   4
#define BAND_160M   5
#define BAND_120M   6
#define BAND_90M    7
#define BAND_80M    8
#define BAND_75M    9
#define BAND_60M    10
#define BAND_49M    11
#define BAND_40M    12
#define BAND_41M    13
#define BAND_31M    14
#define BAND_30M    15
#define BAND_25M    16
#define BAND_22M    17
#define BAND_20M    18
#define BAND_19M    19
#define BAND_17M    20
#define BAND_16M    21
#define BAND_15M    22
#define BAND_14M    23
#define BAND_13M    24
#define BAND_12M    25
#define BAND_11M    26
#define BAND_CB     27
#define BAND_10M    28
#define BAND_SW     29

// Geometry of the three tunable digit groups of the SSB frequency display.
typedef struct
{
  uint8_t  digit;
  uint16_t Xdignumos;
  uint16_t Xdignumsr;
  uint16_t Ydignumos;
  uint16_t Ydignumsr;
  uint16_t Xdignumnr;
} DigNum;

uint8_t Xdignum = 139;
uint8_t Ydignum = 25;

DigNum dn[] = {
  { 0 , Xdignum, 21, Ydignum, 35,  0},
  { 1 , Xdignum, 21, Ydignum, 35, 30},
  { 2 , Xdignum, 21, Ydignum, 35, 59}

};

const int lastBand      = (sizeof band / sizeof(Band)) - 1;
const int lastdignum    = (sizeof dn / sizeof(DigNum)) - 1;

uint16_t bandMode[(lastBand + 1)];

// ---------------- EEPROM storage ----------------
// "storage" holds every persistent setting; chkDigit / chk4 / chk5 mark which layout version wrote it.
#define offsetEEPROM       32
#define EEPROM_SIZE        2048

struct StoreStruct {
  byte     chkDigit;
  byte     bandIdx;
  uint16_t Freq;
  uint8_t  currentMode;
  uint8_t  bwIdxSSB;
  uint8_t  bwIdxAM;
  uint8_t  bwIdxFM;
  uint8_t  ssIdxMW;
  uint8_t  ssIdxAM;
  uint8_t  ssIdxFM;
  int      currentBFO;
  int      currentBFOmanu;
  uint8_t  AGCgain;
  uint8_t  currentVOL;
  uint8_t  currentBFOStep;
  uint8_t  RDS;
  unsigned long FreqSI5351;
  uint16_t currentBrightness;
  uint8_t  currentAGCgain;
  unsigned long calibratvalSI5351;
  int  BFOLW;
  int  BFOMW;
  int  BFO600M;
  int  BFO630M;
  int  BFO160M;
  int  BFO120M;
  int  BFO90M;
  int  BFO80M;
  int  BFO75M;
  int  BFO60M;
  int  BFO49M;
  int  BFO40M;
  int  BFO41M;
  int  BFO31M;
  int  BFO30M;
  int  BFO25M;
  int  BFO22M;
  int  BFO20M;
  int  BFO19M;
  int  BFO17M;
  int  BFO16M;
  int  BFO15M;
  int  BFO15H;
  int  BFO13M;
  int  BFO12M;
  int  BFO11M;
  int  BFOCB;
  int  BFO10M;
  int  BFOSW;

  byte     chk4;
  uint16_t PresetId;
  uint8_t  currentPRES;
  uint16_t currentFreqRetro0;
  uint16_t currentFreqRetro1;
  uint16_t currentFreqRetro2;
  uint16_t currentFreqRetro3;
  uint16_t currentFreqRetro4;
  uint16_t currentFreqRetro5;
  uint16_t currentFreqRetro6;
  uint16_t currentFreqRetro7;
  uint16_t currentFreqRetro8;
  uint8_t  saverTime;
  uint8_t  RETROband;
  uint8_t  SCANscale;
  uint16_t boolOpt;

  byte    chk5;
  int     SquelchVal;
};

StoreStruct storage = {
  '@',
  0,
  8930,
  0,
  1,
  1,
  0,
  9,
  5,
  10,
  0,
  0,
  0,
  45,
  25,
  1,
  3276800,
  0,
  1,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,

  '@',
  777,
  0,
  8750,
  6400,
  153,
  522,
  2300,
  5900,
  9400,
  13570,
  18900,
  10,
  0,
  193,
  5277,

  '@',
  0,

};

// The user memory bank is stored after the settings.
#define offsetMemoEEPROM       248

typedef struct
{
  uint16_t        freq;
  uint8_t         band;
  char            Name[21];
} MemoryBank;
MemoryBank MemoBank[75];
const int lastMemoBank = (sizeof MemoBank / sizeof(MemoryBank)) - 1;
Preset preset [lastMemory + lastMemoBank + 1];

typedef struct
{
  uint16_t        freq;
  uint8_t         band;
  uint8_t         mode;
  char           *Name;
} MemoryBankFile;
#include "Memory.h"
const int lastMemoBankFile = (sizeof MemoBankFile / sizeof(MemoryBankFile)) - 1;

// Live receiver data and hardware objects.
uint8_t rssi = 0;
uint8_t stereo = 1;
uint8_t volume = DEFAULT_VOLUME;

Rotary encoder = Rotary(ENCODER_PIN_A, ENCODER_PIN_B);

TFT_eSPI tft    = TFT_eSPI();
TFT_eSprite spr = TFT_eSprite(&tft);
SI4735 si4735;

WebServer        httpServer(80);
WebSocketsServer wsServer(81);
bool             webServerStarted = false;
bool             webMdnsStarted = false;
uint32_t         webMdnsRetryAt = 0;
IPAddress        webMdnsBoundIP;

// ---------------- SSTV decoder ----------------
// SSTV_PIC_W/H (224x176) es el tamaño de ALMACENAMIENTO y de la vista normal.
// SSTV_IMG_W/H (320x240) es el tamaño con el que el decodificador emite las lineas
// (kSstvOutW/kSstvOutH de SstvDecoder). La imagen se reduce al guardar y se
// vuelve a ampliar por interpolacion bilineal en FULL SCREEN.
sstv::SstvDecoder sstvDec;

typedef sstv::SstvDecoder SstvDecT;

#define SSTV_IMG_W   320
#define SSTV_IMG_H   240
#define SSTV_DITHER  1
uint8_t  *sstvImg  = nullptr;   // SSTV_PIC_W * SSTV_PIC_H (RGB332, ~38.5 KB)
bool      sstvFull = false;
uint16_t  sstvPal[256];

#define SSTV_LINES_PER_TICK  4
#define SSTV_TX_QUEUE_LEN   32
QueueHandle_t     sstvTxQueue = NULL;
SemaphoreHandle_t wsMutex     = NULL;
static void sstvTxTask(void *param);

// ---------------- CW decoder ----------------
CwDecoder     cwDec;

// ---------------- WeFax decoder: layout and image storage (allocated only while the screen is open) ----------------
#define WFX_INFO_Y      1
#define WFX_IMG_Y       20
#define WFX_IMG_H       196
#define WFX_BTN_Y       216
#define WFX_BTN_H       24
#define WFX_GRID        7
#define WFX_BACK_ID     5
#define WFX_GRAY_BITS   5
#define WFX_ROW_BYTES   ((wefax::COLS * WFX_GRAY_BITS + 7) / 8)

struct WfxImage {
  uint8_t  gray[WFX_IMG_H][WFX_ROW_BYTES];
  float    rowTrim[WFX_IMG_H];
  float    rowRem[WFX_IMG_H];
  bool     rowHas[WFX_IMG_H];
  uint16_t rowRgb[wefax::COLS];
  uint16_t pal[256];
};

wefax::AdcTap  *wfxAdc = nullptr;
wefax::Decoder *wfxFax = nullptr;
WfxImage       *wfxImg = nullptr;
// Shared with the WebSocket callback, which is defined before the WeFax state block.
static int wfxMaxRow = -1;

// Browser transport only mirrors the original TFT image buffer.
static bool wsWefaxActive = false;
static bool wsWefaxInfoPending = false;
static bool wsWefaxNeedFullSync = false;
static bool wsWefaxClearPending = false;
static bool wsWefaxSlantPending = false;
static int16_t wsWefaxWrapPending = 0;
static uint16_t wsWefaxScrollPending = 0;
static uint16_t wsWefaxNextRow = 0;
static bool wfxRowDirty[WFX_IMG_H] = {};

// ---------------- RTTY decoder (also provides the audio sampler and spectrum used by CW) ----------------
rtty::AdcTap   rttyAdc;
rtty::Demod    rttyDemod;
rtty::Spectrum rttySp;
Preferences    rttyPrefs;

static const char *kRttyBaudLabels[3]  = {"45.45", "50", "75"};
static const char *kRttyShiftLabels[3] = {"170", "450", "850"};

int      rttyBaudIdx   = 0;
int      rttyShiftIdx  = 0;
float    rttyLowHz     = 2125.0f;
bool     rttyReverse   = false;
bool     rttyUsos      = false;
bool     rttyDspReady  = false;
float    rttySpecPw [rtty::Spectrum::BINS];
float    rttySpecAvg[rtty::Spectrum::BINS];
float    rttySpecTop   = 75.0f;
bool     rttySpecAvgInit = false;
char     rttyMsg[48]   = "";
uint32_t rttyMsgUntil  = 0;
float    rttyOffLow    = NAN;
float    rttyOffHigh   = NAN;
uint16_t rttyPeakAbs   = 0;
uint16_t rttyPeakShown = 0;
uint32_t rttyPeakMs    = 0;

// RTTY / CW text window and screen layout.
#define RTTY_TXT_COLS  49
#define RTTY_TXT_LINES 8
char rttyTxt[RTTY_TXT_LINES][RTTY_TXT_COLS + 1];
int  rttyTxtCol   = 0;
bool rttyCrSeen   = false;
bool rttyTextDirty = true;

#define RTTY_ROW1_Y   0
#define RTTY_ROW2_Y   22
#define RTTY_BTN_H    20
#define RTTY_SPEC_X   8
#define RTTY_SPEC_Y   44
#define RTTY_SPEC_W   304
#define RTTY_SPEC_H   88
#define RTTY_INFO_Y   134
#define RTTY_TXT_X    8
#define RTTY_TXT_Y    153
#define RTTY_TXT_W    304
#define RTTY_TXT_H    86

// Colour palette of the decoder screens (filled in setup()).
uint16_t C_BG, C_BG2, C_PANEL, C_GRID, C_CYAN, C_GREEN, C_RED, C_BLUE,
         C_YELLOW, C_GREY, C_WHITE;

#ifdef IhaveSI5351
Si5351wire si5351wire;
#endif

// Interrupt handler of the rotary encoder: stores +1 / -1 in encoderCount (ignored while the EEPROM is written).
void IRAM_ATTR RotaryEncFreq() {

  if (!writingEeprom) {
    encoderStatus = encoder.process();
    if (encoderStatus) {
      if (encoderStatus == DIR_CW) encoderCount = 1; else encoderCount = -1;
    }
  }
}

// Packs the on/off options of the SETUP menu into one 16-bit field (boolOpt) for EEPROM storage.
void OPTpack() {

  boolOpt = 0;
  boolOpt += digitLigth   * 1;
  boolOpt += batShow      * 2;
  boolOpt += langRetroEN  * 4;
  boolOpt += beeperOn     * 8;
  boolOpt += VHFon        * 16;
  boolOpt += loadMemory   * 32;
  boolOpt += memoPreset   * 64;
  boolOpt += saverOn      * 128;
  boolOpt += screenV      * 256;
  boolOpt += displayOff   * 512;
  boolOpt += SCANaccuracy * 1024;
  boolOpt += displayPower * 2048;
  boolOpt += RDSalways    * 4096;
  boolOpt += seekAccuracy * 8192;
}

// Restores every option flag from boolOpt (inverse of OPTpack).
void OPTunpack() {

  digitLigth    = bool((boolOpt >>  0) & 1);
  batShow       = bool((boolOpt >>  1) & 1);
  langRetroEN   = bool((boolOpt >>  2) & 1);
  beeperOn      = bool((boolOpt >>  3) & 1);
  VHFon         = bool((boolOpt >>  4) & 1);
  loadMemory    = bool((boolOpt >>  5) & 1);
  memoPreset    = bool((boolOpt >>  6) & 1);
  saverOn       = bool((boolOpt >>  7) & 1);
  screenV       = bool((boolOpt >>  8) & 1);
  displayOff    = bool((boolOpt >>  9) & 1);
  SCANaccuracy  = bool((boolOpt >> 10) & 1);
  displayPower  = bool((boolOpt >> 11) & 1);
  RDSalways     = bool((boolOpt >> 12) & 1);
  seekAccuracy  = bool((boolOpt >> 13) & 1);
}

// Packs the scanner settings (min / max step, auto step, accuracy) into one byte.
void scanOPTpack() {

  SCANscale = uint8_t((autoSCANstep * 128) + (maxSCANstep * 8) + (minSCANstep * 8));
  if (countScanSignal == 3) SCANaccuracy = true; else SCANaccuracy = false;
}

// Restores the scanner settings (inverse of scanOPTpack).
void scanOPTunpack() {

  if (SCANscale > 128) autoSCANstep = true; else autoSCANstep = false;
  minSCANstep = float(SCANscale & 0x07) / 8;
  maxSCANstep = float(SCANscale & 0x78) / 8;
  if (SCANaccuracy) countScanSignal = 3; else countScanSignal = 1;
}

// WiFi configuration UI helpers.
void wifiEnterScreen();
void wifiDrawScreen();
void wifiTick();
void wifiHandleTouch(uint16_t tx, uint16_t ty);
void wifiStartScan();
void wifiStartConnection();
void wifiAutoConnectAtBoot();
void wifiRequestDisconnect();
void wifiCredSave(const String &ssid, const String &pass);
void wifiAutoSet(bool on);

// Web server helpers (defined later in this file).
void remoteExecute(char *line);
bool remoteIsQuery(const char *line);
static void remoteDispatchLine(char *line);
static void saverRdsTick();
void setupWebServer();
void webTick();
void onWsEvent(uint8_t num, WStype_t type, uint8_t *payload, size_t len);
static void wsBroadcast(const String &line);

// Boot sequence: pins, I2C, display and touch, oscillator, EEPROM settings, Si4735 start-up (FM / AM or SSB patch),
// first screen and background tasks.
void setup() {

  Serial.setRxBufferSize(1024);
  Serial.begin(115200);
  pinMode(DISPLAY_LED, OUTPUT);

  digitalWrite(DISPLAY_LED, 0);
  Wire.begin(ESP32_I2C_SDA, ESP32_I2C_SCL);
  si4735.setI2CStandardMode();

  ledcSetup(LedChannelforTFT, LedFreq, LedResol);
  ledcAttachPin(DISPLAY_LED, LedChannelforTFT);

  int16_t si4735Addr = si4735.getDeviceI2CAddress(RESET_PIN);

  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.disconnect(false, false);



  Beep(1, 200);
  tft.init();

  tft.setRotation(1);
  uint16_t calData[5] = { 387, 3530, 246, 3555, 7 };
  tft.setTouch(calData);

  C_BG     = tft.color565(3, 8, 20);
  C_BG2    = tft.color565(0, 0, 0);
  C_PANEL  = tft.color565(10, 28, 52);
  C_GRID   = tft.color565(26, 56, 84);
  C_CYAN   = tft.color565(0, 220, 255);
  C_GREEN  = tft.color565(0, 230, 90);
  C_RED    = tft.color565(255, 60, 80);
  C_BLUE   = tft.color565(60, 140, 255);
  C_YELLOW = tft.color565(255, 215, 40);
  C_GREY   = tft.color565(110, 130, 150);
  C_WHITE  = TFT_WHITE;

#ifdef IhaveSI5351
  si5351wire.output_enable(CLK_Xtal, 1);
  if (si5351wire.init(SI5351wire_CRYSTAL_LOAD_8PF, CLK_Xtal, 0) == false)
  {
    Serial.println ( "SI5351 not found" );
  }

  si5351wire.set_correction(0, SI5351wire_PLL_INPUT_XO);

  si5351wire.set_freq(FreqSI5351, CLK_Xtal);
#endif

  if (!EEPROM.begin(EEPROM_SIZE))
  {
    tft.fillScreen(TFT_BLACK);
    tft.setCursor(0, 0);
    tft.println(F("failed to initialise EEPROM"));
    Serial.println(F("failed to initialise EEPROM"));
    while (1);
  }

  tft.fillScreen(TFT_BLACK);
  delay(500);
  tft.setCursor(7, 50);
  tft.setTextSize(2);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);

  Serial.println("     SI4735/32 Radio");
  Serial.println("Version 5.2b 17-09-2022");

  tft.println("SI4735/32  Radio");
  tft.setCursor(7, 70);
  tft.println(" Version 5.2b");
  tft.setCursor(7, 95);
  tft.println(" 17-09-2022");
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setCursor(7, 120);
  tft.println(" IU4ALH Mod.- Github");
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setTextSize(1);
  tft.setCursor(0, 220);

  tft.setCursor(0, 230);

  tft.setTextSize(2);
  tft.setCursor(7, 170);
  delay(1000);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  if ( si4735Addr == 0 ) {
    tft.setTextColor(TFT_RED, TFT_BLACK);
    tft.print("Si4735 not detected");
    Serial.println("Si4735 not detected");
    while (1);
  } else {
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.print("Si473X addr :  ");
    tft.println(si4735Addr, HEX);
  }

  delay(1500);

  if (EEPROM.read(offsetEEPROM) != storage.chkDigit || analogRead(ENCODER_SWITCH) < 500) {
    ErrorBeep();
    Serial.println(F("Writing defaults...."));
    saveConfig();
  }
  loadConfig();
  printConfig();

  pinMode(ENCODER_PIN_A , INPUT_PULLUP);
  pinMode(ENCODER_PIN_B , INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(ENCODER_PIN_A), RotaryEncFreq, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENCODER_PIN_B), RotaryEncFreq, CHANGE);
  si4735.setAudioMuteMcuPin(AUDIO_MUTE);

  for (int i = 0; i <= lastBand; i++) bandMode[i] = band[i].prefmod;

  if (si4735Addr == 17)
  {
    si4735.setDeviceI2CAddress(0);
  }
  else
  {
    si4735.setDeviceI2CAddress(1);
  }

  bandIdx                   =  storage.bandIdx;
  band[bandIdx].currentFreq =  storage.Freq;
  currentMode               =  storage.currentMode;
  bwIdxSSB                  =  storage.bwIdxSSB;
  bwIdxAM                   =  storage.bwIdxAM;
  bwIdxFM                   =  storage.bwIdxFM;
  ssIdxMW                   =  storage.ssIdxMW;
  ssIdxAM                   =  storage.ssIdxAM;
  ssIdxFM                   =  storage.ssIdxFM;
  currentBFO                =  storage.currentBFO;
  currentBFOmanu            =  storage.currentBFOmanu;
  AGCgain                   =  storage.AGCgain;
  currentVOL                =  storage.currentVOL;
  currentBFOStep            =  storage.currentBFOStep;
  RDS                       =  storage.RDS;
  FreqSI5351                =  storage.FreqSI5351;
  currentBrightness         =  storage.currentBrightness;
  currentAGCgain            =  storage.currentAGCgain;
  calibratvalSI5351         =  storage.calibratvalSI5351;
  band[ 1].lastmanuBFO      =  storage.BFOLW;
  band[ 2].lastmanuBFO      =  storage.BFOMW;
  band[ 3].lastmanuBFO      =  storage.BFO600M;
  band[ 4].lastmanuBFO      =  storage.BFO630M;
  band[ 5].lastmanuBFO      =  storage.BFO160M;
  band[ 6].lastmanuBFO      =  storage.BFO120M;
  band[ 7].lastmanuBFO      =  storage.BFO90M;
  band[ 8].lastmanuBFO      =  storage.BFO80M;
  band[ 9].lastmanuBFO      =  storage.BFO75M;
  band[10].lastmanuBFO      =  storage.BFO60M;
  band[11].lastmanuBFO      =  storage.BFO49M;
  band[12].lastmanuBFO      =  storage.BFO40M;
  band[13].lastmanuBFO      =  storage.BFO41M;
  band[14].lastmanuBFO      =  storage.BFO31M;
  band[15].lastmanuBFO      =  storage.BFO30M;
  band[16].lastmanuBFO      =  storage.BFO25M;
  band[17].lastmanuBFO      =  storage.BFO22M;
  band[18].lastmanuBFO      =  storage.BFO20M;
  band[19].lastmanuBFO      =  storage.BFO19M;
  band[20].lastmanuBFO      =  storage.BFO17M;
  band[21].lastmanuBFO      =  storage.BFO16M;
  band[22].lastmanuBFO      =  storage.BFO15M;
  band[23].lastmanuBFO      =  storage.BFO15H;
  band[24].lastmanuBFO      =  storage.BFO13M;
  band[25].lastmanuBFO      =  storage.BFO12M;
  band[26].lastmanuBFO      =  storage.BFO11M;
  band[27].lastmanuBFO      =  storage.BFOCB;
  band[28].lastmanuBFO      =  storage.BFO10M;
  band[29].lastmanuBFO      =  storage.BFOSW;

  if (storage.chk4 == '@') {
    PresetId                  =  storage.PresetId;
    currentPRES               =  storage.currentPRES;
    bandRetro[0].currentFreq  =  float(storage.currentFreqRetro0) / 100;
    bandRetro[1].currentFreq  =  float(storage.currentFreqRetro1) / 100;
    bandRetro[2].currentFreq  =  float(storage.currentFreqRetro2);
    bandRetro[3].currentFreq  =  float(storage.currentFreqRetro3);
    bandRetro[4].currentFreq  =  float(storage.currentFreqRetro4);
    bandRetro[5].currentFreq  =  float(storage.currentFreqRetro5);
    bandRetro[6].currentFreq  =  float(storage.currentFreqRetro6);
    bandRetro[7].currentFreq  =  float(storage.currentFreqRetro7);
    bandRetro[8].currentFreq  =  float(storage.currentFreqRetro8);
    saverTime                 =  storage.saverTime;
    RETROband                 =  storage.RETROband;
    SCANscale                 =  storage.SCANscale;
    boolOpt                   =  storage.boolOpt;
  } else {
    storage.chk4              =  '@';
    PresetId                  =  777;
    currentPRES               =  0;
    bandRetro[0].currentFreq  =  8750;
    bandRetro[1].currentFreq  =  6400;
    bandRetro[2].currentFreq  =  153;
    bandRetro[3].currentFreq  =  522;
    bandRetro[4].currentFreq  =  2300;
    bandRetro[5].currentFreq  =  5900;
    bandRetro[6].currentFreq  =  9400;
    bandRetro[7].currentFreq  =  13570;
    bandRetro[8].currentFreq  =  18900;
    saverTime                 =  10;
    RETROband                 =  0;
    SCANscale                 =  193;
    boolOpt                   =  5277;
  }

  if (storage.chk5 == '@') {
    currentSquelch =  storage.SquelchVal;
  } else {
    storage.chk5              = '@';
    storage.SquelchVal        = 0;
  }

  OPTunpack();
  scanOPTunpack();

  pressed = tft.getTouch(&x, &y);
  if (pressed) {
    ErrorBeep();
    screenV = !screenV;
  }
  screenRotate();

  if (VHFon) band[0].minimumFreq = 6400; else band[0].minimumFreq = 8750;

  for (int i = 0; i <= lastMemoBank; i++) {
    if (i > lastMemoBankFile) {
      MemoBank[i].freq = 0;
      MemoBank[i].band = 0;
      for (int j = 0; j < 21; j++) MemoBank[i].Name[j] = char(32);
    } else {
      MemoBank[i].freq = MemoBankFile[i].freq;
      MemoBank[i].band = MemoBankFile[i].band + (MemoBankFile[i].mode * 32);
      int n = 0;
      int j = 0;
      while (MemoBankFile[i].Name[j] != NULL and n < 21) {
        if (char(MemoBankFile[i].Name[j]) < 208) {
          MemoBank[i].Name[n] = MemoBankFile[i].Name[j];
          n++;
        }
        j++;
      }
      if (n < 21) for (int j = n; j < 21; j++) MemoBank[i].Name[j] = char(32);
    }
  }
  if (loadMemory) {
    saveMemo();
    loadMemory = false;
  }
  loadMemo();

#ifdef IhaveCrystal
  if (bandIdx == 0) si4735.setup(RESET_PIN, FM_BAND_TYPE);
  else si4735.setup(RESET_PIN, 1);
  if (bandIdx != 0) si4735.setAM();
#endif

#ifdef IhaveSI5351
  si5351wire.set_freq(FreqSI5351, CLK_Xtal);
  si4735.setRefClock(32768);
  si4735.setRefClockPrescaler(1);
  if (bandIdx == 0)  si4735.setup(RESET_PIN, -1, POWER_UP_FM, SI473X_ANALOG_AUDIO, XOSCEN_RCLK);
  else si4735.setup(RESET_PIN, -1, POWER_UP_AM, SI473X_ANALOG_AUDIO, XOSCEN_RCLK);
  if (bandIdx != 0) si4735.setAM();
#endif

  if (!displayPower) ledcWrite(LedChannelforTFT, currentBrightness);
  freqstep = 1000;
  previousBFO = -1;
  band[bandIdx].lastBFO  = currentBFO;
  freqDec = currentBFO;
  band[bandIdx].prefmod = currentMode;
  si4735.setVolume(currentVOL);
  previousVOL = currentVOL;
  previousAGCgain = currentAGCgain;
  BandSet();
  currentFrequency = previousFrequency = band[bandIdx].currentFreq;
  Beep(2, 200);
  encBut = 600;
  x = y = 0;
  DrawFila();
  si4735.setSeekFmSpacing(10);
  si4735.setSeekFmLimits(band[0].minimumFreq, band[0].maximumFreq);
  si4735.setSeekAmRssiThreshold(50);
  si4735.setSeekAmSrnThreshold(20);
  si4735.setSeekFmRssiThreshold(5);
  si4735.setSeekFmSrnThreshold(5);
  xTaskCreate(SaveInEeprom, "SaveInEeprom", 3072, NULL, 1, NULL);

  // Serialize WebSocket access across the main loop and the SSTV TX task.
  // A recursive mutex is required because wsServer.loop() may invoke callbacks
  // that call wsBroadcast() from the same task.
  wsMutex = xSemaphoreCreateRecursiveMutex();
  sstvTxQueue = xQueueCreate(SSTV_TX_QUEUE_LEN, sizeof(sstv::SstvLine));
  if (wsMutex && sstvTxQueue) {
    BaseType_t taskOk = xTaskCreatePinnedToCore(
      sstvTxTask, "SstvTx", 4096, NULL, 1, NULL, 0);
    if (taskOk == pdPASS) {
      Serial.printf("[sstv] TX queue: %u lineas, %u bytes/linea\n",
                    (unsigned)SSTV_TX_QUEUE_LEN,
                    (unsigned)sizeof(sstv::SstvLine));
    } else {
      Serial.println("[sstv] ERROR: no se pudo crear la tarea TX");
      vQueueDelete(sstvTxQueue);
      sstvTxQueue = NULL;
    }
  } else {
    Serial.printf("[sstv] ERROR creando mutex/cola (mutex=%s, cola=%s)\n",
                  wsMutex ? "OK" : "ERROR", sstvTxQueue ? "OK" : "ERROR");
    if (sstvTxQueue) { vQueueDelete(sstvTxQueue); sstvTxQueue = NULL; }
    if (wsMutex) { vSemaphoreDelete(wsMutex); wsMutex = NULL; }
  }

  rttyPrefs.begin("rtty", true);
  rttyBaudIdx  = constrain((int)rttyPrefs.getUChar("baud", 0), 0, 2);
  rttyShiftIdx = constrain((int)rttyPrefs.getUChar("shift", 0), 0, 2);
  rttyLowHz    = rttyPrefs.getFloat("low", 2125.0f);
  rttyReverse  = rttyPrefs.getBool("rev", false);
  rttyUsos     = rttyPrefs.getBool("usos", false);
  rttyPrefs.end();

  // Reconnect to the saved WiFi network (if any and if the automatic connection is enabled).
  wifiAutoConnectAtBoot();

  delay(10);
}

// FreeRTOS task: periodically copies the live settings into "storage" and writes them to EEPROM when they change.
void SaveInEeprom (void* arg)  {

  while (1) {
    OPTpack();
    scanOPTpack();

    storage.bandIdx           = bandIdx;
    storage.Freq              = band[bandIdx].currentFreq;
    storage.currentMode       = currentMode;
    storage.bwIdxSSB          = bwIdxSSB;
    storage.bwIdxAM           = bwIdxAM;
    storage.bwIdxFM           = bwIdxFM;
    storage.ssIdxMW           = ssIdxMW;
    storage.ssIdxAM           = ssIdxAM;
    storage.ssIdxFM           = ssIdxFM;
    storage.currentBFO        = currentBFO;
    storage.currentBFOmanu    = currentBFOmanu;
    storage.AGCgain           = AGCgain;
    storage.currentVOL        = currentVOL;
    storage.currentBFOStep    = currentBFOStep;
    storage.RDS               = RDS;
    storage.FreqSI5351        = FreqSI5351;
    storage.currentBrightness = currentBrightness;
    storage.currentAGCgain    = currentAGCgain;
    storage.calibratvalSI5351 = calibratvalSI5351;
    storage.BFOLW = band[1].lastmanuBFO;
    storage.BFOMW = band[2].lastmanuBFO;
    storage.BFO600M = band[3].lastmanuBFO;
    storage.BFO630M = band[4].lastmanuBFO;
    storage.BFO160M = band[5].lastmanuBFO;
    storage.BFO120M = band[6].lastmanuBFO;
    storage.BFO90M = band[7].lastmanuBFO;
    storage.BFO80M = band[8].lastmanuBFO;
    storage.BFO75M = band[9].lastmanuBFO;
    storage.BFO60M = band[10].lastmanuBFO;
    storage.BFO49M = band[11].lastmanuBFO;
    storage.BFO40M = band[12].lastmanuBFO;
    storage.BFO41M = band[13].lastmanuBFO;
    storage.BFO31M = band[14].lastmanuBFO;
    storage.BFO30M = band[15].lastmanuBFO;
    storage.BFO25M = band[16].lastmanuBFO;
    storage.BFO22M = band[17].lastmanuBFO;
    storage.BFO20M = band[18].lastmanuBFO;
    storage.BFO19M = band[19].lastmanuBFO;
    storage.BFO17M = band[20].lastmanuBFO;
    storage.BFO16M = band[21].lastmanuBFO;
    storage.BFO15M = band[22].lastmanuBFO;
    storage.BFO15H = band[23].lastmanuBFO;
    storage.BFO13M = band[24].lastmanuBFO;
    storage.BFO12M = band[25].lastmanuBFO;
    storage.BFO11M = band[26].lastmanuBFO;
    storage.BFOCB  = band[27].lastmanuBFO;
    storage.BFO10M = band[28].lastmanuBFO;
    storage.BFOSW  = band[29].lastmanuBFO;
    storage.PresetId = PresetId;
    storage.currentPRES = currentPRES;
    storage.currentFreqRetro0 = uint16_t(bandRetro[0].currentFreq * 100);
    storage.currentFreqRetro1 = uint16_t(bandRetro[1].currentFreq * 100);
    storage.currentFreqRetro2 = uint16_t(bandRetro[2].currentFreq);
    storage.currentFreqRetro3 = uint16_t(bandRetro[3].currentFreq);
    storage.currentFreqRetro4 = uint16_t(bandRetro[4].currentFreq);
    storage.currentFreqRetro5 = uint16_t(bandRetro[5].currentFreq);
    storage.currentFreqRetro6 = uint16_t(bandRetro[6].currentFreq);
    storage.currentFreqRetro7 = uint16_t(bandRetro[7].currentFreq);
    storage.currentFreqRetro8 = uint16_t(bandRetro[8].currentFreq);
    storage.saverTime = saverTime;
    storage.RETROband = RETROband;
    storage.SCANscale = SCANscale;
    storage.boolOpt = boolOpt;
    storage.SquelchVal = currentSquelch;

    for (unsigned int t = 0; t < sizeof(storage); t++) {
      if ((t & 31) == 0) delay(1);
      if (EEPROM.read(offsetEEPROM + t) != *((char*)&storage + t)) {
        EEPROM.write(offsetEEPROM + t, *((char*)&storage + t));
      }
    }

    for (unsigned int t = 0; t < sizeof(MemoBank); t++) {
      if ((t & 31) == 0) delay(1);
      if (EEPROM.read(offsetMemoEEPROM + t) != *((char*)&MemoBank + t)) {
        EEPROM.write(offsetMemoEEPROM + t, *((char*)&MemoBank + t));
      }
    }

    writingEeprom = true;
    EEPROM.commit();
    writingEeprom = false;
    vTaskDelay(5000 / portTICK_RATE_MS);
  }

}

// Writes the user memory bank to EEPROM.
void saveMemo() {

  delay(10);
  for (unsigned int t = 0; t < sizeof(MemoBank); t++) {
    if (EEPROM.read(offsetMemoEEPROM + t) != *((char*)&MemoBank + t)) {
      EEPROM.write(offsetMemoEEPROM + t, *((char*)&MemoBank + t));
    }
  }
  EEPROM.commit();
}

// Reads the user memory bank from EEPROM.
void loadMemo() {

  if (EEPROM.read(offsetEEPROM + 0) == storage.chkDigit) {
    for (unsigned int t = 0; t < sizeof(MemoBank); t++)
      *((char*)&MemoBank + t) = EEPROM.read(offsetMemoEEPROM + t);
    Serial.println("Load config done");
  }
}

// Writes the settings structure to EEPROM.
void saveConfig() {

  delay(10);
  for (unsigned int t = 0; t < sizeof(storage); t++) {
    if (EEPROM.read(offsetEEPROM + t) != *((char*)&storage + t)) {
      EEPROM.write(offsetEEPROM + t, *((char*)&storage + t));
    }
  }
  EEPROM.commit();
}

// Reads the settings structure from EEPROM.
void loadConfig() {

  if (EEPROM.read(offsetEEPROM + 0) == storage.chkDigit) {
    for (unsigned int t = 0; t < sizeof(storage); t++)
      *((char*)&storage + t) = EEPROM.read(offsetEEPROM + t);
    Serial.println("Load config done");
  }
}

// Prints the stored configuration on the serial port (debug).
void printConfig() {

  Serial.print("Storage = ");
  Serial.println(sizeof(storage));
  if (EEPROM.read(offsetEEPROM) == storage.chkDigit) {
    for (unsigned int t = 0; t < sizeof(storage); t++)
      Serial.write(EEPROM.read(offsetEEPROM + t));
    Serial.println();
  }
}

// Applies the modulation of the current band, loading the SSB patch only when it is needed.
void BandSet()  {

  if (bandIdx == 0) currentMode = FM;
  if ((currentMode == AM) or (currentMode == FM)) {
    ssbLoaded = false;
  }
  if ((currentMode == LSB) or  (currentMode == USB))
  {
    if (ssbLoaded == false) {
      loadSSB();
    }
  }
  useBand();
  setBandWidth();
  checkAGC();
}

// Tunes the receiver to the selected band: limits, frequency, step, bandwidth, BFO and modulation.
void useBand()  {

  if ((band[bandIdx].bandType == MW_BAND_TYPE) || (band[bandIdx].bandType == LW_BAND_TYPE)) {
    band[bandIdx].currentStep = ssIdxMW;
  }
  if (band[bandIdx].bandType == SW_BAND_TYPE) {
    band[bandIdx].currentStep = ssIdxAM;
  }
  if (band[bandIdx].bandType == FM_BAND_TYPE)
  {
    bfoOn = false;
    si4735.setTuneFrequencyAntennaCapacitor(0);
    delay(100);
    band[bandIdx].currentStep = ssIdxFM;
    si4735.setFM(band[bandIdx].minimumFreq, band[bandIdx].maximumFreq, band[bandIdx].currentFreq, band[bandIdx].currentStep);
    si4735.setFMDeEmphasis(1);
    ssbLoaded = false;
    si4735.RdsInit();
    si4735.setRdsConfig(1, 2, 2, 2, 2);
  }
  else
  {
    if (band[bandIdx].bandType == MW_BAND_TYPE || band[bandIdx].bandType == LW_BAND_TYPE) {
      si4735.setTuneFrequencyAntennaCapacitor(0);
    } else {
      si4735.setTuneFrequencyAntennaCapacitor(1);
    }
    if (ssbLoaded)
    {
      si4735.setSSB(band[bandIdx].minimumFreq, band[bandIdx].maximumFreq, band[bandIdx].currentFreq, band[bandIdx].currentStep, currentMode);

      si4735.setSSBBfo(currentBFO + currentBFOmanu);
      int temp = 1;
      si4735.setFrequencyStep(temp);
      band[bandIdx].currentStep = temp;
    }
    else
    {
      si4735.setAM(band[bandIdx].minimumFreq, band[bandIdx].maximumFreq, band[bandIdx].currentFreq, band[bandIdx].currentStep);

      bfoOn = false;
    }
  }
  delay(100);

}

// Sends the selected bandwidth (per modulation) to the Si4735.
void setBandWidth()  {

  if (currentMode == LSB || currentMode == USB)
  {
    si4735.setSSBAudioBandwidth(bwIdxSSB);

    if (bwIdxSSB == 0 || bwIdxSSB == 4 || bwIdxSSB == 5)
      si4735.setSBBSidebandCutoffFilter(0);
    else
      si4735.setSBBSidebandCutoffFilter(1);
  }
  if (currentMode == AM)
  {
    si4735.setBandwidth(bwIdxAM, 0);
  }
  if (currentMode == FM)
  {
    si4735.setFmBandwidth(bwIdxFM);
  }
}

// Resets the Si4735 and uploads the SSB patch.
void loadSSB()  {

  si4735.reset();
  si4735.queryLibraryId();
  si4735.patchPowerUp();
  delay(50);
  si4735.setI2CFastMode();

  si4735.downloadPatch(ssb_patch_content, size_content);
  si4735.setI2CStandardMode();

  si4735.setSSBConfig(bwIdxSSB, 1, 0, 1, 0, 1);
  delay(25);
  ssbLoaded = true;
}

// Handles one key of the numeric keypad and builds the frequency being typed.
void Freqcalq(int keyval)  {

  if (keyval > 11) {
    tft.fillRect(0, 80, 240, 40, TFT_NAVY);
    if (keyval == 12) {

      if (fact == 1) DisplayfreqNew = float(int(DisplayfreqNew / 100)) * 10;
      if (fact == 10) {
        Decipoint = false;
        fact = 1;
      }
      if (fact == 100) {
        dpfrq = 0;
        fact = 10;
      }
      if (fact == 1000) {
        dpfrq = float(int(dpfrq * 10)) / 10;
        fact = 100;
      }
    } else {

      DisplayfreqNew = 0;
      dpfrq = 0;
      fact = 1;
      Decipoint = false;
    }
  } else {
    if (Decipoint) {
      if (keyval < 10 and fact < 1000) {
        dpfrq = dpfrq + keyval / fact;
        fact = fact * 10;
      }
    } else {
      if ((DisplayfreqNew + keyval) <= 30000) DisplayfreqNew = (DisplayfreqNew + keyval) * 10;
    }
  }
  tft.setTextDatum(BL_DATUM);
  tft.setTextSize(3);
  float realFreq = (DisplayfreqNew / 10) + dpfrq;
  if ((realFreq > 0 and realFreq < 31) or (realFreq >= 64 and realFreq <= 108) or (realFreq > 152 and realFreq <= 30000)) tft.setTextColor(TFT_WHITE, TFT_NAVY); else tft.setTextColor(TFT_RED, TFT_NAVY);
  tft.setCursor(10, 90);
  String hhz = "    ";
  if (DisplayfreqNew > 0) {
    if (Decipoint) {
      hhz = " MHz";
      if (fact == 10) {
        tft.print((DisplayfreqNew / 10), 0);
        tft.print(".");
      }
      if (fact == 100) tft.print(((DisplayfreqNew / 10) + dpfrq), 1);
      if (fact == 1000) tft.print(((DisplayfreqNew / 10) + dpfrq), 2);
    } else {
      int khz = trunc(DisplayfreqNew / 10000);
      int hz = (DisplayfreqNew - (khz * 10000)) / 10;
      char s[16] = {'\0'};
      if (realFreq < 153) {
        snprintf(s, sizeof(s), "%i", hz);
        if ((realFreq > 0 and realFreq < 31) or (realFreq >= 64 and realFreq <= 108)) hhz = " MHz";
      } else {
        hhz = " KHz";
        if (realFreq < 1000) snprintf(s, sizeof(s), "%i", hz); else snprintf(s, sizeof(s), "%i %03i", khz, hz);
      }
      tft.drawString(s, 10, 114);
    }
  } else tft.print("0");
  if (!Decipoint and DisplayfreqNew >= (band[0].minimumFreq / 10) and DisplayfreqNew <= (band[0].maximumFreq / 10)) drawButton(L_FREQ, 9, B_NORMAL); else drawButton(L_FREQ, 9, B_BLOCK);
  tft.setTextSize(2);
  tft.setTextColor(TFT_YELLOW, TFT_NAVY);
  tft.drawString(hhz, 186, 114);
}

// Converts the RSSI into the number of lit segments of the S-meter.
void Smeter() {

  int spoint;
  if (currentMode != FM) {

    if ((rssi >= 0) and (rssi <=  1)) spoint =  12;
    if ((rssi >  1) and (rssi <=  2)) spoint =  24;
    if ((rssi >  2) and (rssi <=  3)) spoint =  36;
    if ((rssi >  3) and (rssi <=  4)) spoint =  48;
    if ((rssi >  4) and (rssi <= 10)) spoint =  48 + (rssi - 4) * 2;
    if ((rssi > 10) and (rssi <= 16)) spoint =  60 + (rssi - 10) * 2;
    if ((rssi > 16) and (rssi <= 22)) spoint =  72 + (rssi - 16) * 2;
    if ((rssi > 22) and (rssi <= 28)) spoint =  84 + (rssi - 22) * 2;
    if ((rssi > 28) and (rssi <= 34)) spoint =  96 + (rssi - 28) * 2;
    if ((rssi > 34) and (rssi <= 44)) spoint = 108 + (rssi - 34) * 2;
    if ((rssi > 44) and (rssi <= 54)) spoint = 124 + (rssi - 44) * 2;
    if ((rssi > 54) and (rssi <= 64)) spoint = 140 + (rssi - 54) * 2;
    if ((rssi > 64) and (rssi <= 74)) spoint = 156 + (rssi - 64) * 2;
    if ((rssi > 74) and (rssi <= 84)) spoint = 172 + (rssi - 74) * 2;
    if ((rssi > 84) and (rssi <= 94)) spoint = 188 + (rssi - 84) * 2;
    if  (rssi > 94)                   spoint = 204;
    if  (rssi > 95)                   spoint = 208;
  }
  else
  {

    if  (rssi <  1) spoint = 36;
    if ((rssi >  1) and (rssi <=  2)) spoint =  60;
    if ((rssi >  2) and (rssi <=  8)) spoint =  84 + (rssi - 2) * 2;
    if ((rssi >  8) and (rssi <= 14)) spoint =  96 + (rssi - 8) * 2;
    if ((rssi > 14) and (rssi <= 24)) spoint = 108 + (rssi - 14) * 2;
    if ((rssi > 24) and (rssi <= 34)) spoint = 124 + (rssi - 24) * 2;
    if ((rssi > 34) and (rssi <= 44)) spoint = 140 + (rssi - 34) * 2;
    if ((rssi > 44) and (rssi <= 54)) spoint = 156 + (rssi - 44) * 2;
    if ((rssi > 54) and (rssi <= 64)) spoint = 172 + (rssi - 54) * 2;
    if ((rssi > 64) and (rssi <= 74)) spoint = 188 + (rssi - 64) * 2;
    if  (rssi > 74)                   spoint = 204;
    if  (rssi > 76)                   spoint = 208;
  }

  int tik = 0;
  int met = spoint + 2;
  while (met > 11 and tik < 9) {
    if (tik) tft.fillRect(Xsmtr + 20 + (tik * 12), Ysmtr + 38 , 10, 6, TFT_ORANGE); else tft.fillRect(Xsmtr + 15, Ysmtr + 38 , 15, 6, TFT_RED);
    met -= 12;
    tik++;
  }
  while (met > 15 and tik < 15) {
    tft.fillRect(Xsmtr + 20 + ((tik - 9) * 16) + 108, Ysmtr + 38 , 14, 6, TFT_GREEN);
    met -= 16;
    tik++;
  }
  if (tik == 15 and met > 4) {
    tft.fillRect(Xsmtr + 20 + 204, Ysmtr + 38, 3, 6, TFT_ORANGE);
  } else {
    tft.fillRect(Xsmtr + 22 + spoint - met, Ysmtr + 38, 207 - (2 + spoint) + met, 6, TFT_BLACK);
  }
}

// Reads the battery voltage and updates the battery icon (about every 10 seconds).
void Battery() {

  float vsupply = 3.324 * analogRead(BAT_INFO) / 2047;
  int bat = map(int(vsupply * 100), 270, 405, 0, 100);
  if ((FirstLayer or ThirdLayer) and ((elapsedBat + 10000) < millis())) {
    if (bat < 0) bat = 0;
    if (bat > 100) bat = 100;
    int colorBatt = TFT_WHITE;
    if (bat < 15) colorBatt = TFT_ORANGE;
    if (bat < 5) colorBatt = 64528;
    tft.drawRect(XVolInd + 175, YVolInd + 4, 48, 18, colorBatt);
    tft.drawRect(XVolInd + 224, YVolInd + 8, 2, 10, colorBatt);
    tftRusSetFont(T1012_T);
    tftRusSetSize(1);
    tftRusSetColor(TFT_WHITE, TFT_NAVY);
    tftRusSetDatum(BC_T);
    tftRusSetStyle(NRG_T);
    if (batVolt) {
      tftRusPrint(String(vsupply, 2) + "V", XVolInd + 199, YVolInd + 19);
    } else {
      int tmp = (46 - tftRusTextWidth(String(bat) + "%")) / 2;
      tft.fillRect(XVolInd + 176, YVolInd + 5, tmp, 16, TFT_NAVY);
      tft.fillRect(XVolInd + 221 - tmp, YVolInd + 5, tmp, 16, TFT_NAVY);
      tftRusPrint(String(bat) + "%", XVolInd + 199, YVolInd + 19);
    }
  }
  if ((elapsedBat + 10000) < millis()) {
    elapsedBat = millis();
    if (bat < 5) ErrorBeep();
  }
}

// Shows the volume value on the volume bar.
void VolumeIndicator(int val) {

  tft.setTextColor(TFT_WHITE, TFT_GREY);
  tft.setTextSize(1);
  tft.setCursor(XVolInd + 57, YVolInd + 3);
  tft.print("VOLUME");
  val = map(val, MinVOL, MaxVOL, 0, 128);
  tft.fillRect(XVolInd + 15, YVolInd + 16 , (2 + val), 6, TFT_MAGENTA);
  tft.fillRect(XVolInd + 17 + val, YVolInd + 16 , 130 - (2 + val), 6, TFT_NAVY);
}

// Shows the backlight level on the volume bar.
void brightnessIndicator(int val) {

  tft.setTextColor(TFT_RED, TFT_GREY);
  tft.setTextSize(1);
  tft.setCursor(XVolInd + 57, YVolInd + 3);
  tft.print("BRIGHT");
  val = map(val, MinBrightness, MaxBrightness, 0, 128);
  tft.fillRect(XVolInd + 15, YVolInd + 16 , (2 + val), 6, TFT_RED);
  tft.fillRect(XVolInd + 17 + val, YVolInd + 16 , 130 - (2 + val), 6, TFT_MAROON);
}

// Screen saver: blanks the screen (optionally with a moving frequency) until touch, encoder or push-button activity.
void saver() {

  float freq;
  remoteInSaver = true;
  tft.fillScreen(TFT_BLACK);
  if (displayOff) {
    if (displayPower) digitalWrite(DISPLAY_LED, 1); else ledcWrite(LedChannelforTFT, MinBrightness);
  }
  if (saverOn) {
    Saver = true;
    SEEK = false;
    bright = false;
    AGCgainbut = false;
    freq = si4735.getFrequency();
    if (SCANbut) freq = currentScanFreq + int((currentScanLine - 159 + deltaScanLine) * SCANstep);
    else if (currentMode == LSB || currentMode == USB || currentMode == CW) freq -= int(currentBFO / 1000);
  }

  uint32_t lastSaverRdsMs = 0;
  while ((((pressed == false) and (encoderCount == 0) and (encoderButton == 0) and (analogRead(ENCODER_SWITCH) > 500)) and !remoteWake) or (writingEeprom)) {
    // remotePoll() services HTTP/WebSocket and Serial on every saver pass.
    remotePoll();
    remoteStatusTick();

    // RDS is polled in the background, but its TFT drawing is suppressed.
    if ((uint32_t)(millis() - lastSaverRdsMs) >= 150UL) {
      lastSaverRdsMs = millis();
      saverRdsTick();
    }

    pressed = tft.getTouch(&x, &y);
    if (saverOn) {
      int t = posSaver;
      posSaver++;
      if (posSaver == 500) posSaver = 0;
      for (int i = 0; i < 63; i++) {
        int c = 31 - abs(i - 31);
        if (t < 200) {
          tft.drawPixel(saverX - 10 + t, saverY - 5, (c * 64) + c);
        } else if (t >= 200 and t < 250) {
          tft.drawPixel(saverX + 189, saverY - 205 + t, (c * 64) + c);
        } else if (t >= 250 and t < 450) {
          tft.drawPixel(saverX + 439 - t, saverY + 44, (c * 64) + c);
        } else {
          tft.drawPixel(saverX - 10, saverY + 494 - t, (c * 64) + c);
        }
        t += 3;
        if (t > 499) t -= 500;
      }
      if ((elapsedSaver + 15000) < millis()) {
        elapsedSaver = millis();
        tft.fillScreen(TFT_BLACK);
        if (screenV) {
          saverX = random(40) + 10;
          saverY = random(270) + 5;
        } else {
          saverX = random(120) + 10;
          saverY = random(190) + 5;
        }
        FreqDraw(freq, 0);
        if (batShow) {
          float vsupply = 3.324 * analogRead(BAT_INFO) / 2047;
          int bat = map(int(vsupply * 100), 270, 405, 0, 100);
          if (bat < 0) bat = 0;
          if (bat > 100) bat = 100;
          int colorBatt = TFT_DARKCYAN;
          if (bat < 15) colorBatt = TFT_ORANGE;
          if (bat < 5) colorBatt = 64528;
          tft.drawRect(saverX + 145, saverY, 38, 18, colorBatt);
          tft.drawRect(saverX + 184, saverY + 4, 2, 10, colorBatt);
          tftRusSetFont(T1012_T);
          tftRusSetSize(1);
          tftRusSetColor(TFT_CYAN, TFT_TRANS);
          tftRusSetDatum(BC_T);
          tftRusSetStyle(NRG_T);
          tftRusPrint(String(bat) + "%", saverX + 164, saverY + 15);
        }
      }
    }
    if (SCANbut and !SCANpause) DisplaySCAN();

    // Yield to the ESP32 WiFi/TCPIP tasks between saver animation frames.
    delay(1);
  }

  Saver = false;
  remoteInSaver = false;
  // Preserve the wake request so loop() can process the deferred command next pass.
  if (!remoteHasPending) remoteWake = false;
  pressed = false;
  encoderCount = 0;
  encoderButton = 0;
  if (displayOff) {
    if (displayPower) digitalWrite(DISPLAY_LED, 0); else ledcWrite(LedChannelforTFT, currentBrightness);
  }
  returnLayer();
  elapsedSaver = millis();
}

// Redraws the screen that was active before a pop-up list, keypad or menu was opened.
void returnLayer() {

  if (wifiScreen) { wifiDrawScreen(); return; }
  if (FirstLayer) DrawFila();
  else if (ThirdLayer) DrawThla();
  else if (ForthLayer) DrawForth();
  if (HamBand) drawList(L_HAM, "HAM RADIO BAND");
  if (FREQbut) {
    drawList(L_FREQ, "FREQUENCY");
    tft.fillRect(0, 80, 240, 40, TFT_NAVY);
    Freqcalq(0);
  }
  if (Modebut) drawList(L_MODE, "MODULATION");
  if (BandWidth) {
    if (currentMode == AM) drawList(L_BANDW_AM, "AM Filter in KHz");
    else if (currentMode == FM) drawList(L_BANDW_FM, "FM Filter in KHz");
    else drawList(L_BANDW_SSB, "SSB Filter in KHz");
  }
  if (STEPbut) {
    if (currentMode == AM) drawList(L_STEP_AM, "STEP TUNE AM"); else drawList(L_STEP_FM, "STEP TUNE FM");
  }
  if (BroadBand) drawList(L_BAND, "BAND");
  if (cityRETRObut) drawRetroCity();
  if (bandRETRObut) drawRetroBand();
  if (RETRObut) {
    drawRETRO();
    drawRETROscale();
  }
  if (MEMObut) {
    drawList(L_MEMO, "MEMORY BANK");
    if (MEMOadd) {
      drawButton(L_MEMO, 0, B_NORMAL, "OK");
      drawButton(L_MEMO, 1, B_SELECT);
      drawButton(L_MEMO, 3, B_NORMAL, "X");
    }
    if (MEMOdel) {
      drawButton(L_MEMO, 0, B_NORMAL, "OK");
      drawButton(L_MEMO, 1, B_BLOCK);
      drawButton(L_MEMO, 2, B_SELECT);
      drawButton(L_MEMO, 3, B_NORMAL, "X");
    }
    displMEMO();
  }
  if (SETUPbut) {
    drawList(L_SETUP,"SETUP");
    if (!pageSetup) drawButton(L_SETUP, 0, B_BLOCK);
    if (pageSetup == maxPageSetup) drawButton(L_SETUP, 1, B_BLOCK);
    displSETUP();
  }
  if (SCANbut and STEPbut == false) {
    drawSCAN();
    if (SCANpause) drawButton(L_SCAN, 1, B_JAM);
    drawSCANgraf(false);
    DrawSCANtxt(true);
  }
  if (PRESbut) {
    tft.fillRect(XFreqDispl, YFreqDispl + 20 , 239, 65, TFT_DARKCYAN);
    drawButton(L_THIRD, B_FM, B_SELECT);
    tft.setTextSize(1);
    tft.setTextDatum(BL_DATUM);
    tft.setTextColor(TFT_WHITE, TFT_DARKCYAN );
    tft.drawString(String(preset[currentPRES].presetIdx, 2) + " MHz ", 5, 83);
    if (!directScroll) {
      tftRusSetFont(T1516_T);
      tftRusSetSize(1);
      tftRusSetColor(TFT_WHITE, TFT_TRANS);
      tftRusSetDatum(BC_T);
      tftRusSetStyle(NBL_T);
      tftRusSetCut(0, 18);
      tftRusPrint(String(preset[currentPRES].PresetName), 120, 50);
      tftRusSetCut(0, 0);
    }
  }
  if (FirstLayer or ThirdLayer or ForthLayer) VolumeIndicator(si4735.getVolume());
}

// Main loop. First the periodic work (squelch, touch read, battery, RDS, scan, retro dial, presets), then the touch press
// is dispatched to the active screen: page 1 / page 2 / page 3 of the main menu or one of the pop-up layers.
void loop() {

  // Serial remote control (PC web page): commands, decoder state and periodic status.
  remoteLoopTick();

  // Keep the volume bar refreshed on all three main pages, including DECODERS.
  if (((FirstLayer == true) or (ThirdLayer == true) or (ForthLayer == true)) and (bright == false)) VolumeIndicator(si4735.getVolume());
  if ((ThirdLayer == true) and (bright)) brightnessIndicator(currentBrightness);

   if (!Mutestat) {
    si4735.getCurrentReceivedSignalQuality();
    if (SquelchUsesRSSI){
      SignalQuality = si4735.getCurrentRSSI();
    } else {
      SignalQuality = si4735.getCurrentSNR();
    }
    if (SignalQuality >= currentSquelch){
      if (SCANpause == true) {
        si4735.setAudioMute(audioMuteOff);
        squelchDecay = millis();
      }
    } else {
      if (millis() > (squelchDecay + squelchDecayTime)) {
        si4735.setAudioMute(audioMuteOn);
     }
    }
   }

  while ((((pressed == false) and (encoderCount == 0) and (encoderButton == 0) and (analogRead(ENCODER_SWITCH) > 500)) and !remoteWake) or (writingEeprom)) {
    remotePoll();
    remoteStatusTick();
    pressed = tft.getTouch(&x, &y);

    // WiFi owns the display while its screen is open. Keep its asynchronous
    // scan/connection state machine running and skip the radio UI/screen saver,
    // which would otherwise overwrite the WiFi screen with a black display.
    if (wifiScreen) {
      wifiTick();
      delay(1);
      continue;
    }

    if ((elapsedSaver + (saverTime * 60000)) < millis() and (saverOn or displayOff)) saver();

    if (MuestraRSSI) { showtimeRSSI(); }

    if (!wifiScreen && batShow) Battery();
    if (!wifiScreen && (PRESbut or RDSalways)) DisplayRDS();
    if (PREtap and (elapsedPRE + 500) < millis()) {
      PREtap = false;
      FreqDispl();
    }
    if (SCANbut) {
      if (SCANpause) DisplaySCANsignal(); else DisplaySCAN();
    }
    if (RETRObut) {
      if (tftRusLength(String(presetNameLoad())) > (10 + (screenV * 8)) and (elapsedScroll + 200) < millis()) {
        textScroll++;
        if (textScroll == tftRusLength(String(presetNameLoad())) + 5) textScroll = 0;
        tftRusSetFont(T1516_T);
        tftRusSetSize(1);
        tftRusSetColor(TFT_OLIVE, TFT_BLACK);
        tftRusSetDatum(BL_T);
        tftRusSetStyle(NCB_T);
        tftRusSetCut(textScroll, 10 + (screenV * 8));
        tftRusPrint(String(presetNameLoad() + " "), 0, 18);
        tftRusSetCut(0, 0);
        if (textScroll) elapsedScroll = millis(); else elapsedScroll = millis() + 3000;
      }
    }
    if (scrollRetro) {
      int i = 0;
      while (i <= lastPreset and scrollRetro) {
        float freq = preset[i].presetIdx;
        if (RETROband < 2) freq = int(freq * 100);
        if ((scrollRetro == 1 and freq > currentRetroFreq and freq <= (currentRetroFreq + band[bandIdx].currentStep)) or
            (scrollRetro == -1 and freq < currentRetroFreq and freq >= (currentRetroFreq - band[bandIdx].currentStep))) {
          si4735.setFrequency(freq);
          scrollRetro = false;
        } else i++;
      }
      if (scrollRetro) {
        float tmpmax = bandRetro[RETROband].maximumFreq;
        float tmpmin = bandRetro[RETROband].minimumFreq;
        if (bandIdx == 0) {
          tmpmax *= 100;
          tmpmin *= 100;
        }
        if ((scrollRetro == 1 and (currentRetroFreq + band[bandIdx].currentStep) <= tmpmax) or (scrollRetro != 1 and (currentRetroFreq - band[bandIdx].currentStep) >= tmpmin)) {
          if (scrollRetro == 1) si4735.frequencyUp(); else si4735.frequencyDown();
        } else scrollRetro = false;
      }
      currentRetroFreq = si4735.getFrequency();
      if (RETROband < 2) bandRetro[RETROband].currentFreq = currentRetroFreq / 100; else bandRetro[RETROband].currentFreq = currentRetroFreq;
      drawRETROscale();
    }
    if (PRESbut) {
      if (directScroll and (elapsedScroll + 200) < millis()) {
        textScroll += directScroll;
        tftRusSetFont(T1516_T);
        tftRusSetSize(1);
        tftRusSetColor(TFT_WHITE, TFT_DARKCYAN);
        tftRusSetDatum(BC_T);
        tftRusSetStyle(NBL_T);
        tftRusSetCut(textScroll, 18);
        tftRusPrint(String(preset[currentPRES].PresetName), 120, 50);
        tftRusSetCut(0, 0);
        if (textScroll == (tftRusLength(String(preset[currentPRES].PresetName)) - 18)) {
          elapsedScroll = millis() + 3000;
          directScroll = -1;
        } else
        if (!textScroll) {
          elapsedScroll = millis() + 3000;
          directScroll = 1;
        } else elapsedScroll = millis();
      }
    }
    if (MEMOadd) {
      if (posMemoName == 20) {
        MEMOadd = false;
        MemoBank[currentMemo].freq = addMemoFreq;
        MemoBank[currentMemo].band = addMemoBand;
        for (int i = 0; i < 21; i++) MemoBank[currentMemo].Name[i] = addMemoName[i];
        drawButtons(L_MEMO);
        displMEMO();
      } else {
        int d = !screenV * 40;
        tftRusSetDatum(BL_T);
        tftRusSetFont(T1516_T);
        tftRusSetColor(TFT_WHITE, TFT_DARKCYAN);
        tftRusSetStyle(NBL_T);
        tftRusWidth = 12;
        if (!charMemoName) charMemoName = 32;
        tftRusPrint(String(char(charMemoName)),(posMemoName * 12) + d, 157);
        if ((elapsedCursor + 200) > millis()) {
          tft.fillRect((posMemoName * 12) + d, 154, 10, 3, TFT_WHITE);
        } else {
          if ((elapsedCursor + 400) < millis()) elapsedCursor = millis();
        }
        if (posMemoName) tftRusPrint(String(addMemoName[posMemoName - 1]),(posMemoName * 12) - 12 + d, 157);
        if (posMemoName < 19) tftRusPrint(String(addMemoName[posMemoName + 1]),(posMemoName * 12) + 12 + d, 157);
        addMemoName[posMemoName] = char(charMemoName);
      }
    }
    MuteAud();

#if LOOP_IDLE_DELAY_MS
    if (!SCANbut && !scrollRetro) delay(LOOP_IDLE_DELAY_MS);
#endif

  }
  elapsedSaver = millis();

  if (wifiScreen) {
    // Handle the WiFi touch here and return before any radio-menu code can run.
    if (pressed) {
      const uint16_t wx = x, wy = y;
      pressed = false;
      wifiHandleTouch(wx, wy);
      x = y = 0;
    }
    return;
  }

  showtimeRSSI();
  encoderCheck();
  encoderButtonCheck();

  boolean PRESoff = false;
  if (pressed) {
    pressed = false;

    if (scrollRetro) {
      scrollRetro = 0;
      x = y = 0;
    }

    // ---- Page 1 (TUNE): "<" goes to page 3, ">" goes to page 2 ----
    if (FirstLayer) {

      if ((currentMode == LSB || currentMode == USB || currentMode == CW) and ( x > 139) and (x < 219) and (y > 25) and (y < 60)) {
        for (int n = 0 ; n <= lastdignum ; n++) {
          if ((x > (dn[n].Xdignumos) + (dn[n].Xdignumnr)) and (x < ((dn[n].Xdignumos) + (dn[n].Xdignumsr) + (dn[n].Xdignumnr))) and (y > (dn[n].Ydignumos) and (y < ((dn[n].Ydignumos) + (dn[n].Ydignumsr) )))) {
            Beep(1, 0);
            uiPause(200);
            if (bfoOn == false) {
              freqstepnr = n;
              if (freqstepnr == 0)  freqstep = 1000;
              if (freqstepnr == 1)  freqstep = 100;
              if (freqstepnr == 2)  freqstep = 10;
              FreqDispl();
            } else {
              if (n == 1) stepsizesynth = 10;
              if (n == 2) stepsizesynth = 1;
              FreqDispl();
            }
          }
        }
        x = y = 0;
      }

      if (( x > XVolInd + 161) and (x < XVolInd + 237) and (y > YVolInd - 1) and (y < YVolInd + 26)) {
        Beep(1, 0);
        uiPause(200);
        batVolt = !batVolt;
        elapsedBat = 0;
      }

      if (x < (150 + (bfoOn * 80)) and y > 25 and y < 60 and !VOLbut and !AGCgainbut and !SQUELCHbut) {
        Beep(1, 0);
        uiPause(200);
        if (PREtap) {
          Beep(1, 0);
          PREtap = false;
          uint16_t  tmpFreq = PREfreq;
          uint8_t   tmpBand = PREband;
          uint8_t   tmpMode = PREmode;
          int       tmpBfo  = PREbfo;
          uint8_t   tmpStep = PREstep;
          uint8_t   tmpBw   = PREbw;

          PREfreq = si4735.getFrequency();
          PREband = bandIdx;
          PREmode = currentMode;
          if (currentMode == LSB or currentMode == USB or currentMode == CW) PREbfo  = currentBFOmanu; else PREbfo  = 0;
          PREstep = band[bandIdx].currentStep;
          if (currentMode == AM) PREbw = bwIdxAM; else if (currentMode == FM) PREbw = bwIdxFM; else PREbw = bwIdxSSB;

          if (PRE) {
            bandIdx = tmpBand;
            si4735.setFrequency(tmpFreq);
            band[bandIdx].currentFreq = tmpFreq;
            currentMode = tmpMode;
            currentBFOmanu = tmpBfo;
            band[bandIdx].currentStep = tmpStep;
            si4735.setFrequencyStep(tmpStep);
            if (((band[bandIdx].bandType == MW_BAND_TYPE) or (band[bandIdx].bandType == LW_BAND_TYPE)) and ( currentMode == AM)) ssIdxMW = tmpStep;
            if ((band[bandIdx].bandType == SW_BAND_TYPE) and ( currentMode == AM)) ssIdxAM = tmpStep;
            if (currentMode == FM) ssIdxFM = tmpStep;
            if (currentMode == AM) bwIdxAM = tmpBw; else if (currentMode == FM) bwIdxFM = tmpBw; else bwIdxSSB = tmpBw;
            BandSet();
          } else PRE = true;
          DrawDispl();
          uiPause(200);
        } else {
          PREtap = true;
          elapsedPRE = millis();
          FreqDispl();
        }
      }

        int n = jamButton(L_FIRST);
        if (n >= 0) {
          if ((VOLbut) and (n != B_VOL)) {
            VOLbut = false;
            drawButton(L_FIRST, B_VOL, B_NORMAL);
            DrawDispl ();
          }

          if (AGCgainbut and (n != B_ATT)) {
            AGCgainbut = false;
            drawButton(L_FIRST, B_ATT, B_NORMAL);
            FreqDispl();
          }

          if (n == B_ATT) {
            if (AGCgainbut) AGCgainbut = false;
            else {
              AGCgainbut = true;
              si4735.getAutomaticGainControl();
              previousAGCgain = 38;
            }
            FreqDispl();
            if (AGCgainbut) drawButton(L_FIRST, B_ATT, B_SELECT); else drawButton(L_FIRST, B_ATT, B_NORMAL);
            drawButton(L_FIRST, B_AGC, B_NORMAL);
          }

          if (n == B_AGC) {
            if  (AGCgain == 1) {
              AGCgain = 0;
              drawButton(L_FIRST, B_AGC, B_NORMAL);
            } else AGCgain = 1;
            checkAGC();
            AGCfreqdisp();
          }

          if (n == B_HAM) {
            HamBand = true;
            drawList(L_HAM, "HAM RADIO BAND");
            FirstLayer = false;
            SecondLayer = true;
          }

          if (n == B_BFO) {
            if (currentMode == LSB || currentMode == USB || currentMode == CW)  {
              if (bfoOn) bfoOn = false; else bfoOn = true;
              if (bfoOn) {
                drawButton(L_FIRST, B_BFO, B_SELECT);
                drawButton(L_FIRST, B_STEP, B_NORMAL);
             } else {
                drawButton(L_FIRST, B_BFO, B_NORMAL);
                drawButton(L_FIRST, B_STEP, B_BLOCK);
              }
              bfoTr = true;
              DrawDispl ();
            } else ErrorBeep();
          }

          if (n == B_FREQ) {
            FREQbut = true;
            drawList(L_FREQ, "FREQUENCY");
            tft.fillRect(0, 80, 240, 40, TFT_NAVY);
            Decipoint = false;
            DisplayfreqNew = 0;
            dpfrq = 0;
            Freqcalq(0);
            FirstLayer = false;
            SecondLayer = true;
          }

          if (n == B_MODE) {
            if (currentMode != FM)  {
              Modebut = true;
              drawList(L_MODE, "MODULATION");
              FirstLayer = false;
              SecondLayer = true;
            } else ErrorBeep();
          }

          if (n == B_BANDW) {
            BandWidth = true;
            if (currentMode == AM) drawList(L_BANDW_AM, "AM Filter in KHz");
            else if (currentMode == FM) drawList(L_BANDW_FM, "FM Filter in KHz");
            else drawList(L_BANDW_SSB, "SSB Filter in KHz");
            FirstLayer = false;
            SecondLayer = true;
          }

          if (n == B_STEP) {
            if (bfoOn) {
              drawButton(L_FIRST, B_STEP, B_NORMAL);
              setStep();
            } else if (currentMode == LSB || currentMode == USB || currentMode == CW) {
              ErrorBeep();
            } else {
              STEPbut = true;
              FirstLayer = false;
              SecondLayer = true;
              if (currentMode == AM) drawList(L_STEP_AM, "STEP TUNE AM"); else drawList(L_STEP_FM, "STEP TUNE FM");
            }
          }

          if (n == B_BAND)  {
            BroadBand = true;
            drawList(L_BAND, "BAND");
            FirstLayer = false;
            SecondLayer = true;
          }

          if (n == B_VOL) {
            if (bfoOn) {
              bfoOn = false;
              drawButton(L_FIRST, B_BFO, B_NORMAL);
            }
            if (VOLbut == false) {
              VOLbut = true;
              currentVOL = si4735.getVolume();
              previousVOL = currentVOL;
            } else {
              VOLbut = false;
            }
            FreqDispl();
            if (VOLbut) drawButton(L_FIRST, B_VOL, B_SELECT); else drawButton(L_FIRST, B_VOL, B_NORMAL);
          }

          if (n == B_MUTE) {
            if (Mutestat) Mutestat = false; else Mutestat = true;
            if (!Mutestat) drawButton(L_FIRST, B_MUTE, B_NORMAL);
            if (Mutestat) si4735.setAudioMute(audioMuteOn); else si4735.setAudioMute(audioMuteOff);
          }

          if (n == B_NEXT) {
            DrawMenuPage(L_THIRD);
          }

          if (n == B_PREV) {
            DrawMenuPage(L_FORTH);
          }
        }
    }

    // ---- Pop-up layers (band, mode, step, bandwidth, keypad, scan, retro, memory, setup) ----
    if (SecondLayer) {
      if (Modebut) {
        if (x > 20 and x < 220 and y > 20 and y < 60 and !VOLbut) {
          Modebut = false;
          DrawFila();
          uiPause(400);
        } else {
          int n = jamButton(L_MODE);
          if (n >= 0) {
            currentMode = n;
            drawListBut(L_MODE);
            uiPause(400);
            if ((CWShift == true) and (previousMode == USB)  ) {
              currentBFO = currentBFO - 700;
              band[bandIdx].lastBFO = currentBFO;
              freqDec = currentBFO;
              CWShift = false;
            }
            if ((currentMode !=  previousMode) and (currentMode == CW) and (CWShift == false)) {
              currentMode = USB;
              CWShift = true;
              currentBFO = currentBFO + 700;
              band[bandIdx].lastBFO = currentBFO;
              freqDec = currentBFO;
            }
            Modebut = false;
            previousMode = currentMode;
            band[bandIdx].prefmod = currentMode;
            BandSet();
            DrawFila();
          }
        }
      }

      if (BandWidth) {
        if (x > 20 and x < 220 and y > 20 and y < 60 and !VOLbut) {
          BandWidth = false;
          DrawFila();
          uiPause(200);
        } else {
          int b = L_BANDW_SSB;
          if (currentMode == AM) b = L_BANDW_AM;
          else if (currentMode == FM) b = L_BANDW_FM;
          int n = jamButton(b);
          if (n >= 0) {
            if (b == L_BANDW_AM) bwIdxAM = n;
            else if (b == L_BANDW_FM) bwIdxFM = n;
            else bwIdxSSB = n;
            drawListBut(b);
            uiPause(400);
            BandWidth = false;
            BandSet();
            DrawFila();
          }
        }
      }

      if (cityRETRObut) {
        Beep(1, 0);
        x = 0;
        y = 0;

        cityRETRObut = false;
        RETRObut = true;
        if (prevPresetId != PresetId) {
          prevPresetId = PresetId;
          currentPRES = 0;
          presetLoad();
          presetSort();
          presetSetPos();
        }
        drawRETRO();
        currentRetroFreq = 0;
      }

      if (bandRETRObut) {

        for (int n = 0 ; n <= lastBandRetro; n++) {
          if ((screenV and x > bandRetro[n].xPosV and x < (bandRetro[n].xPosV + But_Width) and y > bandRetro[n].yPosV and y < (bandRetro[n].yPosV + But_Height)) or
              (!screenV and x > bandRetro[n].xPosH and x < (bandRetro[n].xPosH + But_Width) and y > bandRetro[n].yPosH and y < (bandRetro[n].yPosH + But_Height))) {
            Beep(1, 0);
            x = 0;
            y = 0;

            if (VHFon or n != 1) {
              if (n != RETROband) {
                RETROband = n;
                drawRetroBandBut();
                uiPause(200);
                presetSetPos();
                initRetro();
              } else drawRETRO();
              bandRETRObut = false;
              RETRObut = true;
              currentRetroFreq = 0;
            } else ErrorBeep();
          }
        }
      }

      if (RETRObut) {
        if (y > 40 and y < 200) {
          Beep(1, 0);
          x = 0;
          y = 0;

          if (bandRetro[RETROband].hardStep != bandRetro[RETROband].softStep or RETROband > 3) {
            if (bandHamRetro) {
              if (bfoOn) bfoOn = false; else bfoOn = true;
              if (VOLbut) {
                VOLbut = false;
                drawButton(L_RETRO, 2, B_NORMAL);
              }
            } else {
              if (band[bandIdx].currentStep == bandRetro[RETROband].hardStep) {
                si4735.setFrequencyStep(bandRetro[RETROband].softStep);
                band[bandIdx].currentStep = bandRetro[RETROband].softStep;
              } else {
                if (RETROband > 3 and band[bandIdx].currentStep == bandRetro[RETROband].softStep) {
                  si4735.setFrequencyStep(10);
                  band[bandIdx].currentStep = 10;
                } else {
                  si4735.setFrequencyStep(bandRetro[RETROband].hardStep);
                  band[bandIdx].currentStep = bandRetro[RETROband].hardStep;
                }
              }
            }
            drawRETROscale();
          } else ErrorBeep();
        }

          int n = jamButton(L_RETRO);
          if (n >= 0) {
            if (n == 0) {
              cityRETRObut = true;
              RETRObut = false;
              VOLbut = false;
              prevPresetId = PresetId;
              drawRetroCity();
            }

            if (n == 1) {
              bandRETRObut = true;
              RETRObut = false;
              VOLbut = false;
              drawRetroBand();
            }

            if (n == 2) {
              if (bfoOn) {
                bfoOn = false;
                drawRETROscale();
              }
              if (VOLbut) VOLbut = false; else VOLbut = true;
              if (VOLbut) drawButton(L_RETRO, 2, B_SELECT); else drawButton(L_RETRO, 2, B_NORMAL);
              delay(100);
            }

            if (n == 3) {
              band[bandIdx].currentFreq = si4735.getFrequency();
              RETRObut = false;
              Beep(1, 0);
              DrawThla();
            }
          }
      }

      if (MEMObut) {
       if (x > 20 and x < 220 and y > 20 and y < 60) {
          MEMObut = false;
          DrawThla();
          uiPause(200);
       } else {
        int d = !screenV * 40;
        if (x > d and x < (240 + d) and y > 80 and y < (240 - d)) {
          if ((int(y / 40) - 3 + currentMemo) >= 0 and (int(y / 40) - 3 + currentMemo) <= lastMemoBank) {
            tftTransRect(d, int(y / 40) * 40, 240, 40, TFT_OLIVE);
            if (presetBank) {
              int tmpBand = bandFreq(preset[int(y / 40) - 3 + currentMemo].presetIdx);
              if (tmpBand == 29 and (preset[int(y / 40) - 3 + currentMemo].presetIdx < 153 or preset[int(y / 40) - 3 + currentMemo].presetIdx > 30000)) {
                ErrorBeep();
              } else {
                Beep(1, 0);
                if (bandIdx != tmpBand or currentMode != bandMode[tmpBand]) {
                  bandIdx = tmpBand;
                  currentMode = bandMode[tmpBand];
                  BandSet();
                }
                if (tmpBand) si4735.setFrequency(preset[int(y / 40) - 3 + currentMemo].presetIdx); else si4735.setFrequency(preset[int(y / 40) - 3 + currentMemo].presetIdx * 100);
                band[bandIdx].currentFreq = si4735.getFrequency();
                FreqDispl();
              }
            } else {
              if (MemoBank[int(y / 40) - 3 + currentMemo].freq < 153 or MemoBank[int(y / 40) - 3 + currentMemo].freq > 30000) {
                ErrorBeep();
              } else {
                Beep(1, 0);
                if (bandIdx != (MemoBank[int(y / 40) - 3 + currentMemo].band & 0x1F) or currentMode != trunc(MemoBank[int(y / 40) - 3 + currentMemo].band / 32)) {
                  bandIdx = MemoBank[int(y / 40) - 3 + currentMemo].band & 0x1F;
                  currentMode = trunc(MemoBank[int(y / 40) - 3 + currentMemo].band / 32);
                  BandSet();
                }
                si4735.setFrequency(MemoBank[int(y / 40) - 3 + currentMemo].freq);
                band[bandIdx].currentFreq = MemoBank[int(y / 40) - 3 + currentMemo].freq;
                FreqDispl();
              }
            }
            displMEMO();
          }
        }

          int n = jamButton(L_MEMO);
          if (n >= 0) {
            if (n == 0 and !presetBank) {
              if (MEMOadd or MEMOdel) {
                drawButton(L_MEMO, 0, B_NORMAL);
                drawButton(L_MEMO, 3, B_NORMAL);
                if (MEMOadd) {
                  MEMOadd = false;
                  drawButton(L_MEMO, 1, B_NORMAL);
                  MemoBank[currentMemo].freq = addMemoFreq;
                  MemoBank[currentMemo].band = addMemoBand + (addMemoMode * 32);
                  for (int i = 0; i < 21; i++) MemoBank[currentMemo].Name[i] = addMemoName[i];
                } else {
                  MEMOdel = false;
                  drawButton(L_MEMO, 2, B_NORMAL);
                  drawButton(L_MEMO, 1, B_NORMAL);
                  MemoBank[currentMemo].freq = 0;
                }
                displMEMO();
              } else {
                if (MemoBank[currentMemo].freq < 153 or MemoBank[currentMemo].freq > 30000) {
                  drawButton(L_MEMO, 0, B_NORMAL);
                  ErrorBeep();
                } else {
                  MEMOadd = true;
                  drawButton(L_MEMO, 0, B_NORMAL, "OK");
                  drawButton(L_MEMO, 3, B_NORMAL, "X");
                  drawButton(L_MEMO, 1, B_SELECT);
                  addMemoFreq = MemoBank[currentMemo].freq;
                  addMemoBand = MemoBank[currentMemo].band & 0x1F;
                  addMemoMode = trunc(MemoBank[currentMemo].band / 32);
                  for (int i = 0; i < 21; i++) addMemoName[i] = MemoBank[currentMemo].Name[i];
                  posMemoName = 0;
                  charMemoName = addMemoName[0];
                  displMEMO();
                }
              }
            }

            if (n == 1 and !presetBank) {
              if (!MEMOadd and !MEMOdel) {
                MEMOadd = true;
                drawButton(L_MEMO, 0, B_NORMAL, "OK");
                drawButton(L_MEMO, 3, B_NORMAL, "X");
                drawButton(L_MEMO, 1, B_SELECT);
                for (int i = 0; i < 21; i++) addMemoName[i] = char(32);
                addMemoFreq = uint16_t(si4735.getFrequency());
                addMemoBand = bandIdx;
                addMemoMode = currentMode;
                posMemoName = 0;
                charMemoName = 32;
                displMEMO();
              } else {
                ErrorBeep();
                if (MEMOadd) drawButton(L_MEMO, 1, B_SELECT);
              }
            }

            if (n == 2 and !presetBank) {
              if (!MEMOadd and !MEMOdel) {
                MEMOdel = true;
                drawButton(L_MEMO, 0, B_NORMAL, "OK");
                drawButton(L_MEMO, 3, B_NORMAL, "X");
                drawButton(L_MEMO, 1, B_BLOCK);
                drawButton(L_MEMO, 2, B_SELECT);
                displMEMO();
                if (!MEMOdel) {
                  displMEMO();
                  drawButtons(L_MEMO);
                }
              } else if (MEMOadd) {
                if (charMemoName == 32 and posMemoName) {
                  posMemoName--;
                } else {
                  charMemoName = 32;
                }
                drawButton(L_MEMO, 2, B_NORMAL);
              } else {
                ErrorBeep();
                drawButton(L_MEMO, 2, B_SELECT);
              }
            }

            if (n == 3) {
              if (MEMOadd or MEMOdel) {
                drawButtons(L_MEMO);
                MEMOadd = false;
                MEMOdel = false;
                displMEMO();
              } else {
                MEMObut = false;
                Beep(1, 0);
                DrawThla();
              }
            }
          }
        }
      }

      if (SETUPbut) {
        if (x > (!screenV * 40) and x < (240 + (!screenV * 40)) and y > 40 and y < 200) {
          Beep(1, 0);
          changeSETUP(int(y / 40) - 1);
          displSETUP();
        }

          int n = jamButton(L_SETUP);
          if (n >= 0) {
            if (n == 0) {
              if (!pageSetup) {
                ErrorBeep();
                drawButton(L_SETUP, 0, B_BLOCK);
              } else {
                pageSetup--;
                displSETUP();
                if (pageSetup) drawButton(L_SETUP, 0, B_NORMAL); else drawButton(L_SETUP, 0, B_BLOCK);
                drawButton(L_SETUP, 1, B_NORMAL);
              }
            }

            if (n == 1) {
              if (pageSetup == maxPageSetup) {
                ErrorBeep();
                drawButton(L_SETUP, 1, B_BLOCK);
              } else {
                pageSetup++;
                displSETUP();
                if (pageSetup < maxPageSetup) drawButton(L_SETUP, 1, B_NORMAL); else drawButton(L_SETUP, 1, B_BLOCK);
                drawButton(L_SETUP, 0, B_NORMAL);
              }
            }

            if (n == 2) {
              defaultSETUP();
              displSETUP();
              drawButton(L_SETUP, 2, B_NORMAL);
            }

            if (n == 3) {
              SETUPbut = false;
              saveSETUP();
              if (!SETUPbut) {
                DrawThla();
                Beep(1, 0);
              }
            }
          }
      }

      if (SCANbut and STEPbut == false) {
        int d = screenV * 40;
        if (x > 20 and x < 220 and y > 20 and y < 60 and !VOLbut) {
          SCANstep = 0;
          SCANpause = true;
          pauseSCAN();
          if (currentMode == LSB or currentMode == USB or currentMode == CW) band[bandIdx].lastBFO = currentBFO = 0;
          if (Mutestat) si4735.setAudioMute(audioMuteOn);
          SCANbut = false;
          Beep(1, 0);
          DrawThla();
          x = y = 0;
          uiPause(200);
        }
        if (y > 80 and y < 200) {
          Beep(1, 0);
          if (SCANpause) {

            float tmpdelta = deltaScanLine;
            if (x < 40 and (currentScanFreq + int((deltaScanLine - 159 + d) * SCANstep)) > band[bandIdx].minimumFreq) deltaScanLine -= (40 - x);
            if (x > (280 - (d * 2)) and (currentScanFreq + int((deltaScanLine + 160 - d) * SCANstep)) < band[bandIdx].maximumFreq) deltaScanLine += (x - 280 + (d * 2));
            float tmpfreq = currentScanFreq + int((x - 159 + d + deltaScanLine) * SCANstep);
            int tmpline = currentScanLine;
            if (tmpfreq <= band[bandIdx].maximumFreq and tmpfreq >= band[bandIdx].minimumFreq) {
              currentScanLine = x;
            } else {
              if (tmpdelta != deltaScanLine) {
                if (tmpfreq > band[bandIdx].maximumFreq) {
                  deltaScanLine -= ((tmpfreq - band[bandIdx].maximumFreq) / SCANstep);
                } else {
                  deltaScanLine += ((band[bandIdx].minimumFreq - tmpfreq) / SCANstep);
                }
                tmpfreq = currentScanFreq + int((x - 159 + d + deltaScanLine) * SCANstep);
                currentScanLine = x;
              }
            }
            if (tmpline != currentScanLine or tmpdelta != deltaScanLine) {
              setFreq(tmpfreq);
              if (currentMode == LSB or currentMode == USB or currentMode == CW) band[bandIdx].lastBFO = currentBFO = 0;
              if (tmpdelta == deltaScanLine) {
                if (currentScanLine < tmpline) currentScanLine -= 10;
                drawSCANline(tmpline);
                if (currentScanLine < tmpline) currentScanLine += 10;
                drawSCANline(currentScanLine);
              } else {
                tmpdelta = abs(tmpdelta - deltaScanLine);
                if (x < 40) {
                  for (int i = 319 - (d * 2); i > tmpdelta - 1; i--) {
                    ScanValueRSSI[i] = ScanValueRSSI[i - int(tmpdelta)];
                    ScanValueSNR[i] = ScanValueSNR[i - int(tmpdelta)];
                  }
                  for (int i = 0; i < tmpdelta; i++) {
                    ScanValueRSSI[i] = 198 + d;
                    ScanValueSNR[i] = 0;
                  }
                } else {
                  for (int i = tmpdelta; i < (320 - (d * 2)); i++) {
                    ScanValueRSSI[i - int(tmpdelta)] = ScanValueRSSI[i];
                    ScanValueSNR[i - int(tmpdelta)] = ScanValueSNR[i];
                  }
                  for (int i = 320 - (d * 2) - tmpdelta; i < (320 - (d * 2)); i++) {
                    ScanValueRSSI[i] = 198 + d;
                    ScanValueSNR[i] = 0;
                  }
                }
                ScanEmpty = true;
                for (int i = 0; i < 320; i++) ScanMark[i] = false;
                drawSCANgraf(false);
                posScanFreq = currentScanFreq + int((deltaScanLine - 159 + d) * SCANstep);
                posScan = 0;
              }
              FreqDispl();
              DrawSCANtxt(true);
              DisplaySCANsignal();
              DrawSCANind();
            }
          } else {

            if (ScanEmpty) {
              ErrorBeep();
            } else {
              Beep(1, 0);
              int tmpMax = 198 + d;
              float tmpMid = 0;
              for (int i = 0; i < (320 - (d * 2)); i++) {
                tmpMid += 198 + d - ScanValueRSSI[i];
                if (ScanValueRSSI[i] < tmpMax) tmpMax = ScanValueRSSI[i];
              }
              tmpMid = (140 + (d / 2)) / (float(tmpMid) / (320 - (d * 2)));
              if ((198 + d - ((198 + d - tmpMax) * tmpMid)) < (100 + (d / 2))) tmpMid = (98 + (d / 2)) / float(198 + d - tmpMax);
              if (tmpMid != 1 and tmpMid > 0) {
                if ((signalScale * tmpMid) > 10) tmpMid = 10 / signalScale;
                signalScale *= tmpMid;
                for (int i = 0; i < (320 - (d * 2)); i++) ScanValueRSSI[i] = 198 + d - ((198 + d - ScanValueRSSI[i]) * tmpMid);
                drawSCANgraf(false);
                DrawSCANtxt(true);
              }
            }
          }
        }

          int n = jamButton(L_SCAN);
          if (n >= 0) {
            if (n == 0) {
              drawButton(L_SCAN, 0, B_NORMAL);
              deltaScanLine += currentScanLine - 159 + d;
              currentScanLine = 159 - d;
              SCANstep *= 2;
              if (SCANstep > currentMaxScanStep) SCANstep = currentMinScanStep;
              if (SCANstep == currentMinScanStep) deltaScanLine *= (currentMaxScanStep / currentMinScanStep); else deltaScanLine /= 2;
              SCANpause = false;
              pauseSCAN();
              drawSCANgraf(true);
              DrawSCANtxt(true);
            }

            if (n == 1) {
              SCANpause = !SCANpause;
              pauseSCAN();
            }

            if (n == 2) {
              if (currentMode == LSB or currentMode == USB or currentMode == CW) {
                if (bfoOn) setStep(); else ErrorBeep();
                drawButton(L_SCAN, 2, B_NORMAL);
              } else {
                SCANpause = true;
                pauseSCAN();
                STEPbut = true;
                if (currentMode == AM) drawList(L_STEP_AM, "STEP TUNE AM"); else drawList(L_STEP_FM, "STEP TUNE FM");
              }
            }

            if (n == 3) {
              SCANpause = true;
              pauseSCAN();
              band[bandIdx].currentFreq = si4735.getFrequency();
              if (currentMode == LSB or currentMode == USB or currentMode == CW) band[bandIdx].lastBFO = currentBFO = 0;
              if (Mutestat) si4735.setAudioMute(audioMuteOn);
              SCANbut = false;
              Beep(1, 0);
              DrawThla();
            }
          }
      }

      if (STEPbut) {
        if (x > 20 and x < 220 and y > 20 and y < 60 and !VOLbut) {
          STEPbut = false;
          if (SCANbut) {
            SCANpause = false;
            pauseSCAN();
            drawSCAN();
            drawSCANgraf(false);
            DrawSCANtxt(true);
            x = y = 0;
          } else DrawFila();
          uiPause(200);
        } else {
          int b = L_STEP_AM;
          if (currentMode == FM) b = L_STEP_FM;
          int n = jamButton(b);
          if (n >= 0) {
            if (band[bandIdx].bandType == MW_BAND_TYPE or band[bandIdx].bandType == LW_BAND_TYPE) {
              ssIdxMW = n;
              si4735.setFrequencyStep(ssIdxMW);
              band[bandIdx].currentStep = ssIdxMW;
            } else if (currentMode == FM) {
              ssIdxFM = n;
              si4735.setFrequencyStep(ssIdxFM);
              band[bandIdx].currentStep = ssIdxFM;
            } else {
              ssIdxAM = n;
              si4735.setFrequencyStep(ssIdxAM);
              band[bandIdx].currentStep = ssIdxAM;
            }
            setStep();
            drawListBut(b);
            uiPause(400);
            STEPbut = false;
            if (SCANbut) {
              drawSCAN();
              SCANpause = false;
              pauseSCAN();
              drawSCANgraf(false);
              DrawSCANtxt(true);
            } else DrawFila();
          }
        }
      }

      if (BroadBand) {
        if (CWShift == true)  {
          currentBFO = currentBFO - 700;
          band[bandIdx].lastBFO = currentBFO;
          CWShift = false;
        }
#ifdef IhaveCrystal
        band[bandIdx].lastmanuBFO = currentBFOmanu;
#endif

        if (x > 20 and x < 220 and y > 20 and y < 60 and !VOLbut) {
          BroadBand = false;
          DrawFila();
          uiPause(200);
        } else {
          int n = jamButton(L_BAND);
          if (n >= 0) {
            bandIdx = n;
            drawListBut(L_BAND);
            uiPause(400);
            BroadBand = false;
            if (bandIdx == 0 and currentAGCgain > 26) currentAGCgain = previousAGCgain = 26;
            si4735.setAM();
            delay(50);
            currentBFO = band[bandIdx].lastBFO;
            freqDec = currentBFO;
            currentMode = band[bandIdx].prefmod;
#ifdef IhaveCrystal
            currentBFOmanu = band[bandIdx].lastmanuBFO;
#endif
            ssbLoaded = false;
            BandSet();
            DrawFila();
          }
        }
      }

      if (HamBand) {
        if (CWShift == true)  {
          currentBFO = currentBFO - 700;
          band[bandIdx].lastBFO = currentBFO;
          CWShift = false;
        }
#ifdef IhaveCrystal
        band[bandIdx].lastmanuBFO = currentBFOmanu;
#endif

        if (x > 20 and x < 220 and y > 20 and y < 60 and !VOLbut) {
          HamBand = false;
          DrawFila();
          uiPause(200);
        } else {
          int n = jamButton(L_HAM);
          if (n >= 0) {
            bandIdx = n;
            drawListBut(L_HAM);
            uiPause(400);
            HamBand = false;
            if (ssbLoaded == false) {
              si4735.setAM();
              delay(50);
            }
#ifdef IhaveCrystal
            currentBFOmanu = band[bandIdx].lastmanuBFO;
#endif
            currentBFO = band[bandIdx].lastBFO;
            freqDec = currentBFO;
            currentMode = band[bandIdx].prefmod;
            BandSet();
            DrawFila();
          }
        }
      }

      if (FREQbut) {
        if (CWShift == true)  {
          currentBFO = currentBFO - 700;
          band[bandIdx].lastBFO = currentBFO;
          CWShift = false;
        }
#ifdef IhaveCrystal
        band[bandIdx].lastmanuBFO = currentBFOmanu;
#endif

        if (x > 20 and x < 220 and y > 20 and y < 60 and !VOLbut) {
          FREQbut = false;
          DrawFila();
          uiPause(200);
        } else {
          int n = jamButton(L_FREQ);
          if (n >= 0) {
           if (n != 9 or (!Decipoint and DisplayfreqNew >= (band[0].minimumFreq / 10) and DisplayfreqNew <= (band[0].maximumFreq / 10))) {
            drawButton(L_FREQ, n, B_NORMAL);

            if ((n >= 0) and (n <= 8)) Freqcalq(n + 1);
            if (n == 10) Freqcalq(0);
            if (n == 9 and Decipoint == false and DisplayfreqNew >= (band[0].minimumFreq / 10) and DisplayfreqNew <= (band[0].maximumFreq / 10)) {
              Decipoint = true;
              fact = 10;
              Freqcalq(10);
            }
            if (n > 11 and n < 14) Freqcalq(n);
            if (n == 14) {
              FREQbut = false;
              DrawFila();
            }
            if (n == 11) {
                FREQbut = false;
                DisplayfreqNew = (DisplayfreqNew / 10) + dpfrq;
                if ((DisplayfreqNew > 30 and DisplayfreqNew < (band[0].minimumFreq / 100)) or (DisplayfreqNew > 108 and DisplayfreqNew < 153 ) or DisplayfreqNew == 0) {
                  tft.setTextSize(2);
                  tft.setTextColor(TFT_WHITE, TFT_RED);
                  tft.setCursor(0, 97);
                  tft.print("Freqency not support");
                  ErrorBeep();
                } else {
                    if ((DisplayfreqNew >= (band[0].minimumFreq / 100)) and (DisplayfreqNew <= (band[0].maximumFreq / 100))) {

                      currentFrequency = DisplayfreqNew * 100;
                      bandIdx = 0;
                      band[bandIdx].currentFreq = currentFrequency;
                    } else {

                      if (DisplayfreqNew < 153) currentFrequency = DisplayfreqNew * 1000; else currentFrequency = DisplayfreqNew;
                      for (int q = 1 ; q <= lastBand; q++) {
                        if (((currentFrequency) >= band[q].minimumFreq) and ((currentFrequency) <= band[q].maximumFreq)) {
                          bandIdx = q;
                          currentMode = band[q].prefmod;
                          if (((band[bandIdx].bandType == MW_BAND_TYPE) or (band[bandIdx].bandType == LW_BAND_TYPE)) and ( currentMode == AM)) {
                            ssIdxMW = band[bandIdx].currentStep;
                          }

                          if ((band[bandIdx].bandType == SW_BAND_TYPE) and ( currentMode == AM)) {
                            ssIdxAM = band[bandIdx].currentStep;
                          }

                          if (currentMode == FM) {
                            ssIdxFM = band[bandIdx].currentStep;
                          }
                          break;
                        }
                      }
                      delay(100);
                      band[bandIdx].currentFreq = currentFrequency;
                      freqDec = currentBFO = band[bandIdx].lastBFO = 0;
                    }
                }
#ifdef IhaveCrystal
              currentBFOmanu = band[bandIdx].lastmanuBFO;
#endif
              BandSet();
              DrawFila();
            }
           }
          }
        }
      }

      if (VOLbut and !RETRObut) {
        VOLbut = false;
        FreqDispl();
        if (SCANbut) {
          DrawSCANind();
          DisplaySCANsignal();
        }
      }

    }

    // ---- Page 2 (TOOLS): "<" goes to page 1, ">" goes to page 3 ----
    if (ThirdLayer) {
      if ((currentMode == LSB || currentMode == USB || currentMode == CW) and ( x > 139) and (x < 219) and (y > 25) and (y < 60)) {
        for (int n = 0 ; n <= lastdignum ; n++) {
          if ((x > (dn[n].Xdignumos) + (dn[n].Xdignumnr)) and (x < ((dn[n].Xdignumos) + (dn[n].Xdignumsr) + (dn[n].Xdignumnr))) and (y > (dn[n].Ydignumos) and (y < ((dn[n].Ydignumos) + (dn[n].Ydignumsr) )))) {
            Beep(1, 0);
            uiPause(200);
            if (bfoOn == false) {
              freqstepnr = n;
              if (freqstepnr == 0)  freqstep = 1000;
              if (freqstepnr == 1)  freqstep = 100;
              if (freqstepnr == 2)  freqstep = 10;
              FreqDispl();
            } else {
              if (n == 1) stepsizesynth = 10;
              if (n == 2) stepsizesynth = 1;
              FreqDispl();
            }
          }
        }
        x = y = 0;
      }
      if (( x > XVolInd + 161) and (x < XVolInd + 237) and (y > YVolInd - 1) and (y < YVolInd + 26)) {
        Beep(1, 0);
        uiPause(200);
        batVolt = !batVolt;
        elapsedBat = 0;
      }
      if (x < (150 + (bfoOn * 80)) and y > 25 and y < 60 and !VOLbut and !PRESbut) {
        Beep(1, 0);
        uiPause(200);
        if (PREtap) {
          Beep(1, 0);
          PREtap = false;
          uint16_t  tmpFreq = PREfreq;
          uint8_t   tmpBand = PREband;
          uint8_t   tmpMode = PREmode;
          int       tmpBfo  = PREbfo;
          uint8_t   tmpStep = PREstep;
          uint8_t   tmpBw   = PREbw;

          PREfreq = si4735.getFrequency();
          PREband = bandIdx;
          PREmode = currentMode;
          if (currentMode == LSB or currentMode == USB or currentMode == CW) PREbfo  = currentBFOmanu; else PREbfo  = 0;
          PREstep = band[bandIdx].currentStep;
          if (currentMode == AM) PREbw = bwIdxAM; else if (currentMode == FM) PREbw = bwIdxFM; else PREbw = bwIdxSSB;

          if (PRE) {
            bandIdx = tmpBand;
            si4735.setFrequency(tmpFreq);
            band[bandIdx].currentFreq = tmpFreq;
            currentMode = tmpMode;
            currentBFOmanu = tmpBfo;
            band[bandIdx].currentStep = tmpStep;
            si4735.setFrequencyStep(tmpStep);
            if (((band[bandIdx].bandType == MW_BAND_TYPE) or (band[bandIdx].bandType == LW_BAND_TYPE)) and ( currentMode == AM)) ssIdxMW = tmpStep;
            if ((band[bandIdx].bandType == SW_BAND_TYPE) and ( currentMode == AM)) ssIdxAM = tmpStep;
            if (currentMode == FM) ssIdxFM = tmpStep;
            if (currentMode == AM) bwIdxAM = tmpBw; else if (currentMode == FM) bwIdxFM = tmpBw; else bwIdxSSB = tmpBw;
            BandSet();
          } else PRE = true;
          DrawDispl();
          uiPause(400);
        } else {
          PREtap = true;
          elapsedPRE = millis();
          FreqDispl();
        }
      }

        int n = jamButton(L_THIRD);
        if (n >= 0) {

          if (SQUELCHbut and (n != B_SQUELCH)) {
            SQUELCHbut = false;
            squelch = false;
            drawButton(L_THIRD, B_SQUELCH, B_NORMAL);
            FreqDispl();
          }

          if ((bright) and (n != B_LIGHT)) {
            bright = false;
            drawButton(L_THIRD, B_LIGHT, B_NORMAL);
          }

          if (VOLbut) {
            VOLbut = false;
            DrawDispl ();
          }

          if (PRESbut and n != B_RDS and n != B_LIGHT) {
            PRESbut = false;
            drawButton(L_THIRD, B_FM, B_NORMAL);
            DrawDispl();
            PRESoff = true;
          }

          if (bfoOn and (n == B_SCAN or n == B_RETRO or n == B_FM or n == B_MEMO or n == B_SETUP)) {
            bfoOn = false;
            if (n == B_FM) drawButton(L_FIRST, B_BFO, B_BLOCK); else drawButton(L_FIRST, B_BFO, B_NORMAL);
            DrawDispl ();
          }

          if (n == B_FM) {
            if (!PRESoff) {
              if (currentMode != 0) {
                bandIdx = 0;
                currentMode = 0;
                BandSet();
                DrawDispl();
                DrawButThla();
              }
              PRESbut = true;
              drawButton(L_THIRD, B_FM, B_SELECT);
              presetBank = false;
              presetLoad();
              presetSort();
              bool flag = false;
              for (int i = 0; i <= lastPreset; i++) if ((preset[i].presetIdx * 100) >= band[0].minimumFreq and (preset[i].presetIdx * 100) <= band[0].maximumFreq) flag = true;
              if (flag) {
                tft.fillRect(XFreqDispl, YFreqDispl + 20 , 239, 65, TFT_DARKCYAN);
                previousPRES = -1;
                previousFrequency = 0;
              } else {
                uiPause(200);
                PRESbut = false;
                drawButton(L_THIRD, B_FM, B_NORMAL);
              }
            }
          }

          if (n == B_RETRO) {
            RETRObut = true;
            presetLoad();
            presetSort();
            presetSetPos();
            initRetro();
            currentRetroFreq = 0;
            ThirdLayer = false;
            SecondLayer  = true;
          }

          if (n == B_MEMO) {
            MEMObut = true;
            drawList(L_MEMO, "MEMORY BANK");
            displMEMO();
            ThirdLayer = false;
            SecondLayer  = true;
          }

          if (n == B_SETUP) {
            SETUPbut = true;
            drawList(L_SETUP,"SETUP");
            drawButton(L_SETUP, 0, B_BLOCK);
            pageSetup = 0;

            prevVHFon = VHFon;
            prevlangRetroEN = langRetroEN;
            prevbeeperOn = beeperOn;
            prevdigitLigth = digitLigth;
            prevloadMemory = loadMemory;
            prevbatShow = batShow;
            prevmemoPreset = memoPreset;
            prevloadDefault = loadDefault;
            prevsaverOn = saverOn;
            prevsaverTime = saverTime;
            prevdisplayOff = displayOff;
            prevminSCANstep = minSCANstep;
            prevmaxSCANstep = maxSCANstep;
            prevautoSCANstep = autoSCANstep;
            prevSCANaccuracy = SCANaccuracy;
            prevscreenV = screenV;
            prevdisplayPower = displayPower;
            prevRDSalways = RDSalways;
            prevseekAccuracy = seekAccuracy;

            displSETUP();
            ThirdLayer = false;
            SecondLayer  = true;
          }

          if (n == B_SCAN){
            int d = screenV * 40;
            SCANbut = true;
            ScanAGC = AGCgain;
            currentScanFreq = si4735.getFrequency();
            if (currentMode == USB or currentMode == LSB or currentMode == CW) {
              currentScanFreq -= (currentBFO / 1000);
              currentBFO = freqDec = band[bandIdx].lastBFO = 0;
              si4735.setSSBBfo(currentBFOmanu);
              si4735.setFrequency(currentScanFreq);
            }

            if (autoSCANstep) {
              float tmp = float(band[bandIdx].maximumFreq - band[bandIdx].minimumFreq) / (320 - (d * 2));
              float i = maxSCANstep / 2;
              while (i >= minSCANstep) {
                if (tmp > i) {
                  currentMinScanStep = i / 4;
                  currentMaxScanStep = i * 2;
                  i = 0;
                }
                i /= 2;
              }
              if (currentMinScanStep > 0.5) currentMinScanStep = 0.5;
              if ((currentMinScanStep < minSCANstep) or (currentMode == USB or currentMode == LSB or currentMode == CW)) currentMinScanStep = minSCANstep;
              if (currentMaxScanStep == minSCANstep) currentMaxScanStep *= 2;
            } else {
              currentMinScanStep = minSCANstep;
              currentMaxScanStep = maxSCANstep;
            }
            SCANstep = currentMaxScanStep / 2;

            currentScanLine = 159 - d;
            deltaScanLine = 0;
            drawSCAN();
            SCANpause = false;
            pauseSCAN();
            drawSCANgraf(true);
            DrawSCANtxt(true);
            signalScale = 1.5 + (d / 80);
            ThirdLayer = false;
            SecondLayer  = true;
          }

          if (n == B_SEEKUP) {
              SEEK = true;
              SEEKdispl(0);
              drawButton(L_THIRD, B_SEEKUP, B_SELECT);
              if (currentMode != FM) {
                if (band[bandIdx].bandType == MW_BAND_TYPE || band[bandIdx].bandType == LW_BAND_TYPE) {
                  if (seekAccuracy) si4735.setSeekAmSpacing(1); else si4735.setSeekAmSpacing(9);
                  si4735.setSeekAmLimits(band[bandIdx].minimumFreq, band[bandIdx].maximumFreq);
                }
                else {
                  bandIdx = 29;
                  if (seekAccuracy) si4735.setSeekAmSpacing(1); else si4735.setSeekAmSpacing(5);
                  si4735.setSeekAmLimits(band[bandIdx].minimumFreq, band[bandIdx].maximumFreq);
                }
              }
              si4735.seekStationProgress(SeekFreq, checkStopSeeking,  SEEK_UP);
              delay(300);
              SEEK = false;
              drawButton(L_THIRD, B_SEEKUP, B_NORMAL);
              currentFrequency = si4735.getFrequency();
              band[bandIdx].currentFreq = currentFrequency ;
              previousFrequency = currentFrequency;
              FreqDraw(currentFrequency, 0);
              delay(300);
          }

          if (n == B_SEEKDN) {
              SEEK = true;
              SEEKdispl(1);
              drawButton(L_THIRD, B_SEEKDN, B_SELECT);
              if (currentMode != FM) {
                if (band[bandIdx].bandType == MW_BAND_TYPE || band[bandIdx].bandType == LW_BAND_TYPE) {
                  if (seekAccuracy) si4735.setSeekAmSpacing(1); else si4735.setSeekAmSpacing(9);
                  si4735.setSeekAmLimits(band[bandIdx].minimumFreq, band[bandIdx].maximumFreq);
                } else {
                  bandIdx = 29;
                  if (seekAccuracy) si4735.setSeekAmSpacing(1); else si4735.setSeekAmSpacing(5);
                  si4735.setSeekAmLimits(band[bandIdx].minimumFreq, band[bandIdx].maximumFreq);
                }
              }
              si4735.seekStationProgress(SeekFreq, checkStopSeeking,  SEEK_DOWN);
              delay(300);
              SEEK = false;
              drawButton(L_THIRD, B_SEEKDN, B_NORMAL);
              currentFrequency = si4735.getFrequency();
              band[bandIdx].currentFreq = currentFrequency ;
              previousFrequency = currentFrequency;
              FreqDraw(currentFrequency, 0);
              delay(300);
          }

          if (n == B_INFO) {
            subrstatus();
            DrawThla();

            if (MuestraRSSI==true) {MuestraRSSI=false;}
                else {MuestraRSSI=true;}

          }

          if (n == B_LIGHT) {
            if (displayPower) {
              ErrorBeep();
            } else {
              if (bright == false)  {
                bright = true;
                if (bfoOn) bfoOn = false;
                if (PRESbut) drawButton(L_THIRD, B_FM, B_JAM);
                drawButton(L_THIRD, B_LIGHT, B_SELECT);
                previousBrightness = currentBrightness;
              }
              else {
                bright = false;
                if (PRESbut) drawButton(L_THIRD, B_FM, B_SELECT);
                drawButton(L_THIRD, B_LIGHT, B_NORMAL);
              }
            }
          }

          if (n == B_NEXT) {
            DrawMenuPage(L_FORTH);
          }

          if (n == B_PREV) {
            DrawMenuPage(L_FIRST);
          }

          if (n == B_RDS) {
            if (RDS) RDS = false;
            else RDS = true;
            if (!RDS) drawButton(L_THIRD, B_RDS, B_NORMAL);
          }

          if (n == B_SQUELCH) {
            if (displayPower) {
              ErrorBeep();
            } else {
              if (squelch == false)  {
                squelch = true;
                SQUELCHbut = true;
                if (bfoOn) bfoOn = false;
                if (PRESbut) drawButton(L_THIRD, B_FM, B_JAM);
                drawButton(L_THIRD, B_SQUELCH, B_SELECT);
                previousSquelch = currentSquelch;
                DrawDispl();
              }
              else {
                squelch = false;
                SQUELCHbut = false;
                if (PRESbut) drawButton(L_THIRD, B_FM, B_SELECT);
                drawButton(L_THIRD, B_SQUELCH, B_NORMAL);
                FreqDispl();
              }
            }
          }

        }
    }

    // ---- Page 3 (DECODERS): "<" goes to page 2, ">" goes to page 1 ----
         if (ForthLayer) {

      if ((currentMode == LSB || currentMode == USB || currentMode == CW) and
          (x > 139) and (x < 219) and (y > 25) and (y < 60)) {
        for (int n = 0 ; n <= lastdignum ; n++) {
          if ((x > (dn[n].Xdignumos) + (dn[n].Xdignumnr)) and
              (x < ((dn[n].Xdignumos) + (dn[n].Xdignumsr) + (dn[n].Xdignumnr))) and
              (y > (dn[n].Ydignumos) and (y < ((dn[n].Ydignumos) + (dn[n].Ydignumsr))))) {
            Beep(1, 0);
            uiPause(200);
            if (bfoOn == false) {
              freqstepnr = n;
              if (freqstepnr == 0) freqstep = 1000;
              if (freqstepnr == 1) freqstep = 100;
              if (freqstepnr == 2) freqstep = 10;
              FreqDispl();
            } else {
              if (n == 1) stepsizesynth = 10;
              if (n == 2) stepsizesynth = 1;
              FreqDispl();
            }
          }
        }
        x = y = 0;
      }

      int n = jamButton(L_FORTH);
      if (n >= 0) {
        if (n == 10) {
          x = y = 0;
          wifiEnterScreen();
        }
        if (n == 0) {
          x = y = 0;
          RttyScreen();
          DrawForth();
        }
        if (n == 1) {
          x = y = 0;
          SstvScreen();
          DrawForth();
        }
        if (n == 9) {
        x = y = 0;
        CwScreen();
        DrawForth();
        }
        if (n == 8) {
          x = y = 0;
          WefaxScreen();
          DrawForth();
        }

        if (n == B_NEXT) {
          DrawMenuPage(L_FIRST);
        }

        if (n == B_PREV) {
          DrawMenuPage(L_THIRD);
        }
      }
    }
  }

  if (currentRetroFreq != si4735.getFrequency() and RETRObut) {
    if (bandHamRetro) {
      if ((currentRetroFreq - (currentBFO / 1000)) < band[bandHamRetro].minimumFreq or (currentRetroFreq - (currentBFO / 1000)) > band[bandHamRetro].maximumFreq) {
        bandHamRetro = 0;
        currentRetroFreq = si4735.getFrequency() - (currentBFO / 1000);
        bandIdx = bandRetro[RETROband].band;
        currentMode = AM;
        BandSet();
        si4735.setFrequency(currentRetroFreq);
        si4735.setFrequencyStep(bandRetro[RETROband].hardStep);
        band[bandIdx].currentStep = bandRetro[RETROband].hardStep;
        currentBFO = 0;
      }
      if (bandHamRetro) {
        currentBFO += ((si4735.getFrequency() - currentRetroFreq) * 1000);
        currentRetroFreq = si4735.getFrequency();
        if (currentBFO == 16000) {
          currentBFO = 0;
          currentRetroFreq -= 16;
          si4735.setFrequency(currentRetroFreq);
        }
        if (currentBFO == -16000) {
          currentBFO = 0;
          currentRetroFreq += 16;
          si4735.setFrequency(currentRetroFreq);
        }
      }
    } else currentRetroFreq = si4735.getFrequency();
    if (RETROband < 2) bandRetro[RETROband].currentFreq = currentRetroFreq / 100; else bandRetro[RETROband].currentFreq = currentRetroFreq;
    if (bandHamRetro) bandRetro[RETROband].currentFreq -= (currentBFO / 1000);
    drawRETROscale();
  }

  if (currentMode == LSB || currentMode == USB || currentMode == CW)
  {
    if ((currentBFO != previousBFO) or (currentBFOmanu != previousBFOmanu))
    {
      previousBFO = currentBFO;
      previousBFOmanu = currentBFOmanu;
      si4735.setSSBBfo(currentBFO + currentBFOmanu);
      if (bfoOn and !RETRObut) FreqDispl();
    }
  }

  if (currentPRES != previousPRES and PRESbut) {
    if (currentPRES > lastPreset) currentPRES = 0;
    while ((preset[currentPRES].presetIdx * 100) < band[0].minimumFreq or (preset[currentPRES].presetIdx * 100) > band[0].maximumFreq) currentPRES++;

    previousPRES = currentPRES;
    tft.fillRect(XFreqDispl, YFreqDispl + 20 , 239, 36, TFT_DARKCYAN);
    tft.setTextSize(1);
    tft.setTextDatum(BL_DATUM);
    tft.setTextColor(TFT_WHITE, TFT_DARKCYAN );
    tft.drawString(String(preset[currentPRES].presetIdx, 2) + " MHz ", 1, 33);

    tftRusSetFont(T1516_T);
    tftRusSetSize(1);
    tftRusSetColor(TFT_WHITE, TFT_TRANS);
    tftRusSetDatum(BC_T);
    tftRusSetStyle(NBL_T);
    tftRusSetCut(0, 18);
    tftRusPrint(String(preset[currentPRES].PresetName), 120, 50);
    tftRusSetCut(0, 0);
    if (tftRusLength(String(preset[currentPRES].PresetName)) > 18) {
      textScroll = 0;
      elapsedScroll = millis() + 3000;
      directScroll = 1;
    } else directScroll = 0;

    bandIdx = 0;
    si4735.setFrequency((preset[currentPRES].presetIdx) * 100);
    band[bandIdx].currentFreq = si4735.getFrequency();
  }

  if (currentVOL != previousVOL)
  {
    if (currentVOL > MaxVOL) currentVOL = MaxVOL;
    if (currentVOL < MinVOL) currentVOL = MinVOL;
    if (currentVOL == MinVOL) {
      Mutestat = true;
      if (FirstLayer) drawButton(L_FIRST, B_MUTE, B_JAM);
      si4735.setAudioMute(audioMuteOn);
    } else {
      if (Mutestat) {
        Mutestat = false;
        if (FirstLayer) drawButton(L_FIRST, B_MUTE, B_NORMAL);
        si4735.setAudioMute(audioMuteOff);
      }
    }
    previousVOL = currentVOL;
    si4735.setVolume(currentVOL);
    if (RETRObut) drawRetroVol(); else FreqDispl();
  }

  if (currentSquelch != previousSquelch)
  {
    if (currentSquelch > MaxSQUELCH) currentSquelch = MaxSQUELCH;
    if (currentSquelch < MinSQUELCH) currentSquelch = MinSQUELCH;
    previousSquelch = currentSquelch;
    if (RETRObut) drawRetroVol(); else FreqDispl();
  }

  if (currentBrightness != previousBrightness)
  {
    if (currentBrightness < MaxBrightness) currentBrightness = MaxBrightness;
    if (currentBrightness > MinBrightness) currentBrightness = MinBrightness;
    previousBrightness = currentBrightness;
    ledcWrite(LedChannelforTFT, currentBrightness);
  }

  if (currentAGCgain != previousAGCgain)
  {
    AGCgain = 2;
    if (si4735.isCurrentTuneFM())  MaxAGCgain = MaxAGCgainFM;
    else MaxAGCgain = MaxAGCgainAM;

    if (currentAGCgain > MaxAGCgain) currentAGCgain = MaxAGCgain;
    if (currentAGCgain < MinAGCgain) currentAGCgain = MinAGCgain;

    previousAGCgain = currentAGCgain;
    si4735.setAutomaticGainControl(1, currentAGCgain);
    FreqDispl();
  }

}

// Synchronises the AGC gain state with the Si4735.
void checkAGC()  {

  si4735.getAutomaticGainControl();
  if (si4735.isAgcEnabled()) {
    if (AGCgain == 2) si4735.setAutomaticGainControl(1, currentAGCgain);
    if (AGCgain == 0) si4735.setAutomaticGainControl(1, 0);
  } else if (AGCgain == 1) si4735.setAutomaticGainControl(0, 0);
}

// Leaves the volume adjustment mode after a timeout.
void VOLbutoff()  {

  if (((millis() - VOLbutOnTime) > MIN_ELAPSED_VOLbut_TIME * 30) and (VOLbut == true)) {
    VOLbut = false;
    if (FirstLayer) drawButton(L_FIRST, B_VOL, B_NORMAL);
    if (RETRObut) drawButton(L_RETRO, 2, B_NORMAL);
    if (!RETRObut) FreqDispl();
  }
  if (VOLbut == false) VOLbutOnTime = millis();
}

// Refreshes the RDS information when the FM station changes.
void DisplayRDS() {

  if ((currentMode == FM) and (FirstLayer or ThirdLayer or ForthLayer)) {
    if (currentFrequency != previousFrequency) {
      previousFrequency = currentFrequency;
      oldStation = ""; oldProgram = ""; oldRdsTime = "";
      rdsFullText = ""; rdsScrollPos = 0; rdsCandidate = ""; rdsCandidateCount = 0;
      remoteRdsSend('X', "");
      tft.fillRect(XFreqDispl + 70, YFreqDispl + 57, 115, 16, TFT_BLACK);
      tft.fillRect(0, YFreqDispl + 75, 240, 16, TFT_BLACK);

    }
    if ((RDS) and (NewSNR >= 9) and !VOLbut and !AGCgainbut) {
      checkRDS(true);
      rdsScrollTick();
    }
    else {
      tft.fillRect(XFreqDispl + 70, YFreqDispl + 57, 115, 16, TFT_BLACK);
      if (oldStation.length()) remoteRdsSend('N', "");
      oldStation = "";
    }
  }
}

// Periodic RSSI / SNR read-out and squelch decision.
void showtimeRSSI() {

  if ((millis() - elapsedRSSI) > MIN_ELAPSED_RSSI_TIME * RSSIfact)
  {

#if SQUELCH_SINGLE_WRITE
    si4735.getCurrentReceivedSignalQuality();
    NewRSSI = si4735.getCurrentRSSI();
    NewSNR = si4735.getCurrentSNR();

    SignalQuality = SquelchUsesRSSI ? NewRSSI : NewSNR;
    {
      const bool openSquelch = (!Mutestat && SCANpause && SignalQuality >= currentSquelch);
      if (openSquelch) squelchDecay = millis();
      si4735.setAudioMute(openSquelch ? audioMuteOff : audioMuteOn);
    }

#else
    si4735.setAudioMute(audioMuteOn);

    si4735.getCurrentReceivedSignalQuality();

    NewRSSI =si4735.getCurrentRSSI();

    NewSNR = si4735.getCurrentSNR();

    if (SquelchUsesRSSI) {
      SignalQuality = NewRSSI;
    } else {
      SignalQuality = NewSNR;
    }

    if (!Mutestat) {
      if (SignalQuality >= currentSquelch){
        if (SCANpause == true) {
            si4735.setAudioMute(audioMuteOff);
            squelchDecay = millis();
        }
      } else {
        if (millis() > (squelchDecay + squelchDecayTime)) {
         si4735.setAudioMute(audioMuteOn);
        }
      }
   }

#endif
    showRSSI();

    OldRSSI = NewRSSI;

    elapsedRSSI = millis();

  }

}

// Shows the signal values on the display.
void showRSSI() {

  if ((currentMode == FM) and
      (FirstLayer or ThirdLayer or ForthLayer or (SecondLayer and RETRObut and !RETROband))) {
    if (RETRObut) {
      int d = screenV * 80;
      if (si4735.getCurrentPilot())
        tft.fillRect(298 - d, 25, 14, 5, TFT_RED);
      else
        tft.fillRect(298 - d, 25, 14, 5, TFT_BLACK);
    } else {
      sprintf(buffer, "%s", (si4735.getCurrentPilot()) ? "STEREO" : "MONO");
      tft.setTextColor(TFT_WHITE, TFT_RED);
      tft.setTextSize(1);
      tft.setTextDatum(BC_DATUM);
      tft.setTextPadding(0);
      tft.fillRect(XFreqDispl + 191, YFreqDispl + 60, 38, 11, TFT_RED);
      tft.drawString(buffer, XFreqDispl + 210, YFreqDispl + 72);
    }
  }

  rssi = NewRSSI;

  if (FirstLayer or ThirdLayer or ForthLayer) Smeter();

  if ((currentMode == AM) or (currentMode == LSB) or (currentMode == USB) or (currentMode == CW) and
      (FirstLayer or ThirdLayer or ForthLayer or (SecondLayer and RETRObut and !RETROband))) {
    tft.setTextSize(1);
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    if ((FirstLayer or ThirdLayer or ForthLayer) and !PRESbut) {
      tft.setTextDatum(TL_DATUM);
      tft.drawString("RSSI " + String(NewRSSI) + " dBuV ", XFreqDispl + 8, YFreqDispl + 75);
      tft.setTextDatum(TR_DATUM);
      tft.drawString(" SNR " + String(NewSNR) + " dB", XFreqDispl + 180, YFreqDispl + 75);
    }
  }

  VOLbutoff();
}

// Rotary encoder: depending on the active mode it tunes, changes volume, BFO, AGC, brightness, squelch,
// scrolls lists and presets, or moves the scan line.
void encoderCheck()  {

  // The WiFi screen owns the touch UI; do not let the encoder retune the receiver underneath it.
  if (wifiScreen) { encoderCount = 0; return; }
  if (encoderCount != 0)
  {
    bool mainpurp = true;

    if (SCANbut and VOLbut == false and bfoOn == false) {
      int d = screenV * 40;
      if (SCANpause == false) {
        SCANpause = true;
        pauseSCAN();
      }
      float tmpcurline = (encoderCount == 1) ? (currentScanLine + (float(band[bandIdx].currentStep) / SCANstep)) : (currentScanLine - (float(band[bandIdx].currentStep) / SCANstep));
      if ((encoderCount == 1 and (currentScanFreq + ((tmpcurline - 159 + d + deltaScanLine) * SCANstep)) <= band[bandIdx].maximumFreq) or (encoderCount != 1 and (currentScanFreq + ((tmpcurline - 159 + d + deltaScanLine) * SCANstep)) >= band[bandIdx].minimumFreq)) {
        int tmpline = currentScanLine;
        currentScanLine = tmpcurline;

        if (currentMode == USB or currentMode == LSB or currentMode == CW) {
          if (encoderCount == 1) currentBFO -= 1000; else currentBFO += 1000;
          if (currentBFO <= -16000) {
            currentBFO += 16000;
            si4735.setFrequency(si4735.getFrequency() + 16);
            checkAGC();
          }
          if (currentBFO >= 16000) {
            currentBFO -= 16000;
            si4735.setFrequency(si4735.getFrequency() - 16);
            checkAGC();
          }
          si4735.setSSBBfo(currentBFO + currentBFOmanu);
          band[bandIdx].lastBFO = currentBFO;
        } else {
          if (encoderCount == 1) si4735.frequencyUp(); else si4735.frequencyDown();
        }

        if (trunc(currentScanLine) < 0) {
          for (int i = 319 - (d * 2); i > (abs(currentScanLine) - 1); i--) {
            ScanValueRSSI[i] = ScanValueRSSI[int(i + currentScanLine)];
            ScanValueSNR[i] = ScanValueSNR[int(i + currentScanLine)];
          }
          for (int i = 0; i < abs(currentScanLine); i++) {
            ScanValueRSSI[i] = 198 + d;
            ScanValueSNR[i] = 0;
          }
          deltaScanLine += currentScanLine;
          currentScanLine = 0;
          ScanEmpty = true;
          for (int i = 0; i < 320; i++) ScanMark[i] = false;
          drawSCANgraf(false);
          DrawSCANtxt(true);
          posScan = 0;
        } else {
          if (trunc(currentScanLine) > (319 - (d * 2))) {
            for (int i = currentScanLine - 319 + (d * 2); i < (320 - (d * 2)); i++) {
              ScanValueRSSI[int(i - currentScanLine + 319 - (d * 2))] = ScanValueRSSI[i];
              ScanValueSNR[int(i - currentScanLine + 319 - (d * 2))] = ScanValueSNR[i];
            }
            for (int i = 639 - (d * 4) - currentScanLine; i < (320 - (d * 2)); i++) {
              ScanValueRSSI[i] = 198 + d;
              ScanValueSNR[i] = 0;
            }
            deltaScanLine += currentScanLine - 319 + (d * 2);
            currentScanLine = 319 - (d * 2);
            ScanEmpty = true;
            for (int i = 0; i < 320; i++) ScanMark[i] = false;
            drawSCANgraf(false);
            DrawSCANtxt(true);
            posScan = 0;
          } else {
            if (encoderCount != 1) currentScanLine -= 10;
            drawSCANline(tmpline);
            if (encoderCount != 1) currentScanLine += 10;
            drawSCANline(currentScanLine);
            DrawSCANtxt(true);
          }
        }
      }
      mainpurp = false;
    }

    if (bfoOn)  {
#ifdef IhaveSI5351
      currentBFOmanu = 0;
      if (encoderCount == 1) {
        FreqSI5351 = FreqSI5351 + stepsizesynth;
      } else {
        FreqSI5351 = FreqSI5351 - stepsizesynth;
      }
      calibratSI5351 = false;
      si5351wire.set_freq(FreqSI5351, CLK_Xtal);
      mainpurp = false;
#endif

#ifdef IhaveCrystal
      if (RETRObut) {
        currentBFOmanu = (encoderCount == 1) ? (currentBFOmanu - currentBFOStep) : (currentBFOmanu + currentBFOStep);
        if (currentBFOmanu == 1000) {
          currentBFOmanu = 0;
          currentRetroFreq--;
        }
        if (currentBFOmanu == -1000) {
          currentBFOmanu = 0;
          currentRetroFreq++;
        }
      } else {
        currentBFOmanu = (encoderCount == 1) ? (currentBFOmanu + currentBFOStep) : (currentBFOmanu - currentBFOStep);
        if (currentBFOmanu > 999 or currentBFOmanu < -999) currentBFOmanu = previousBFOmanu;
      }
      mainpurp = false;
#endif
    }

    if (RETRObut and !VOLbut and !bfoOn) {
      if (scrollRetro) {
        if (encoderCount == 1) scrollRetro = 1; else scrollRetro = -1;
      } else {
        float tmpmax = bandRetro[RETROband].maximumFreq;
        float tmpmin = bandRetro[RETROband].minimumFreq;
        if (bandIdx == 0) {
          tmpmax *= 100;
          tmpmin *= 100;
        }
        if ((encoderCount == 1 and (currentRetroFreq + band[bandIdx].currentStep) <= tmpmax) or (encoderCount != 1 and (currentRetroFreq - band[bandIdx].currentStep) >= tmpmin)) {
          if (bandHamRetro) {
            currentRetroFreq += encoderCount;
          } else {
            if (encoderCount == 1) si4735.frequencyUp(); else si4735.frequencyDown();
          }
        }
      }
      mainpurp = false;
    }

    if (cityRETRObut) {
      if (encoderCount == 1) cityRetroRotary = 1; else cityRetroRotary = -1;
      drawRetroCity();
      mainpurp = false;
    }

    if (PRESbut and !bright) {
      currentPRES = (encoderCount == 1) ? (currentPRES + currentPRESStep) : (currentPRES - currentPRESStep);
      if (currentPRES == 255) currentPRES = lastPreset;
      if (currentPRES > lastPreset) currentPRES = 0;
      while ((preset[currentPRES].presetIdx * 100) < band[0].minimumFreq or (preset[currentPRES].presetIdx * 100) > band[0].maximumFreq) {
        currentPRES = (encoderCount == 1) ? (currentPRES + currentPRESStep) : (currentPRES - currentPRESStep);
        if (currentPRES > lastPreset) {
          if (encoderCount == 1) currentPRES = 0; else currentPRES = lastPreset;
        }
      }
      mainpurp = false;
    }

    if (bright) {
      currentBrightness = (encoderCount == 1) ? (currentBrightness - 10) : (currentBrightness + 10);
      mainpurp = false;
    }

    if (SQUELCHbut) {
      currentSquelch = (encoderCount == 1) ? (currentSquelch + currentSQUELCHStep) : (currentSquelch - currentSQUELCHStep);
      SQUELCHbutOnTime = millis();
      squelchDecay = 0;
      mainpurp = false;
      si4735.getCurrentReceivedSignalQuality();
      if (SquelchUsesRSSI) {
        SignalQuality = NewRSSI;
      } else {
        SignalQuality = NewSNR;
      }
      if (SignalQuality >= currentSquelch){
        if (SCANpause == true) {
          si4735.setAudioMute(audioMuteOff);
        }
      } else {
        si4735.setAudioMute(audioMuteOn);
      }
    }

    if (VOLbut) {
      currentVOL = (encoderCount == 1) ? (currentVOL + currentVOLStep) : (currentVOL - currentVOLStep);
      VOLbutOnTime = millis();
      mainpurp = false;
    }

    if (AGCgainbut) {
      currentAGCgain = (encoderCount == 1) ? (currentAGCgain + currentAGCgainStep) : (currentAGCgain - currentAGCgainStep);
      mainpurp = false;
    }

    if (SETUPbut) {
      pageSetup = (encoderCount == 1) ? (pageSetup + 1) : (pageSetup - 1);
      if (pageSetup < 0) pageSetup = 0;
      if (!pageSetup) drawButton(L_SETUP, 0, B_BLOCK); else drawButton(L_SETUP, 0, B_NORMAL);
      if (pageSetup > maxPageSetup) pageSetup = maxPageSetup;
      if (pageSetup == maxPageSetup) drawButton(L_SETUP, 1, B_BLOCK); else drawButton(L_SETUP, 1, B_NORMAL);
      displSETUP();
      mainpurp = false;
    }

    if (MEMObut) {
      if (MEMOadd) {
        charMemoName = (encoderCount == 1) ? (charMemoName + 1) : (charMemoName - 1);
        if (charMemoName == 144 and encoderCount == 1) charMemoName = 32;
        if (charMemoName == 128 and encoderCount == 1) charMemoName = 144;
        if (charMemoName == 192) charMemoName = 128;
        if (charMemoName == 127 and encoderCount != 1) charMemoName = 191;
        if (charMemoName == 143 and encoderCount != 1) charMemoName = 127;
        if (charMemoName == 31) charMemoName = 143;
      } else {
        currentMemo = (encoderCount == 1) ? (currentMemo + 1) : (currentMemo - 1);
        if (currentMemo < 0) currentMemo = 0;
        if (presetBank) {
          if (currentMemo > lastPreset) currentMemo = lastPreset;
        } else {
          if (currentMemo > lastMemoBank) currentMemo = lastMemoBank;
        }
        displMEMO();
      }
      mainpurp = false;
    }

    if (mainpurp)
    {

     if (!Mutestat) {
      si4735.getCurrentReceivedSignalQuality();
      if (SquelchUsesRSSI){
        SignalQuality = si4735.getCurrentRSSI();
      } else {
        SignalQuality = si4735.getCurrentSNR();
      }
      if (SignalQuality >= currentSquelch){
        if (SCANpause == true) {
          si4735.setAudioMute(audioMuteOff);
          squelchDecay = millis();
        }
      } else {
        if (millis() > (squelchDecay + squelchDecayTime)) {
          si4735.setAudioMute(audioMuteOn);
        }
      }
   }

      if (currentMode == LSB || currentMode == USB || currentMode == CW) {
        if (encoderCount == 1) {
          freqDec = freqDec - freqstep;
          int freqTot = (si4735.getFrequency() * 1000) + (freqDec * -1);
          if ( freqTot > (band[bandIdx].maximumFreq * 1000)) {
            si4735.setFrequency(band[bandIdx].maximumFreq);
            freqDec = 0;
          }
          if (freqDec <= -16000)  {
            freqDec = freqDec + 16000;
            int freqPlus16 = currentFrequency + 16;
            MuteAudOn();
            si4735.setFrequency(freqPlus16);
          }
          currentBFO = freqDec;
        } else {
          freqDec = freqDec + freqstep;
          int freqTot = (si4735.getFrequency() * 1000) - freqDec;
          if ( freqTot < (band[bandIdx].minimumFreq * 1000)) {
            si4735.setFrequency(band[bandIdx].minimumFreq);
            freqDec = 0;
          }
          if (freqDec >= 16000)  {
            freqDec = freqDec - 16000;
            int freqMin16 = currentFrequency - 16;
            MuteAudOn();
            si4735.setFrequency(freqMin16);
          }
          currentBFO = freqDec;
        }
        band[bandIdx].lastBFO = currentBFO;
        checkAGC();
      } else  {
        if (encoderCount == 1) {
          si4735.frequencyUp();
        } else {
          si4735.frequencyDown();
        }
      }
      band[bandIdx].currentFreq = si4735.getFrequency();
    }
    if (!PRESbut and !RETRObut and !VOLbut and !AGCgainbut and !bright and !cityRETRObut and !bandRETRObut and !SETUPbut and !MEMObut and !SQUELCHbut) FreqDispl();
    if (SCANbut) {
      DrawSCANind();
      DisplaySCANsignal();
    }
    encoderCount = 0;
  }
}

// Encoder push-button: tells short and long presses apart, cancels the active adjustment mode
// or cycles between volume and squelch control.
void encoderButtonCheck()  {

  if (wifiScreen) { encoderButton = 0; return; }
  if (analogRead(ENCODER_SWITCH) < 500 and (ThirdLayer or FirstLayer or SecondLayer)) {
      Beep(1, 0);
      long encTime = millis() + 1000;
      while (analogRead(ENCODER_SWITCH) < 500 and encTime > millis());
      if (analogRead(ENCODER_SWITCH) < 500) {

       Beep(1, 0);
       pressed = tft.getTouch(&x, &y);
       if (pressed) {

        Beep(1, 0);
        x = y = 0;
        bool tmp;
        if (SCANbut) {
          tmp = SCANpause;
          SCANpause = true;
          pauseSCAN();
          deltaScanLine += currentScanLine - 159 + (screenV * 40);
        }
        screenV = !screenV;
        prevscreenV = screenV;
        if (SCANbut) {
          currentScanLine = 159 - (screenV * 40);
          ScanEmpty = true;
          for (int i = 0; i < 320; i++) ScanMark[i] = false;
          drawSCANgraf(true);
          DrawSCANtxt(true);
          posScan = 0;
        }
        screenRotate();
        returnLayer();
        if (SCANbut) {
          SCANpause = false;
          pauseSCAN();
          SCANpause = tmp;
          pauseSCAN();
        }
        delay(500);

       } else if (MEMObut) {

        presetBank = !presetBank;
        if (presetBank) {
          presetLoad();
          presetSort();
          if (lastPreset < 0) presetBank = false; else currentMemo = 0;
        } else currentMemo = 0;
        drawButtons(L_MEMO);
        if (presetBank) {
          drawButton(L_MEMO, 0, B_BLOCK);
          drawButton(L_MEMO, 1, B_BLOCK);
          drawButton(L_MEMO, 2, B_BLOCK);
        }
        displMEMO();

       } else {

        if ((currentMode == LSB || currentMode == USB || currentMode == CW) and !RETRObut) {
          if (bfoOn) bfoOn = false; else bfoOn = true;
          if (FirstLayer) {
            if (bfoOn) {
              drawButton(L_FIRST, B_BFO, B_SELECT);
              drawButton(L_FIRST, B_STEP, B_NORMAL);
            } else {
              drawButton(L_FIRST, B_BFO, B_NORMAL);
              drawButton(L_FIRST, B_STEP, B_BLOCK);
            }
          }
          if (VOLbut) {
            VOLbut = false;
            if (FirstLayer) drawButton(L_FIRST, B_VOL, B_NORMAL);
          }
          bfoTr = true;
          FreqDispl();
          if (SCANbut) {
            if (bfoOn) drawButton(L_SCAN, 2, B_NORMAL); else drawButton(L_SCAN, 2, B_BLOCK);
            if (bfoOn) {
              if (SCANpause == false) {
                SCANpause = true;
                pauseSCAN();
              }
            } else {
              DrawSCANind();
              DisplaySCANsignal();
            }
          }
        } else if (RETRObut and RETROband > 3) {
          if (currentMode == LSB || currentMode == USB) {
            bandHamRetro = 0;
            currentRetroFreq = si4735.getFrequency() - (currentBFO / 1000);
            bandIdx = bandRetro[RETROband].band;
            currentMode = AM;
            BandSet();
            si4735.setFrequency(currentRetroFreq);
            si4735.setFrequencyStep(5);
            band[bandIdx].currentStep = 5;
            currentBFO = 0;
            drawRETROscale();
          } else {
            int i = 1;
            while (currentRetroFreq < band[i].minimumFreq or currentRetroFreq > band[i].maximumFreq) i++;
            if (bandMode[i] == LSB or bandMode[i] == USB) {
              bandIdx = i;
              currentMode = bandMode[i];
              previousMode = currentMode;
              band[bandIdx].prefmod = currentMode;
              BandSet();
              currentBFO = 0;
              currentBFOmanu = 0;
              currentBFOStep = 25;
              si4735.setFrequency(currentRetroFreq);
              bandHamRetro = i;
              drawRETROscale();
            }
          }
          checkAGC();
        } else ErrorBeep();
       }
      } else {
        long encTime = millis() + 400;
        while (analogRead(ENCODER_SWITCH) > 500 and encTime > millis());
        if (analogRead(ENCODER_SWITCH) < 500) {
          while (analogRead(ENCODER_SWITCH) < 500);
          long encTime = millis() + 400;
          while (analogRead(ENCODER_SWITCH) > 500 and encTime > millis());
          if (analogRead(ENCODER_SWITCH) < 500) {

            if (RETRObut) scrollRetro = -1;
            if ((currentMode != LSB) and (currentMode != USB) and (currentMode != CW) and (ThirdLayer or FirstLayer))   {
              SEEK = true;
              SEEKdispl(1);
              if (ThirdLayer) drawButton(L_THIRD, B_SEEKDN, B_SELECT);
              if (currentMode != FM) {
                if (band[bandIdx].bandType == MW_BAND_TYPE || band[bandIdx].bandType == LW_BAND_TYPE) {
                  si4735.setSeekAmSpacing(1);
                  si4735.setSeekAmLimits(band[bandIdx].minimumFreq, band[bandIdx].maximumFreq);
                }
                else {
                  bandIdx = 29;
                  si4735.setSeekAmSpacing(1);
                  si4735.setSeekAmLimits(band[bandIdx].minimumFreq, band[bandIdx].maximumFreq);
                }
              }
              si4735.seekStationProgress(SeekFreq, checkStopSeeking,  SEEK_DOWN);
              delay(300);
              SEEK = false;
              if (ThirdLayer) drawButton(L_THIRD, B_SEEKDN, B_NORMAL);
              currentFrequency = si4735.getFrequency();
              band[bandIdx].currentFreq = currentFrequency ;
              previousFrequency = currentFrequency;
              FreqDraw(currentFrequency, 0);
              delay(300);
            }
          } else {

            if (RETRObut) scrollRetro = 1;
            if ((currentMode != LSB) and (currentMode != USB) and (currentMode != CW) and (ThirdLayer or FirstLayer))   {
              SEEK = true;
              SEEKdispl(0);
              if (ThirdLayer) drawButton(L_THIRD, B_SEEKUP, B_SELECT);
              if (currentMode != FM) {
                if (band[bandIdx].bandType == MW_BAND_TYPE || band[bandIdx].bandType == LW_BAND_TYPE) {
                  si4735.setSeekAmSpacing(1);
                  si4735.setSeekAmLimits(band[bandIdx].minimumFreq, band[bandIdx].maximumFreq);
                } else {
                  bandIdx = 29;
                  si4735.setSeekAmSpacing(1);
                  si4735.setSeekAmLimits(band[bandIdx].minimumFreq, band[bandIdx].maximumFreq);
                }
              }
              si4735.seekStationProgress(SeekFreq, checkStopSeeking,  SEEK_UP);
              delay(300);
              SEEK = false;
              if (ThirdLayer) drawButton(L_THIRD, B_SEEKUP, B_NORMAL);
              currentFrequency = si4735.getFrequency();
              band[bandIdx].currentFreq = currentFrequency ;
              previousFrequency = currentFrequency;
              FreqDraw(currentFrequency, 0);
              delay(300);
            }
          }
        } else {

         bool mainpurp = true;

         if (scrollRetro) {
            scrollRetro = 0;
            mainpurp = false;
         }

         if (cityRETRObut) {
            cityRETRObut = false;
            RETRObut = true;
            if (prevPresetId != PresetId) {
              prevPresetId = PresetId;
              currentPRES = 0;
              presetLoad();
              presetSort();
              presetSetPos();
            }
            drawRETRO();
            currentRetroFreq = 0;
            mainpurp = false;
         }

         if (PRESbut) {
            PRESbut = false;
            drawButton(L_THIRD, B_FM, B_NORMAL);
            DrawDispl();
            mainpurp = false;
         }

         if (bright) {
            bright = false;
            drawButton(L_THIRD, B_LIGHT, B_NORMAL);
            mainpurp = false;
         }

         if (AGCgainbut) {
            AGCgainbut = false;
            FreqDispl();
            drawButton(L_FIRST, B_ATT, B_NORMAL);
            mainpurp = false;
         }

         if (SETUPbut) mainpurp = false;

         if (MEMObut) {
            if (MEMOadd) {
              posMemoName++;
              if (posMemoName < 20) charMemoName = addMemoName[posMemoName];
            } else {
              if (presetBank) {
                int tmpBand = bandFreq(preset[currentMemo].presetIdx);
                if (tmpBand == 29 and (preset[currentMemo].presetIdx < 153 or preset[currentMemo].presetIdx > 30000)) {
                  ErrorBeep();
                } else {
                  Beep(1, 0);
                  if (bandIdx != tmpBand or currentMode != bandMode[tmpBand]) {
                    bandIdx = tmpBand;
                    currentMode = bandMode[tmpBand];
                    BandSet();
                  }
                  if (tmpBand) si4735.setFrequency(preset[currentMemo].presetIdx); else si4735.setFrequency(preset[currentMemo].presetIdx * 100);
                  band[bandIdx].currentFreq = si4735.getFrequency();
                  FreqDispl();
                  displMEMO();
                }
              } else {
                if (MemoBank[currentMemo].freq < 153 or MemoBank[currentMemo].freq > 30000) {
                  ErrorBeep();
                } else {
                  if (bandIdx != (MemoBank[currentMemo].band & 0x1F) or currentMode != trunc(MemoBank[currentMemo].band / 32)) {
                    bandIdx = MemoBank[currentMemo].band & 0x1F;
                    currentMode = trunc(MemoBank[currentMemo].band / 32);
                    BandSet();
                  }
                  si4735.setFrequency(MemoBank[currentMemo].freq);
                  band[bandIdx].currentFreq = MemoBank[currentMemo].freq;
                  FreqDispl();
                }
              }
              checkAGC();
            }
            mainpurp = false;
         }

#ifdef IhaveSI5351
         if (FirstLayer) {
            if ((bfoOn) and (calibratSI5351 == false)) {
              calibratSI5351 = true;
              calibratvalSI5351 = 3276800 - FreqSI5351;
              FreqDispl();
              mainpurp = false;
            }
         }
#endif
         if (mainpurp) {

          if (encoderBtnState == 0) {
            SQUELCHbut = false;
            squelchDecay = 0;
            if (VOLbut) VOLbut = false; else VOLbut = true;
          }
          if (encoderBtnState == 1) {
            VOLbut = false;
            if (SQUELCHbut) SQUELCHbut = false; else SQUELCHbut = true;
          }
          if (encoderBtnState == 2) {
            VOLbut = false;
            SQUELCHbut = false;
            squelchDecay = 0;
          }
          encoderBtnState = encoderBtnState + 1;
          if (encoderBtnState == 3) encoderBtnState = 0;

          if (FirstLayer) {
            if (VOLbut) drawButton(L_FIRST, B_VOL, B_SELECT); else drawButton(L_FIRST, B_VOL, B_NORMAL);
          }
          if (RETRObut) {
            if (VOLbut) drawButton(L_RETRO, 2, B_SELECT); else drawButton(L_RETRO, 2, B_NORMAL);
          }
          if (bfoOn) {
            bfoOn = false;
            if (FirstLayer) drawButton(L_FIRST, B_BFO, B_NORMAL);
            if (RETRObut) drawRETROscale();
          }
          if (RETRObut) drawRetroVol(); else FreqDispl();
          if (SCANbut) {
            if (VOLbut) {
              if (SCANpause == false) {
                SCANpause = true;
                pauseSCAN();
              }
            } else {
              DrawSCANind();
              DisplaySCANsignal();
            }
          }
         }
        }
      }
    while (analogRead(ENCODER_SWITCH) < 500);
  }
}

// Cycles the tuning step (or the BFO step while BFO is active).
void setStep()  {

  if (bfoOn && (currentMode == LSB || currentMode == USB || currentMode == CW))
  {
    if (currentBFOStep == 1) currentBFOStep = 10;
    else if (currentBFOStep == 10) currentBFOStep = 25;
    else currentBFOStep = 1;
  }
  if (SCANbut == false) {
    useBand();
    checkAGC();
    DrawDispl();
  }
}

// Audible feedback (only when a BEEPER pin is defined and beeperOn is set).
void Beep(int cnt, int tlb) {

#ifdef BEEPER
  if (beeperOn) {
    int tla = 100;
    for (int i = 0; i < cnt; i++) {

      delay(tla);

      delay(tlb);
    }
  }
#else

  (void)cnt; (void)tlb;
#endif
}

// Full redraw of main page 1 (TUNE).
void DrawFila()   {

  FirstLayer = true;
  SecondLayer = false;
  tft.fillScreen(TFT_BLACK);
  DrawButFila();
  DrawDispl();
  RepaintRDS();
  DrawSmeter();
  DrawVolumeIndicator();
  DrawBatteryIndicator();
  elapsedBat = 0;
}

// Full redraw of main page 2 (TOOLS).
void DrawThla()  {

  ThirdLayer = true;
  ForthLayer = false;
  tft.fillScreen(TFT_BLACK);
  DrawButThla();
  DrawDispl();
  RepaintRDS();
  DrawSmeter();
  DrawVolumeIndicator();
  DrawBatteryIndicator();
  elapsedBat = 0;
}

// Full redraw of main page 3 (DECODERS).
void DrawForth() {
  FirstLayer  = false;
  SecondLayer = false;
  ThirdLayer  = false;
  ForthLayer  = true;

  tft.fillScreen(TFT_BLACK);
  DrawDispl();
  RepaintRDS();
  DrawSmeter();
  Smeter();
  DrawVolumeIndicator();
  VolumeIndicator(si4735.getVolume());
  DrawBatteryIndicator();
  elapsedBat = 0;

  drawButtons(L_FORTH);
}

// Label of the preferred SSTV mode button.
const char *sstvPreferLabel() {
  switch (sstvDec.status().prefer) {
    case sstv::SstvMode::MartinM1:  return "M1";
    case sstv::SstvMode::MartinM2:  return "M2";
    case sstv::SstvMode::ScottieS1: return "S1";
    case sstv::SstvMode::ScottieS2: return "S2";
    case sstv::SstvMode::Robot36:   return "R36";
    default:                        return "AUTO";
  }
}


// Draws one of the four bottom buttons of the SSTV screen.
// Draws one of the four bottom buttons of the SSTV screen (sin sprites: primitivas TFT).
void sstvDrawButton(int slot, const char *label) {
  const int x = slot * But_Width;
  const int y = SSTV_BTN_Y;
  const int w = But_Width;
  const int h = But_Height;
  const uint16_t bg = C_PANEL;

  // Fondo negro que cubre TODO el area del boton (incluidas las esquinas
  // redondeadas): si no, las esquinas muestran lo que habia debajo.
  tft.fillRect(x, y, w, h, TFT_BLACK);

  tft.fillRoundRect(x + 2, y + 2, w - 4, h - 4, 4, bg);
  tft.drawRoundRect(x + 2, y + 2, w - 4, h - 4, 4, C_GRID);
  tft.setTextColor(C_WHITE, bg);
  tft.setTextFont(1);
  tft.setTextSize(2);
  tft.setTextDatum(MC_DATUM);
  tft.setTextPadding(0);
  tft.drawString(label, x + w / 2, y + h / 2 + 1);
}
// Draws BACK, mode, RESET and FULL.
void sstvDrawButtons() {
  sstvDrawButton(0, "BACK");
  sstvDrawButton(1, sstvPreferLabel());
  sstvDrawButton(2, "RESET");
  sstvDrawButton(3, "FULL");
}

// Destroys and rebuilds the decoder object so that no state of the previous picture survives.
void sstvResetDecoder(bool stopFirst) {
  if (stopFirst) sstvDec.stop();
  sstvDec.~SstvDecT();
  new (&sstvDec) SstvDecT();
}

// Frees the RAM copy of the picture.
void sstvFreeImage() {
  if (sstvImg) { free(sstvImg); sstvImg = nullptr; }
  sstvFull = false;
}

// Clears the picture area and the RAM copy.
void sstvClearPicture() {
  // Limpia toda la pantalla (imagen + zona de botones + margen derecho).
  tft.fillScreen(TFT_BLACK);
  if (sstvImg) memset(sstvImg, 0, (size_t)SSTV_PIC_W * SSTV_PIC_H);
  if (sstvFull) {
    for (int r = 0; r < SSTV_IMG_H; r++) sstvDrawRowFull(r);
  } else {
    for (int r = 0; r < SSTV_PIC_H; r++) sstvDrawRowView(r);
    sstvDrawButtons();
    sstvHud();
  }
}

// Converts RGB565 to RGB332 (with optional ordered dithering) to keep the picture buffer small.
static inline uint8_t sstvTo332(uint16_t c, int px, int py) {
  const int r5 = (c >> 11) & 31, g6 = (c >> 5) & 63, b5 = c & 31;
#if SSTV_DITHER
  static const uint8_t kBayer[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};
  const int m = kBayer[((py & 3) << 2) | (px & 3)] + 0;
#else
  const int m = 8;
#endif
  int r = (r5 * 112 / 31 + m) >> 4;
  int g = (g6 * 112 / 63 + m) >> 4;
  int b = (b5 * 48 / 31 + m) >> 4;
  if (r > 7) r = 7;
  if (g > 7) g = 7;
  if (b > 3) b = 3;
  return (uint8_t)((r << 5) | (g << 2) | b);
}

// Builds the RGB332 -> RGB565 palette.
void sstvInitPal() {
  for (int i = 0; i < 256; i++) {
    const int r3 = (i >> 5) & 7, g3 = (i >> 2) & 7, b2 = i & 3;
    const int r = (r3 << 2) | (r3 >> 1);
    const int g = (g3 << 3) | g3;
    const int b = (b2 << 3) | (b2 << 1) | (b2 >> 1);
    sstvPal[i] = (uint16_t)((r << 11) | (g << 5) | b);
  }
}

// Blends two RGB565 colours (w = 0..256).
static inline uint16_t sstvLerp565(uint16_t a, uint16_t b, int w) {
  const int iw = 256 - w;
  const int r  = (((a >> 11) & 31) * iw + ((b >> 11) & 31) * w + 128) >> 8;
  const int g  = (((a >> 5) & 63) * iw + ((b >> 5) & 63) * w + 128) >> 8;
  const int bl = ((a & 31) * iw + (b & 31) * w + 128) >> 8;
  return (uint16_t)((r << 11) | (g << 5) | bl);
}

// Almacena a 224x176 (SSTV_PIC_W×SSTV_PIC_H). El decodificador entrega 320 px
// (SSTV_IMG_W) por linea; aqui se reduce el eje X por vecino mas cercano.
// En Y, 240 lineas de origen se proyectan sobre 176 filas de almacenamiento
// (aprox. 1.36 origenes por fila: la ultima escribe la definitiva, como ya
// hacia el decodificador con su promedio interno).
void sstvBlit(const sstv::SstvLine &ln) {
  if (!sstvImg || ln.y >= SSTV_IMG_H) return;
  const int yp = (ln.y * SSTV_PIC_H) / SSTV_IMG_H;   // 0..175
  uint8_t *dst = sstvImg + (size_t)yp * SSTV_PIC_W;

  // Interpolacion bilineal SOLO en X: de 320 px de origen (ln.px) a 224 px
  // de almacenamiento (SSTV_PIC_W). Es el mismo kernel que usaba la version 6
  // en sstvViewInitTables(), pero aplicado al vuelo sobre la linea recien
  // recibida, sin necesidad de guardar los 320 px.
  for (int i = 0; i < SSTV_PIC_W; i++) {
    int32_t f = (int32_t)(((2L * i + 1) * SSTV_IMG_W * 128L) / SSTV_PIC_W) - 128;
    if (f < 0) f = 0;
    int x0 = f >> 8;
    const int wx = f & 255;
    if (x0 > SSTV_IMG_W - 1) x0 = SSTV_IMG_W - 1;
    const int x1 = (x0 + 1 < SSTV_IMG_W) ? x0 + 1 : x0;
    const uint16_t c = sstvLerp565(ln.px[x0], ln.px[x1], wx);
    // Ojo: el patron de dithering usa ahora yp (fila de destino), no ln.y.
    // Asi dos lineas de origen que caigan en la misma fila de destino no
    // alternan el patron y no producen "parpadeo" de trama.
    dst[i] = sstvTo332(c, i, yp);
  }

   if (sstvFull) {
    int dy0 = (yp * SSTV_IMG_H) / SSTV_PIC_H - 1;
    int dy1 = ((yp + 1) * SSTV_IMG_H) / SSTV_PIC_H + 1;
    if (dy0 < 0) dy0 = 0;
    if (dy1 >= SSTV_IMG_H) dy1 = SSTV_IMG_H - 1;
    // En FULL cada linea de origen pinta ~3 filas de destino. Para no
    // bloquear el bus SPI mas de la cuenta, en FULL solo se redibuja la
    // fila central; las de arriba/abajo se rellenan con la siguiente
    // pasada del decoder (que llega en pocos ms).
    const int dyMid = (dy0 + dy1) / 2;
    sstvDrawRowFull(dyMid);
  } else {
    sstvDrawRowView(yp);
  }
}

// Tablas de ampliacion 224 -> 320 (solo se usan en FULL SCREEN).
static uint16_t sstvFullVwX0[SSTV_IMG_W];
static uint8_t  sstvFullVwWx[SSTV_IMG_W];

void sstvFullInitTables() {
  for (int dx = 0; dx < SSTV_IMG_W; dx++) {
    int32_t f = (int32_t)(((2L * dx + 1) * SSTV_PIC_W * 128L) / SSTV_IMG_W) - 128;
    if (f < 0) f = 0;
    int x0 = f >> 8;
    if (x0 > SSTV_PIC_W - 1) x0 = SSTV_PIC_W - 1;
    sstvFullVwX0[dx] = (uint16_t)x0;
    sstvFullVwWx[dx] = (uint8_t)(f & 255);
  }
}

// Vista normal: la fila de almacenamiento se copia directa (224 px).
void sstvDrawRowView(int dy) {
  if (dy < 0 || dy >= SSTV_PIC_H) return;
  const uint8_t *src = sstvImg + (size_t)dy * SSTV_PIC_W;

  // Doble buffer estático: evita que el DMA lea memoria liberada (glitches)
  // y evita bloquear el CPU con dmaWait() (lo que desincronizaba el SSTV).
  static uint16_t rowBufA[SSTV_PIC_W];
  static uint16_t rowBufB[SSTV_PIC_W];
  static bool useA = true;
  uint16_t *rowBuf = useA ? rowBufA : rowBufB;
  useA = !useA;

  for (int i = 0; i < SSTV_PIC_W; i++) {
    const uint16_t c = sstvPal[src[i]];
    rowBuf[i] = (c >> 8) | (c << 8);
  }
  tft.pushImage(0, dy, SSTV_PIC_W, 1, rowBuf);
}

// FULL SCREEN: interpola 224x176 -> 320x240 y dibuja la fila dy (0..239).
void sstvDrawRowFull(int dy) {
  int32_t f = (int32_t)(((2L * dy + 1) * SSTV_PIC_H * 128L) / SSTV_IMG_H) - 128;
  if (f < 0) f = 0;
  int y0 = f >> 8;
  const int wy = f & 255;
  if (y0 > SSTV_PIC_H - 1) y0 = SSTV_PIC_H - 1;
  const int y1 = (y0 + 1 < SSTV_PIC_H) ? y0 + 1 : y0;
  const uint8_t *r0 = sstvImg + (size_t)y0 * SSTV_PIC_W;
  const uint8_t *r1 = sstvImg + (size_t)y1 * SSTV_PIC_W;

  // Doble buffer estático para FULL SCREEN
  static uint16_t rowBufA[SSTV_IMG_W];
  static uint16_t rowBufB[SSTV_IMG_W];
  static bool useA = true;
  uint16_t *rowBuf = useA ? rowBufA : rowBufB;
  useA = !useA;

  for (int dx = 0; dx < SSTV_IMG_W; dx++) {
    const int x0 = sstvFullVwX0[dx];
    const int x1 = (x0 + 1 < SSTV_PIC_W) ? x0 + 1 : x0;
    const int wx = sstvFullVwWx[dx];
    const uint16_t top = sstvLerp565(sstvPal[r0[x0]], sstvPal[r0[x1]], wx);
    const uint16_t bot = sstvLerp565(sstvPal[r1[x0]], sstvPal[r1[x1]], wx);
    const uint16_t c   = sstvLerp565(top, bot, wy);
    rowBuf[dx] = (c >> 8) | (c << 8);
  }
  tft.pushImage(0, dy, SSTV_IMG_W, 1, rowBuf);
}


// Writes a short text with a given colour and size on the SSTV screen.
void sstvText(const char *txt, int px, int py, int w, uint16_t fg, uint8_t size) {
  tft.setTextSize(size);
  tft.setTextColor(fg, TFT_BLACK);
  tft.setTextDatum(TL_DATUM);
  tft.setTextPadding(w);
  tft.drawString(txt, px, py);
  tft.setTextPadding(0);
}

void sstvHud() {
  const sstv::SstvStatus st = sstvDec.status();
  char buf[32];

  if (st.finished)           snprintf(buf, sizeof(buf), "%s  COMPLETA", sstvDec.modeName());
  else if (st.stage == 3)    snprintf(buf, sizeof(buf), "%s %u/%u", sstvDec.modeName(), st.line, st.lines);
  else if (st.stage == 2)    snprintf(buf, sizeof(buf), "Cabecera VIS...");
  else if (st.stage == 1)    snprintf(buf, sizeof(buf), "Escuchando...");
  else                       snprintf(buf, sizeof(buf), "Parado");
  sstvText(buf, 2, SSTV_STATUS_Y, SSTV_PIC_W, TFT_YELLOW, 2);

  sstvText("SSTV", 230, 2, 90, TFT_CYAN, 2);
  sstvText("GPIO32", 230, 28, 90, TFT_LIGHTGREY, 1);

  snprintf(buf, sizeof(buf), "Tono %u Hz", st.freqHz);
  sstvText(buf, 230, 44, 90, TFT_LIGHTGREY, 1);

  uint16_t lv = st.peak > 1000 ? 1000 : st.peak;
  int w = (lv * 86) / 1000;
  tft.fillRect(230, 60, 88, 8, TFT_DARKGREY);
  if (w > 0) tft.fillRect(230, 60, w, 8, st.peak > 1800 ? TFT_RED : TFT_GREEN);
  sstvText("nivel", 230, 70, 90, TFT_LIGHTGREY, 1);

  if (st.peak > 1800)
    sstvText("SATURADO", 230, 86, 90, TFT_RED, 1);
  else if (!st.hasAudio)
    sstvText("SIN AUDIO", 230, 86, 90, TFT_RED, 1);
  else
    sstvText("", 230, 86, 90, TFT_RED, 1);
}

// Flat rounded button used by the decoder screens.
static void uiDrawBtn(int x, int y, int w, int h, const char *label,
                      bool active, uint16_t colActive) {
  const uint16_t bg = active ? colActive : C_PANEL;
  tft.fillRoundRect(x, y, w - 2, h, 3, bg);
  tft.drawRoundRect(x, y, w - 2, h, 3, active ? colActive : C_GRID);
  tft.setTextColor(active ? TFT_BLACK : C_WHITE, bg);
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextDatum(MC_DATUM);
  tft.drawString(label, x + (w - 2) / 2, y + h / 2 + 1);
}

// Plain label cell (no button) used by the decoder screens.
static void uiDrawLabelCell(int x, int y, int w, int h, const char *label) {
  tft.fillRect(x, y, w, h, C_BG);
  tft.setTextColor(C_GREY, C_BG);
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextDatum(MC_DATUM);
  tft.drawString(label, x + (w - 2) / 2, y + h / 2 + 1);
}

// Shift in Hz of the selected RTTY shift preset.
static inline float rttyShiftHz() { return (float)rtty::kShiftTable[rttyShiftIdx]; }

// Frequency -> spectrum x coordinate.
static float rttySpecXofF(float f) {
  return (f - 300.0f) * (float)(RTTY_SPEC_W - 1) / 2700.0f;
}
// Spectrum x coordinate -> frequency.
static float rttyFofScreenX(int x) {
  return 300.0f + (float)(x - RTTY_SPEC_X) * 2700.0f / (float)(RTTY_SPEC_W - 1);
}

// Keeps the low tone inside the valid range for the current shift.
static void rttyClampLow() {
  const float lo = 330.0f, hi = 2970.0f - rttyShiftHz();
  if (rttyLowHz < lo) rttyLowHz = lo;
  if (rttyLowHz > hi) rttyLowHz = hi;
}
// Sends the current tones to the demodulator.
static void rttyApplyTones() {
  rttyClampLow();
  rttyDemod.setTones(rttyLowHz, rttyLowHz + rttyShiftHz(), rttyReverse);
}

// ---------------- Remote control over the serial port (PC web page) ----------------
// Protocol: ASCII lines ending in '\n' at the same baud rate as Serial (115200).
// Every line the radio sends that belongs to the protocol starts with '@'; the other debug lines of the sketch are ignored by the page.
//  PC -> radio : HELLO | GET | STREAM <0|1> | FREQ <kHz> | BAND <name> | MODE <AM|LSB|USB|CW> | VOL <0-63> | MUTE <0|1>
//                | STEP <id> | BW <id> | AGC <0|1> | RDS <0|1> | DEC <RTTY|CW|SSTV|WEFAX|OFF> | PITCH <Hz> | RTTYLOW <Hz> | SSTVRESET | SSTVMODE | WFX <AUTO|LPM|IOC|START|STOP|CLR|PHASE x|WRAP dx>
//  radio -> PC : @HELLO ..., @OK <cmd>, @ERR <reason>, @S key=value ... (status), @TXT <R|C> <escaped text>, @CLR <R|C>, @DEC <RTTY|CW|SSTV|WEFAX|OFF>,
//                @RDS <N|M|T|X> <text> (N = station name, M = radio text, T = clock, X = clear everything)
// FM frequencies are given in kHz as well (98.5 MHz = 98500). In SSB the kHz value may carry decimals (FREQ 7074.25, 10 Hz resolution).
// STEP and BW use the same ids as the menu buttons in key.h; in SSB, STEP takes the tuning step in Hz (1000, 100 or 10).
// WiFi (saved in the ESP32 flash): WIFI | WIFI OPEN | WIFI CLOSE | WIFI SCAN | WIFI SET <ssid> [<pass>] | WIFI CONNECT | WIFI DISCONNECT
//   | WIFI AUTO <0|1> | WIFI FORGET (SSID and password are percent-encoded); answers: @WIFI key=value ... and @WIFISCAN <rssi> <secured> <ssid>.
//   The WiFi operations run through the WiFi screen of the radio; see the WiFi section below.
// The status field "hz" is the exact frequency in Hz (the same value the radio shows with two decimals in SSB).
#define REMOTE_LINE_MAX 330
char remoteLine[REMOTE_LINE_MAX];
uint8_t remoteLen = 0;
bool remoteStream = false;
uint32_t remoteStatusMs = 0;
uint8_t remoteDecoder = 0;
bool remoteDecoderExit = false;
uint8_t remoteDecoderReq = 0;
volatile bool remoteSstvResetReq = false;
volatile bool remoteSstvModeReq = false;
volatile int  remoteWfxActionReq = -1;
volatile int  remoteWfxPhaseReq = -1;
volatile int  remoteWfxWrapReq = 0;
char remoteTxt[80];
uint8_t remoteTxtLen = 0;
char remoteTxtKind = 'R';
uint32_t remoteTxtMs = 0;
bool remoteCrSeen = false;
uint32_t remoteCwMs = 0;
char remotePending[REMOTE_LINE_MAX];
String remoteCwPrev = "";

// Sends one RDS item to the PC as UTF-8. kind: 'N' station name, 'M' radio text, 'T' clock, 'X' clear everything.
// The accented letters of the RDS character set (EBU Latin) are converted; anything else outside ASCII is dropped.
static const char *const remoteRdsLow[32] = {"\xc3\xa1", "\xc3\xa0", "\xc3\xa9", "\xc3\xa8", "\xc3\xad", "\xc3\xac", "\xc3\xb3", "\xc3\xb2", "\xc3\xba", "\xc3\xb9", "\xc3\x91", "\xc3\x87", "\xc5\x9e", "\xc3\x9f", "\xc2\xa1", "\xc4\xb2", "\xc3\xa2", "\xc3\xa4", "\xc3\xaa", "\xc3\xab", "\xc3\xae", "\xc3\xaf", "\xc3\xb4", "\xc3\xb6", "\xc3\xbb", "\xc3\xbc", "\xc3\xb1", "\xc3\xa7", "\xc5\x9f", "\xc4\x9f", "\xc4\xb1", "\xc4\xb3"};
static const char *const remoteRdsUp[32] = {"\xc3\x81", "\xc3\x80", "\xc3\x89", "\xc3\x88", "\xc3\x8d", "\xc3\x8c", "\xc3\x93", "\xc3\x92", "\xc3\x9a", "\xc3\x99", "\xc5\x98", "\xc4\x8c", "\xc5\xa0", "\xc5\xbd", "\xc3\x90", "\xc4\xbf", "\xc3\x82", "\xc3\x84", "\xc3\x8a", "\xc3\x8b", "\xc3\x8e", "\xc3\x8f", "\xc3\x94", "\xc3\x96", "\xc3\x9b", "\xc3\x9c", "\xc5\x99", "\xc4\x8d", "\xc5\xa1", "\xc5\xbe", "\xc4\x91", "\xc5\x80"};
void remoteRdsSend(char kind, const char *raw) {
  String line = "@RDS ";
  line += kind;
  line += ' ';
  if (raw != NULL) {
    int n = 0;
    while (n < 64 && raw[n] != 0 && (uint8_t)raw[n] != 13) n++;
    while (n > 0 && raw[n - 1] == ' ') n--;
    for (int i = 0; i < n; i++) {
      const uint8_t c = (uint8_t)raw[i];
      if (c == '\\') line += "\\\\";
      else if (c >= 32 && c < 127) line += (char)c;
      else if (c >= 0x80 && c <= 0x9F) line += remoteRdsLow[c - 0x80];
      else if (c >= 0xC0 && c <= 0xDF) line += remoteRdsUp[c - 0xC0];
    }
  }
  line += '\n';
  Serial.print(line);
  wsBroadcast(line);
}

// Case-insensitive comparison of two C strings.
bool remoteEq(const char *a, const char *b) {
  while (*a && *b) {
    if (toupper((unsigned char)*a) != toupper((unsigned char)*b)) return false;
    a++;
    b++;
  }
  return *a == *b;
}

// Versión bloqueante (solo para la tarea TX de SSTV, que no debe perder líneas)
static void wsBroadcastBlocking(const String &line, TickType_t maxWait) {
  if (!wsMutex) return;
  if (xSemaphoreTakeRecursive(wsMutex, maxWait) == pdTRUE) {
    if (wsServer.connectedClients() > 0) {
      wsServer.broadcastTXT((uint8_t*)line.c_str(), line.length());
    }
    xSemaphoreGiveRecursive(wsMutex);
  }
}

// Versión no bloqueante (main loop: si el mutex está ocupado, se descarta el mensaje).
// Así el decodificador SSTV nunca se queda esperando al WebSocket.
static void wsBroadcast(const String &line) {
  if (!wsMutex) return;
  if (xSemaphoreTakeRecursive(wsMutex, 0) == pdTRUE) {
    if (wsServer.connectedClients() > 0) {
      wsServer.broadcastTXT((uint8_t*)line.c_str(), line.length());
    }
    xSemaphoreGiveRecursive(wsMutex);
  }
}

// Non-blocking fixed-buffer WebSocket send used by the WeFax row mirror.
static bool wsBroadcastRaw(const char *data, size_t len, TickType_t waitTicks = 0) {
  if (!data || !len || !wsMutex) return false;
  if (xSemaphoreTakeRecursive(wsMutex, waitTicks) != pdTRUE) return false;
  const bool connected = (wsServer.connectedClients() > 0);
  if (connected) wsServer.broadcastTXT((uint8_t*)data, len);
  xSemaphoreGiveRecursive(wsMutex);
  return connected;
}

// Sends one protocol line: "@KIND text" — a Serial AND a todos los clientes WebSocket.
// Sends one protocol line: "@KIND text" — a Serial AND a todos los clientes WebSocket.
// Las respuestas a comandos NO se pueden perder: usan la versión bloqueante.
void remoteReply(const char *kind, const char *text) {
  String line = "@";
  line += kind;
  if (text != NULL && *text) {
    line += ' ';
    line += text;
  }
  line += '\n';
  Serial.print(line);
  wsBroadcastBlocking(line, pdMS_TO_TICKS(50));
}

// True when the radio cannot accept tuning commands: a pop-up, scan, retro, memory, setup or preset mode is open.
bool remoteBusy() {
  return !(FirstLayer or ThirdLayer or ForthLayer) or SecondLayer or PRESbut or SCANbut or RETRObut or MEMObut or SETUPbut or wifiScreen;
}

// Repaints the main page that is currently shown.
void remoteRedraw() {
  if (FirstLayer) DrawFila();
  else if (ThirdLayer) DrawThla();
  else if (ForthLayer) DrawForth();
}

// Name of the current modulation (CW is USB plus the 700 Hz shift in this sketch).
const char *remoteModeName() {
  static const char *names[] = {"FM", "LSB", "USB", "AM", "CW"};
  if (currentMode == FM) return "FM";
  if (CWShift) return "CW";
  return (currentMode <= 4) ? names[currentMode] : "?";
}

// Sends the status line: frequency (kHz and exact Hz), mode, band, volume, mute, signal, step, bandwidth, AGC, BFO, RDS, decoder, busy flag.
void remoteSendStatus() {
  char b[260];
  const long f = si4735.getFrequency();
  const bool ssb = (currentMode == LSB || currentMode == USB || currentMode == CW);
  const long khz = (currentMode == FM) ? (f * 10) : f;
  long hz = khz * 1000L;
  if (ssb) hz = (f * 1000L) - band[bandIdx].lastBFO + (CWShift ? 700L : 0L);
  const int bw = (currentMode == AM) ? bwIdxAM : ((currentMode == FM) ? bwIdxFM : bwIdxSSB);
  const int sp = ssb ? (int)freqstep : (int)band[bandIdx].currentStep;
  const int st = (currentMode == FM && si4735.getCurrentPilot()) ? 1 : 0;
  const int rdsRun = (RDS && (PRESbut || RDSalways) && currentMode == FM) ? 1 : 0;
  int n = snprintf(b, sizeof(b), "f=%ld hz=%ld m=%s b=%s bi=%d v=%d mu=%d r=%d s=%d st=%d sp=%d bw=%d agc=%d bfo=%d rds=%d rdsr=%d dec=%d busy=%d wifim=%d",
                   khz, hz, remoteModeName(), band[bandIdx].bandName, (int)bandIdx, (int)currentVOL, Mutestat ? 1 : 0,
                   (int)NewRSSI, (int)NewSNR, st, sp, bw, (int)AGCgain,
                   (int)(currentBFO + currentBFOmanu), RDS ? 1 : 0, rdsRun, (int)remoteDecoder, remoteBusy() ? 1 : 0, wifiScreen ? 1 : 0);
  if (remoteDecoder == 1 && n > 0 && n < (int)sizeof(b)) snprintf(b + n, sizeof(b) - n, " low=%d", (int)rttyLowHz);
  if (remoteDecoder == 2 && n > 0 && n < (int)sizeof(b)) snprintf(b + n, sizeof(b) - n, " pitch=%u wpm=%u", (unsigned)cwDec.pitch(), (unsigned)cwDec.wpm());
  remoteReply("S", b);
}

// Sends the status every 500 ms while streaming is enabled (STREAM 1).
void remoteStatusTick() {
  remoteWifiTick();
  if (!remoteStream) return;
  const uint32_t now = millis();
  if (now - remoteStatusMs < 500) return;
  remoteStatusMs = now;
  remoteSendStatus();
}

// ---------------- WiFi: saved network, automatic connection and configuration over the serial port ----------------
// The SSID and the password are kept in the flash (NVS, namespace "wifi"), so they survive a restart. At boot the radio reconnects to the
// saved network unless the automatic connection was switched off (WIFI AUTO 0, WIFI DISCONNECT or the DESCONECTAR button of the touch screen).
// A network is saved when a connection to it succeeds. The password is never sent to the PC.
// The WiFi operations ordered from the PC (scan, connect...) do NOT run on their own: they open the WiFi screen of the radio (the one of the
// WIFI button of the DECODERS page) and are carried out by its state machine, exactly as if they were done on the touch screen. While that
// screen is open the radio is busy: every radio command answers "busy" and the web page blocks its controls. WIFI CLOSE (or the VOLVER button
// of the radio) leaves the screen. The SSID and the password travel percent-encoded, for example "My%20Net".
//   WIFI | WIFI GET            status: @WIFI st=<connected|connecting|disconnected|failed> auto= saved= rssi= ip= ssid= savedssid= fail= menu= ui=
//   WIFI OPEN / WIFI CLOSE     opens / closes the WiFi screen of the radio
//   WIFI SCAN                  opens the screen and searches: @WIFISCAN <rssi> <1 if secured> <ssid> ... then @WIFISCAN END <count>
//   WIFI SET <ssid> [<pass>]   opens the screen and connects to a network (it is saved if the connection works)
//   WIFI CONNECT               opens the screen and connects to the saved network (and enables the automatic connection)
//   WIFI DISCONNECT            disconnects and disables the automatic connection (the network stays saved)
//   WIFI AUTO <0|1>            enables / disables the automatic connection at boot
//   WIFI FORGET                erases the saved network (and disconnects)
#define WIFI_NS                    "wifi"
#define WIFI_TRY_TIMEOUT_MS        25000UL
#define WIFI_RETRY_BASE_MS         3000UL
#define WIFI_RETRY_MAX_MS          30000UL
#define WIFI_RECONNECT_GRACE_MS    10000UL
String wifiCacheSsid = "";
bool wifiCacheAuto = true;
bool wifiCacheLoaded = false;
bool remoteWifiTrying = false;
uint32_t remoteWifiTryMs = 0;
uint8_t remoteWifiFail = 0;
uint8_t remoteWifiRetryCount = 0;
bool remoteWifiRetryPending = false;
uint32_t remoteWifiRetryAt = 0;
bool remoteWifiLinkWasUp = false;
bool remoteWifiScanWanted = false;
uint32_t remoteWifiSigMs = 0;
String remoteWifiSigLast = "";

// Loads the saved SSID and the automatic-connection flag from the flash (once).
void wifiCacheLoad() {
  if (wifiCacheLoaded) return;
  wifiPrefs.begin(WIFI_NS, false);
  wifiCacheSsid = wifiPrefs.getString("ssid", "");
  wifiCacheAuto = wifiPrefs.getBool("auto", true);
  wifiPrefs.end();
  wifiCacheLoaded = true;
}

// Password of the saved network (read from the flash only when it is needed).
String wifiSavedPass() {
  wifiPrefs.begin(WIFI_NS, false);
  String p = wifiPrefs.getString("pass", "");
  wifiPrefs.end();
  return p;
}

// Saves the network and enables the automatic connection.
void wifiCredSave(const String &ssid, const String &pass) {
  wifiPrefs.begin(WIFI_NS, false);
  wifiPrefs.putString("ssid", ssid);
  wifiPrefs.putString("pass", pass);
  wifiPrefs.putBool("auto", true);
  wifiPrefs.end();
  wifiCacheSsid = ssid;
  wifiCacheAuto = true;
  wifiCacheLoaded = true;
  remoteWifiRetryCount = 0;
  remoteWifiRetryPending = false;
}

// Enables or disables the automatic connection at boot (the saved network is kept).
void wifiAutoSet(bool on) {
  wifiCacheLoad();
  wifiPrefs.begin(WIFI_NS, false);
  wifiPrefs.putBool("auto", on);
  wifiPrefs.end();
  wifiCacheAuto = on;
  if (!on) remoteWifiRetryPending = false;
}

// Erases the saved network.
void wifiCredForget() {
  wifiPrefs.begin(WIFI_NS, false);
  wifiPrefs.clear();
  wifiPrefs.end();
  wifiCacheSsid = "";
  wifiCacheAuto = true;
  wifiCacheLoaded = true;
  remoteWifiTrying = false;
  remoteWifiRetryPending = false;
  remoteWifiRetryCount = 0;
}

// Percent-encodes a text so that SSIDs with spaces or accents fit in one word of the protocol.
String remoteUrlEncode(const String &s) {
  String o;
  char b[4];
  for (unsigned int i = 0; i < s.length(); i++) {
    const uint8_t c = (uint8_t)s.charAt(i);
    if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '-' || c == '_' || c == '.' || c == '~') o += (char)c;
    else {
      snprintf(b, sizeof(b), "%%%02X", c);
      o += b;
    }
  }
  return o;
}

// Reverses remoteUrlEncode().
String remoteUrlDecode(const char *s) {
  String o;
  for (; *s; s++) {
    if (*s == '%' && isxdigit((unsigned char)s[1]) && isxdigit((unsigned char)s[2])) {
      const char h[3] = { s[1], s[2], 0 };
      o += (char)strtol(h, NULL, 16);
      s += 2;
    } else o += *s;
  }
  return o;
}

// True only after the station has both associated and received a usable IP address.
static bool wifiHasIp() {
  if (WiFi.status() != WL_CONNECTED) return false;
  const IPAddress ip = WiFi.localIP();
  return ip[0] || ip[1] || ip[2] || ip[3];
}

// Starts a fresh non-blocking attempt with the credentials kept in NVS.
static void wifiStartSavedConnection() {
  wifiCacheLoad();
  if (!wifiCacheAuto || !wifiCacheSsid.length()) return;

  const String pass = wifiSavedPass();
  WiFi.setAutoReconnect(true);
  const wl_status_t beginStatus = WiFi.begin(wifiCacheSsid.c_str(), pass.c_str());
  remoteWifiTrying = true;
  remoteWifiTryMs = millis();
  remoteWifiRetryPending = false;
  remoteWifiFail = 0;
  Serial.printf("[wifi] Intentando conectar con '%s' (begin=%d)\n",
                wifiCacheSsid.c_str(), (int)beginStatus);
}

// Schedules another attempt with exponential backoff; the retry continues until connected or AUTO is disabled.
static void wifiScheduleAutoRetry(uint32_t now, uint8_t failCode) {
  wifiCacheLoad();
  remoteWifiTrying = false;
  remoteWifiFail = failCode;

  if (!wifiCacheAuto || !wifiCacheSsid.length() || wifiScreen) {
    remoteWifiRetryPending = false;
    return;
  }

  if (WiFi.status() != WL_CONNECTED) WiFi.disconnect(false, false);
  if (remoteWifiRetryCount < 5) ++remoteWifiRetryCount;

  uint32_t waitMs = WIFI_RETRY_BASE_MS;
  for (uint8_t i = 1; i < remoteWifiRetryCount; ++i) {
    waitMs = (waitMs >= WIFI_RETRY_MAX_MS / 2) ? WIFI_RETRY_MAX_MS : waitMs * 2;
  }
  if (waitMs > WIFI_RETRY_MAX_MS) waitMs = WIFI_RETRY_MAX_MS;

  remoteWifiRetryAt = now + waitMs;
  remoteWifiRetryPending = true;
  Serial.printf("[wifi] Fallo (%u). Nuevo intento en %lu ms (reintento %u).\n",
                (unsigned)failCode, (unsigned long)waitMs, (unsigned)remoteWifiRetryCount);
}

// Called once at the end of setup(): start the first attempt; remoteWifiTick() manages retries.
void wifiAutoConnectAtBoot() {
  wifiCacheLoad();
  remoteWifiRetryCount = 0;
  remoteWifiRetryPending = false;
  if (wifiCacheAuto && wifiCacheSsid.length()) wifiStartSavedConnection();
}

const char *remoteWifiStateName() {
  if (wifiHasIp()) return "connected";
  if (remoteWifiTrying || remoteWifiRetryPending || (wifiScreen && wifiUiPage == WIFI_UI_CONNECTING)) return "connecting";
  if (remoteWifiFail) return "failed";
  return "disconnected";
}

// Text of the @WIFI line (the signal level is left out when it is only used to detect changes).
String remoteWifiStatusText(bool withRssi) {
  wifiCacheLoad();
  static const char *const failNames[4] = { "none", "notfound", "rejected", "timeout" };
  static const char *const uiNames[5] = { "scan", "list", "password", "connecting", "connected" };
  const bool up = wifiHasIp();
  const String ssid = up ? WiFi.SSID() : ((wifiScreen && wifiUiPage == WIFI_UI_CONNECTING) ? wifiSelectedSSID : String(""));
  String t = "st=";
  t += remoteWifiStateName();
  t += " auto=";
  t += wifiCacheAuto ? "1" : "0";
  t += " saved=";
  t += wifiCacheSsid.length() ? "1" : "0";
  if (withRssi) {
    t += " rssi=";
    t += String(up ? (int)WiFi.RSSI() : 0);
  }
  t += " ip=";
  t += up ? WiFi.localIP().toString() : String("0.0.0.0");
  t += " ssid=";
  t += remoteUrlEncode(ssid);
  t += " savedssid=";
  t += remoteUrlEncode(wifiCacheSsid);
  t += " fail=";
  t += failNames[remoteWifiFail < 4 ? remoteWifiFail : 0];
  t += " menu=";
  t += wifiScreen ? "1" : "0";
  t += " ui=";
  t += wifiScreen ? uiNames[(int)wifiUiPage < 5 ? (int)wifiUiPage : 0] : "none";
  return t;
}

void remoteWifiSendStatus() {
  const String t = remoteWifiStatusText(true);
  remoteReply("WIFI", t.c_str());
}

// Called by wifiTick() when the scan of the WiFi screen has finished, if the PC asked for it: sends the networks (strongest first,
// one entry per SSID, hidden networks left out).
void remoteWifiReportScan() {
  if (!remoteWifiScanWanted) return;
  remoteWifiScanWanted = false;
  int idx[24];
  int count = 0;
  for (int i = 0; i < wifiNetworkCount && i < 24; i++) {
    if (!wifiNetworks[i].length()) continue;
    int dup = -1;
    for (int k = 0; k < count; k++) if (wifiNetworks[idx[k]] == wifiNetworks[i]) { dup = k; break; }
    if (dup >= 0) {
      if (wifiNetworkRSSI[i] > wifiNetworkRSSI[idx[dup]]) idx[dup] = i;
    } else idx[count++] = i;
  }
  for (int a = 1; a < count; a++) {
    const int v = idx[a];
    int b = a - 1;
    while (b >= 0 && wifiNetworkRSSI[idx[b]] < wifiNetworkRSSI[v]) { idx[b + 1] = idx[b]; b--; }
    idx[b + 1] = v;
  }
  for (int k = 0; k < count; k++) {
    String line = String(wifiNetworkRSSI[idx[k]]);
    line += wifiNetworkSecure[idx[k]] ? " 1 " : " 0 ";
    line += remoteUrlEncode(wifiNetworks[idx[k]]);
    remoteReply("WIFISCAN", line.c_str());
  }
  String end = "END ";
  end += String(count);
  remoteReply("WIFISCAN", end.c_str());
}

// Called by wifiTick() when the scan of the WiFi screen failed.
void remoteWifiScanFailed() {
  if (!remoteWifiScanWanted) return;
  remoteWifiScanWanted = false;
  remoteReply("WIFISCAN", "FAIL");
}

// True when the WiFi screen is open or can be opened right now (radio on a main page, no decoder open).
bool remoteWifiCanOpen() {
  return wifiScreen || (!remoteDecoder && !remoteBusy());
}

// Opens the WiFi screen of the radio (the same screen as the WIFI button of the DECODERS page).
void remoteWifiOpenScreen() {
  if (!wifiScreen) wifiEnterScreen();
}

// Leaves the WiFi screen like its VOLVER button does.
void remoteWifiCloseScreen() {
  remoteWifiScanWanted = false;
  wifiScreen = false;
  SecondLayer = false;
  DrawFila();
}
// ---------------- Servidor web por WiFi ----------------
// Cuando hay conexión WiFi se arranca un WebServer (HTTP, puerto 80) que sirve
// la página recortada, y un WebSocketsServer (puerto 81) que acepta el mismo
// protocolo de texto que el control remoto por Serial. Los comandos pasan por
// remoteDispatchLine() para evitar cambios de pantalla desde el callback WebSocket.
// Routes Serial and WebSocket commands through the same main-loop policy.
// While the saver owns the TFT, state-changing commands are deferred until it exits.
static void remoteDispatchLine(char *line) {
  if (!line || !*line) return;
  const bool query = remoteIsQuery(line);
  if (remoteInSaver && !query) {
    const size_t used = remoteHasPending ? strlen(remotePending) : 0;
    const size_t add = strlen(line);
    const size_t separator = remoteHasPending ? 1 : 0;
    if (used + separator + add < sizeof(remotePending)) {
      if (separator) remotePending[used] = '\n';
      memcpy(remotePending + used + separator, line, add + 1);
      remoteHasPending = true;
    }
    remoteWake = true;
    return;
  }

  remoteExecute(line);
  // Only interrupt the saver wait when a state-changing command arrives
  // while the saver is active. Outside the saver, loop() is already running
  // and setting remoteWake would prevent the idle timer from expiring.
  if (remoteInSaver && !query) remoteWake = true;
}

void onWsEvent(uint8_t num, WStype_t type, uint8_t *payload, size_t len) {
  switch (type) {
    case WStype_CONNECTED: {
      IPAddress ip = wsServer.remoteIP(num);
      Serial.printf("[ws] cliente %u desde %s\n", num, ip.toString().c_str());
      remoteSendStatus();        // manda el estado actual al vuelo
      if (remoteDecoder == 4 && wfxImg) {
        wsWefaxInfoPending = true;
        wsWefaxNeedFullSync = (wfxMaxRow >= 0);
      }
      break;
    }
    case WStype_DISCONNECTED:
      Serial.printf("[ws] cliente %u desconectado\n", num);
      break;
    case WStype_TEXT: {
      // El navegador manda una línea por frame; por seguridad troceamos por '\n'.
      char *p = (char*)payload;
      char *nl;
      while ((nl = strchr(p, '\n')) != nullptr) {
        *nl = 0;
        if (*p) remoteDispatchLine(p);
        p = nl + 1;
      }
      if (*p) remoteDispatchLine(p);
      break;
    }
    default: break;
  }
}
// Stops mDNS cleanly when the station loses its IP address or changes networks.
static void webMdnsStop() {
  if (webMdnsStarted) {
    MDNS.end();
    webMdnsStarted = false;
    webMdnsBoundIP = IPAddress(0, 0, 0, 0);
    Serial.println("[mdns] responder detenido");
  }
  webMdnsRetryAt = millis() + 1000UL;
}

// Starts (or restarts) the ATS25 local hostname. Failed starts are retried periodically.
static void webMdnsTick() {
  if (!wifiHasIp()) {
    if (webMdnsStarted) webMdnsStop();
    return;
  }

  const IPAddress currentIP = WiFi.localIP();
  if (webMdnsStarted && webMdnsBoundIP != currentIP) webMdnsStop();
  if (webMdnsStarted) return;
  if ((int32_t)(millis() - webMdnsRetryAt) < 0) return;

  // ESPmDNS on Arduino-ESP32 2.0.17 can leave mdns_init() allocated when
  // hostname setup fails. Always release a failed/partial start before retrying.
  if (!MDNS.begin("ats25")) {
    MDNS.end();
    webMdnsStarted = false;
    webMdnsBoundIP = IPAddress(0, 0, 0, 0);
    webMdnsRetryAt = millis() + 5000UL;
    Serial.println("[mdns] No se pudo iniciar ats25.local; estado liberado, reintento en 5 s");
    return;
  }

  // The host record resolves ats25.local; service records aid network discovery.
  MDNS.setInstanceName("ATS25 Radio");
  const bool httpServiceOK = MDNS.addService("http", "tcp", 80);
  MDNS.enableWorkstation();

  webMdnsStarted = true;
  webMdnsBoundIP = currentIP;
  if (!httpServiceOK) {
    Serial.println("[mdns] Aviso: no se pudo anunciar _http._tcp (el nombre ats25.local sigue activo)");
  }
  Serial.printf("[mdns] activo: ats25.local -> %s; HTTP %s; mDNS UDP 5353\n",
                currentIP.toString().c_str(), httpServiceOK ? "anunciado" : "no anunciado");
}

void setupWebServer() {
  httpServer.on("/", HTTP_GET, []() {
    httpServer.send_P(200, "text/html", INDEX_HTML);
  });
  httpServer.onNotFound([]() {
    httpServer.send(404, "text/plain", "Not found");
  });
  httpServer.begin();

  wsServer.begin();
  wsServer.onEvent(onWsEvent);
  wsServer.enableHeartbeat(15000, 3000, 2);

  Serial.printf("[web] servidor HTTP en http://%s/  (WS en ws://%s:81/)\n",
                WiFi.localIP().toString().c_str(), WiFi.localIP().toString().c_str());
}

// Bombea los dos servidores web. Debe llamarse con frecuencia; se hace desde
// remotePoll() (que ya se llama en el bucle principal, en los bucles de espera
// y en los decodificadores) y desde la rama de wifiScreen en loop().
void webTick() {
  if (!webServerStarted) return;
  httpServer.handleClient();
  if (wsMutex && xSemaphoreTakeRecursive(wsMutex, 0) == pdTRUE) {
    wsServer.loop();
    xSemaphoreGiveRecursive(wsMutex);
  }
}

// Maintains the station connection, retries failed boot connections, and restores mDNS after link changes.
void remoteWifiTick() {
  const uint32_t now = millis();
  wifiCacheLoad();

  const bool linkUp = wifiHasIp();
  if (linkUp) {
    if (!remoteWifiLinkWasUp) {
      Serial.printf("[wifi] Conectado a '%s', IP %s\n",
                    WiFi.SSID().c_str(), WiFi.localIP().toString().c_str());
      remoteWifiLinkWasUp = true;
    }

    remoteWifiTrying = false;
    remoteWifiRetryPending = false;
    remoteWifiRetryCount = 0;
    remoteWifiFail = 0;

    // Start the HTTP/WebSocket listeners once; mDNS is checked on every tick so it can recover independently.
    if (!webServerStarted) {
      webServerStarted = true;
      setupWebServer();
    }
    webMdnsTick();
  } else {
    webMdnsTick();

    if (remoteWifiLinkWasUp) {
      remoteWifiLinkWasUp = false;
      remoteWifiTrying = false;
      if (wifiCacheAuto && wifiCacheSsid.length()) {
        remoteWifiRetryPending = true;
        remoteWifiRetryAt = now + WIFI_RECONNECT_GRACE_MS;
        Serial.println("[wifi] Se perdio la conexion; esperando para reconectar...");
      }
    }

    if (remoteWifiTrying && !wifiScreen && (now - remoteWifiTryMs) >= WIFI_TRY_TIMEOUT_MS) {
      const wl_status_t st = WiFi.status();
      const uint8_t failCode = (st == WL_NO_SSID_AVAIL) ? 1 :
                               (st == WL_CONNECT_FAILED) ? 2 : 3;
      wifiScheduleAutoRetry(now, failCode);
    }

    // If the user opens/closes the WiFi menu while offline, resume automatic connection afterwards.
    if (!wifiScreen && wifiCacheAuto && wifiCacheSsid.length() &&
        !remoteWifiTrying && !remoteWifiRetryPending) {
      remoteWifiRetryPending = true;
      remoteWifiRetryAt = now + WIFI_RECONNECT_GRACE_MS;
    }

    if (!wifiScreen && remoteWifiRetryPending &&
        (int32_t)(now - remoteWifiRetryAt) >= 0) {
      wifiStartSavedConnection();
    }
  }

  if (now - remoteWifiSigMs >= 1000) {
    remoteWifiSigMs = now;
    const String sig = remoteWifiStatusText(false);
    if (sig != remoteWifiSigLast) {
      remoteWifiSigLast = sig;
      if (remoteStream) remoteWifiSendStatus();
    }
  }
}

// Selects a band exactly like the BAND list of the touch screen does (preferred mode and BFO of the band are restored).
void remoteSelectBand(int n) {
  if (CWShift == true) {
    currentBFO = currentBFO - 700;
    band[bandIdx].lastBFO = currentBFO;
    CWShift = false;
  }
#ifdef IhaveCrystal
  band[bandIdx].lastmanuBFO = currentBFOmanu;
#endif
  bandIdx = n;
  if (bandIdx == 0 and currentAGCgain > 26) currentAGCgain = previousAGCgain = 26;
  si4735.setAM();
  delay(50);
  currentBFO = band[bandIdx].lastBFO;
  freqDec = currentBFO;
  currentMode = band[bandIdx].prefmod;
#ifdef IhaveCrystal
  currentBFOmanu = band[bandIdx].lastmanuBFO;
#endif
  ssbLoaded = false;
  BandSet();
}

// Changes the modulation exactly like the MODULATION list of the touch screen does.
void remoteSelectMode(int n) {
  currentMode = n;
  if ((CWShift == true) and (previousMode == USB)) {
    currentBFO = currentBFO - 700;
    band[bandIdx].lastBFO = currentBFO;
    freqDec = currentBFO;
    CWShift = false;
  }
  if ((currentMode != previousMode) and (currentMode == CW) and (CWShift == false)) {
    currentMode = USB;
    CWShift = true;
    currentBFO = currentBFO + 700;
    band[bandIdx].lastBFO = currentBFO;
    freqDec = currentBFO;
  }
  previousMode = currentMode;
  band[bandIdx].prefmod = currentMode;
  BandSet();
}

// Executes one command line received from the PC.
void remoteExecute(char *line) {
  char *cmd = line;
  while (*cmd == ' ') cmd++;
  char *arg = cmd;
  while (*arg && *arg != ' ') arg++;
  if (*arg) {
    *arg = 0;
    arg++;
    while (*arg == ' ') arg++;
  }
  const long val = atol(arg);

  if (remoteEq(cmd, "HELLO")) {
    remoteReply("HELLO", "ATS25-SI4735 proto=1");
    return;
  }
  if (remoteEq(cmd, "GET")) {
    remoteSendStatus();
    return;
  }
  if (remoteEq(cmd, "STREAM")) {
    remoteStream = (val != 0);
    remoteReply("OK", "STREAM");
    return;
  }

  if (remoteEq(cmd, "WIFI")) {
    char *sub = arg;
    char *rest = arg;
    while (*rest && *rest != ' ') rest++;
    if (*rest) {
      *rest = 0;
      rest++;
      while (*rest == ' ') rest++;
    }
    if (!*sub || remoteEq(sub, "GET")) { remoteWifiSendStatus(); return; }
    if (remoteEq(sub, "AUTO")) {
      wifiAutoSet(atol(rest) != 0);
    } else if (remoteEq(sub, "CLOSE")) {
      if (wifiScreen) {
        if (wifiUiPage == WIFI_UI_CONNECTING) { remoteReply("ERR", "connecting"); return; }
        remoteWifiCloseScreen();
      }
    } else if (remoteEq(sub, "OPEN") || remoteEq(sub, "SCAN") || remoteEq(sub, "SET") || remoteEq(sub, "CONNECT") ||
               remoteEq(sub, "DISCONNECT") || remoteEq(sub, "FORGET")) {
      const bool leaves = remoteEq(sub, "DISCONNECT") || remoteEq(sub, "FORGET");
      const bool needsScreen = !leaves || WiFi.status() == WL_CONNECTED;
      if (remoteDecoder) { remoteReply("ERR", "decoder open"); return; }
      if (needsScreen && !remoteWifiCanOpen()) { remoteReply("ERR", "busy"); return; }
      if (wifiScreen && wifiUiPage == WIFI_UI_CONNECTING) { remoteReply("ERR", "busy"); return; }
      if (remoteEq(sub, "SET")) {
        char *passTok = rest;
        while (*passTok && *passTok != ' ') passTok++;
        if (*passTok) {
          *passTok = 0;
          passTok++;
          while (*passTok == ' ') passTok++;
        }
        const String ssid = remoteUrlDecode(rest);
        const String pass = remoteUrlDecode(passTok);
        if (!ssid.length()) { remoteReply("ERR", "arg"); return; }
        if (ssid.length() > 32 || pass.length() > 63) { remoteReply("ERR", "range"); return; }
        remoteWifiScanWanted = false;
        remoteWifiOpenScreen();
        wifiSelectedSSID = ssid;
        wifiPassword = pass;
        wifiStartConnection();
      } else if (remoteEq(sub, "CONNECT")) {
        wifiCacheLoad();
        if (!wifiCacheSsid.length()) { remoteReply("ERR", "no saved network"); return; }
        wifiAutoSet(true);
        remoteWifiScanWanted = false;
        remoteWifiOpenScreen();
        wifiSelectedSSID = wifiCacheSsid;
        wifiPassword = wifiSavedPass();
        wifiStartConnection();
      } else if (remoteEq(sub, "SCAN")) {
        remoteWifiOpenScreen();
        remoteWifiScanWanted = true;
        wifiStartScan();
      } else if (remoteEq(sub, "OPEN")) {
        remoteWifiOpenScreen();
      } else {
        if (remoteEq(sub, "FORGET")) wifiCredForget();
        else wifiAutoSet(false);
        if (needsScreen) {
          remoteWifiScanWanted = false;
          remoteWifiOpenScreen();
          wifiMessage = "Desconectado. Buscando redes...";
          wifiStartScan();
          wifiRequestDisconnect();
        }
      }
    } else { remoteReply("ERR", "arg"); return; }
    remoteReply("OK", "WIFI");
    remoteWifiSendStatus();
    return;
  }
  // While the WiFi screen is open the radio belongs to it: every other command is refused.
  if (wifiScreen) { remoteReply("ERR", "busy"); return; }

  if (remoteEq(cmd, "VOL")) {
    if (val < 0 || val > 63) { remoteReply("ERR", "range"); return; }
    currentVOL  = (int)val;
    previousVOL = currentVOL;             // evita que el loop() lo reaplique al salir de WiFi o de un menú
    si4735.setVolume(currentVOL);         // aplica al chip inmediatamente
    if (!remoteDecoder) {
      if (RETRObut) drawRetroVol();
      else FreqDispl();
    }
    remoteReply("OK", "VOL");
    return;
}
  if (remoteEq(cmd, "MUTE")) {
    Mutestat = (val != 0);
    si4735.setAudioMute(Mutestat ? audioMuteOn : audioMuteOff);
    if (FirstLayer && !remoteDecoder) drawButton(L_FIRST, B_MUTE, Mutestat ? B_JAM : B_NORMAL);
    remoteReply("OK", "MUTE");
    return;
  }

  if (remoteEq(cmd, "RDS")) {
    RDS = (val != 0);
    if (ThirdLayer && !remoteDecoder) drawButton(L_THIRD, B_RDS, RDS ? B_JAM : B_NORMAL);
    remoteReply("OK", "RDS");
    remoteSendStatus();
    return;
  }

  if (remoteEq(cmd, "DEC")) {
    if (remoteEq(arg, "OFF")) {
      if (remoteDecoder) remoteDecoderExit = true;
      remoteDecoderReq = 0;
      remoteReply("OK", "DEC");
    } else if (remoteDecoder) {
      remoteReply("ERR", "decoder open");
    } else if (remoteBusy()) {
      remoteReply("ERR", "busy");
    } else if (remoteEq(arg, "RTTY")) {
      remoteDecoderReq = 1;
      remoteReply("OK", "DEC");
    } else if (remoteEq(arg, "CW")) {
      remoteDecoderReq = 2;
      remoteReply("OK", "DEC");
    } else if (remoteEq(arg, "SSTV")) {
      remoteDecoderReq = 3;
      remoteReply("OK", "DEC");
    } else if (remoteEq(arg, "WEFAX")) {
      remoteDecoderReq = 4;
      wsWefaxActive = true;
      wsWefaxInfoPending = true;
      wsWefaxNeedFullSync = true;
      remoteReply("OK", "DEC");
    } else remoteReply("ERR", "arg");
    return;
  }
  if (remoteEq(cmd, "PITCH")) {
    if (remoteDecoder != 2) { remoteReply("ERR", "CW decoder closed"); return; }
    if (val < 300 || val > 1500) { remoteReply("ERR", "range"); return; }
    cwDec.setPitch((uint16_t)val);
    remoteReply("OK", "PITCH");
    return;
  }
  if (remoteEq(cmd, "RTTYLOW")) {
    if (remoteDecoder != 1) { remoteReply("ERR", "RTTY decoder closed"); return; }
    rttyLowHz = (float)val;
    rttyApplyTones();
    remoteReply("OK", "RTTYLOW");
    return;
  }

  if (remoteEq(cmd, "SSTVRESET")) {
    if (remoteDecoder != 3) { remoteReply("ERR", "SSTV closed"); return; }
    remoteSstvResetReq = true;
    remoteReply("OK", "SSTVRESET");
    return;
  }

  if (remoteEq(cmd, "SSTVMODE")) {
    if (remoteDecoder != 3) { remoteReply("ERR", "SSTV closed"); return; }
    remoteSstvModeReq = true;
    remoteReply("OK", "SSTVMODE");
    return;
  }

  if (remoteEq(cmd, "WFX")) {
    if (remoteDecoder != 4) { remoteReply("ERR", "WeFax closed"); return; }
    char *sub = arg;
    char *rest = arg;
    while (*rest && *rest != ' ') rest++;
    if (*rest) {
      *rest++ = 0;
      while (*rest == ' ') rest++;
    }
    if (remoteEq(sub, "AUTO")) remoteWfxActionReq = 0;
    else if (remoteEq(sub, "LPM")) remoteWfxActionReq = 1;
    else if (remoteEq(sub, "IOC")) remoteWfxActionReq = 2;
    else if (remoteEq(sub, "START") || remoteEq(sub, "STOP")) remoteWfxActionReq = 3;
    else if (remoteEq(sub, "CLR")) remoteWfxActionReq = 4;
    else if (remoteEq(sub, "PHASE")) {
      const long xcol = atol(rest);
      if (xcol < 0 || xcol >= 320) { remoteReply("ERR", "range"); return; }
      remoteWfxPhaseReq = (int)xcol;
    } else if (remoteEq(sub, "WRAP")) {
      const long dx = atol(rest);
      if (dx < -320 || dx > 320) { remoteReply("ERR", "range"); return; }
      remoteWfxWrapReq = (int)dx;
    } else { remoteReply("ERR", "arg"); return; }
    remoteReply("OK", "WFX");
    return;
  }

  if (remoteDecoder) { remoteReply("ERR", "decoder open"); return; }
  if (remoteBusy()) { remoteReply("ERR", "busy"); return; }

  // Remote station search: same seek limits, spacing and direction as the physical <<DN / >>UP buttons.
  if (remoteEq(cmd, "SEARCH")) {
    const bool seekUp = remoteEq(arg, "UP");
    if (!seekUp && !remoteEq(arg, "DOWN")) { remoteReply("ERR", "arg"); return; }
    SEEK = true;
    SEEKdispl(seekUp ? 0 : 1);
    if (currentMode != FM) {
      if (band[bandIdx].bandType == MW_BAND_TYPE || band[bandIdx].bandType == LW_BAND_TYPE) {
        if (seekAccuracy) si4735.setSeekAmSpacing(1); else si4735.setSeekAmSpacing(9);
        si4735.setSeekAmLimits(band[bandIdx].minimumFreq, band[bandIdx].maximumFreq);
      } else {
        bandIdx = 29;
        if (seekAccuracy) si4735.setSeekAmSpacing(1); else si4735.setSeekAmSpacing(5);
        si4735.setSeekAmLimits(band[bandIdx].minimumFreq, band[bandIdx].maximumFreq);
      }
    }
    si4735.seekStationProgress(SeekFreq, checkStopSeeking, seekUp ? SEEK_UP : SEEK_DOWN);
    delay(300);
    SEEK = false;
    currentFrequency = si4735.getFrequency();
    band[bandIdx].currentFreq = currentFrequency;
    previousFrequency = currentFrequency;
    FreqDraw(currentFrequency, 0);
    delay(300);
    remoteReply("OK", "SEARCH");
    remoteSendStatus();
    return;
  }

  if (remoteEq(cmd, "FREQ")) {
    const double k = atof(arg);
    if (!(k >= 100.0 && k <= 108000.0)) { remoteReply("ERR", "range"); return; }
    const bool fmReq = (k >= 64000.0);
    int target = bandIdx;
    if (fmReq) target = 0;
    else if (currentMode == FM || k < band[bandIdx].minimumFreq || k > band[bandIdx].maximumFreq) {
      target = 29;
      for (int n = 1; n < 29; n++) {
        if (k >= band[n].minimumFreq && k <= band[n].maximumFreq) { target = n; break; }
      }
    }
    const double nat = fmReq ? (k / 10.0) : k;
    if (nat < band[target].minimumFreq || nat > band[target].maximumFreq) { remoteReply("ERR", "range"); return; }
    if (target != bandIdx) remoteSelectBand(target);
    if (currentMode == LSB || currentMode == USB || currentMode == CW) {
      // SSB: the chip is tuned to the nearest kHz and the rest goes to the BFO, exactly as the encoder does (10 Hz resolution).
      const long hz = lround(k * 100.0) * 10L;
      long fk = (hz + 500L) / 1000L;
      if (fk < band[bandIdx].minimumFreq) fk = band[bandIdx].minimumFreq;
      if (fk > band[bandIdx].maximumFreq) fk = band[bandIdx].maximumFreq;
      const long bfo = (fk * 1000L) - hz + (CWShift ? 700L : 0L);
      if (fk != (long)si4735.getFrequency()) MuteAudOn();
      si4735.setFrequency((uint16_t)fk);
      freqDec = currentBFO = band[bandIdx].lastBFO = (int)bfo;
      checkAGC();
    } else {
      si4735.setFrequency((uint16_t)(nat + 0.5));
    }
    band[bandIdx].currentFreq = si4735.getFrequency();
    if (target != bandIdx) remoteRedraw(); else FreqDispl();
    remoteReply("OK", "FREQ");
    remoteSendStatus();
    return;
  }

  if (remoteEq(cmd, "BAND")) {
    int target = -1;
    for (int i = 0; i <= lastBand; i++) if (remoteEq(arg, band[i].bandName)) { target = i; break; }
    if (target < 0) { remoteReply("ERR", "band"); return; }
    if (target != bandIdx) {
      remoteSelectBand(target);
      remoteRedraw();
    }
    remoteReply("OK", "BAND");
    remoteSendStatus();
    return;
  }

  if (remoteEq(cmd, "MODE")) {
    int m = -1;
    if (remoteEq(arg, "AM")) m = AM;
    else if (remoteEq(arg, "LSB")) m = LSB;
    else if (remoteEq(arg, "USB")) m = USB;
    else if (remoteEq(arg, "CW")) m = CW;
    if (m < 0) { remoteReply("ERR", "mode"); return; }
    if (currentMode == FM) { remoteReply("ERR", "FM band"); return; }
    if (!remoteEq(arg, remoteModeName())) {
      remoteSelectMode(m);
      remoteRedraw();
    }
    remoteReply("OK", "MODE");
    remoteSendStatus();
    return;
  }

  if (remoteEq(cmd, "STEP")) {
    const bool fm = (currentMode == FM);
    const bool ssb = (currentMode == LSB || currentMode == USB || currentMode == CW);
    if (ssb) {
      if (!(val == 1000 || val == 100 || val == 10)) { remoteReply("ERR", "range"); return; }
      freqstep = (uint16_t)val;
      freqstepnr = (val == 1000) ? 0 : ((val == 100) ? 1 : 2);
      FreqDispl();
      remoteReply("OK", "STEP");
      remoteSendStatus();
      return;
    }
    if (fm ? !(val == 10 || val == 1) : !(val == 1 || val == 5 || val == 9 || val == 10)) { remoteReply("ERR", "range"); return; }
    if (band[bandIdx].bandType == MW_BAND_TYPE or band[bandIdx].bandType == LW_BAND_TYPE) ssIdxMW = (uint8_t)val;
    else if (fm) ssIdxFM = (uint8_t)val;
    else ssIdxAM = (uint8_t)val;
    si4735.setFrequencyStep((uint16_t)val);
    band[bandIdx].currentStep = (uint8_t)val;
    setStep();
    remoteRedraw();
    remoteReply("OK", "STEP");
    remoteSendStatus();
    return;
  }

  if (remoteEq(cmd, "BW")) {
    const int maxIdx = (currentMode == AM) ? 6 : ((currentMode == FM) ? 4 : 5);
    if (val < 0 || val > maxIdx) { remoteReply("ERR", "range"); return; }
    if (currentMode == AM) bwIdxAM = (uint8_t)val;
    else if (currentMode == FM) bwIdxFM = (uint8_t)val;
    else bwIdxSSB = (uint8_t)val;
    BandSet();
    remoteRedraw();
    remoteReply("OK", "BW");
    remoteSendStatus();
    return;
  }

  if (remoteEq(cmd, "AGC")) {
    AGCgain = (val != 0) ? 1 : 0;
    checkAGC();
    AGCfreqdisp();
    remoteReply("OK", "AGC");
    remoteSendStatus();
    return;
  }

  remoteReply("ERR", "unknown");
}

void remoteTextFlush() {
  if (!remoteTxtLen) return;
  remoteTxt[remoteTxtLen] = 0;
  String line = "@TXT ";
  line += remoteTxtKind;
  line += ' ';
  line += remoteTxt;
  line += '\n';
  Serial.print(line);
  wsBroadcast(line);
  remoteTxtLen = 0;
}

// Adds one decoded character (kind 'R' = RTTY, 'C' = CW) to the text sent to the PC; only while a decoder screen is open.
void remoteTextPut(char kind, char c) {
  if (!remoteDecoder) return;
  char o[2];
  uint8_t n = 0;
  if (c == '\r') {
    o[0] = '\\'; o[1] = 'n'; n = 2;
    remoteCrSeen = true;
  } else if (c == '\n') {
    if (remoteCrSeen) { remoteCrSeen = false; return; }
    o[0] = '\\'; o[1] = 'n'; n = 2;
  } else if (c == '\\') {
    o[0] = '\\'; o[1] = '\\'; n = 2;
    remoteCrSeen = false;
  } else if (c >= 32 && c < 127) {
    o[0] = c; n = 1;
    remoteCrSeen = false;
  } else return;
  if (remoteTxtLen + n >= (int)sizeof(remoteTxt) || (remoteTxtLen && remoteTxtKind != kind)) remoteTextFlush();
  if (!remoteTxtLen) remoteTxtMs = millis();
  remoteTxtKind = kind;
  for (uint8_t i = 0; i < n; i++) remoteTxt[remoteTxtLen++] = o[i];
}

// Sends the characters the CW decoder added to its text since the last call (the text may also scroll or be cleared).
void remoteCwSync() {
  String cur = String(cwDec.text());
  if (cur == remoteCwPrev) return;
  String add;
  if (cur.startsWith(remoteCwPrev)) {
    add = cur.substring(remoteCwPrev.length());
  } else {
    int found = -1;
    for (int k = 1; k <= 200 && k < (int)remoteCwPrev.length(); k++) {
      if (cur.startsWith(remoteCwPrev.substring(k))) { found = k; break; }
    }
    if (found >= 0) add = cur.substring(remoteCwPrev.length() - found);
    else {
      remoteTextFlush();
      remoteReply("CLR", "C");
      add = cur;
    }
  }
  remoteCwPrev = cur;
  for (unsigned int i = 0; i < add.length(); i++) remoteTextPut('C', add.charAt(i));
}

// ---------- SSTV remote helpers ----------
// Send the SSTV decoder status to the PC.
void remoteSstvSendStatus() {
  if (remoteDecoder != 3) return;
  const sstv::SstvStatus st = sstvDec.status();
  char b[128];
  snprintf(b, sizeof(b), "%u %u %u %u %u %u %u %u",
           (unsigned)st.stage, (unsigned)st.mode, (unsigned)st.line, (unsigned)st.lines,
           (unsigned)st.freqHz, (unsigned)st.peak, st.finished ? 1u : 0u, (unsigned)st.prefer);
  remoteReply("SSTV ST", b);
}

// Send one SSTV line (320 RGB565 pixels in hexadecimal) to the PC.
// It is sent through WebSocket only to avoid blocking the audio loop on Serial.
void remoteSstvSendLine(const sstv::SstvLine &ln) {
  if (remoteDecoder != 3) return;
  static char hex[sstv::kSstvOutW * 4 + 1];
  static const char *hd = "0123456789abcdef";
  for (int i = 0; i < sstv::kSstvOutW; i++) {
    const uint16_t v = ln.px[i];
    hex[i * 4 + 0] = hd[(v >> 12) & 0xF];
    hex[i * 4 + 1] = hd[(v >>  8) & 0xF];
    hex[i * 4 + 2] = hd[(v >>  4) & 0xF];
    hex[i * 4 + 3] = hd[ v        & 0xF];
  }
  hex[sstv::kSstvOutW * 4] = 0;

  String line = "@SSTV LN ";
  line += String((unsigned)ln.y);
  line += ' ';
  line += hex;
  line += '\n';
    wsBroadcastBlocking(line, pdMS_TO_TICKS(500));
}

// Send queued SSTV lines from a background task, keeping the audio loop free.
static void sstvTxTask(void *param) {
  (void)param;
  sstv::SstvLine ln;
  for (;;) {
    if (xQueueReceive(sstvTxQueue, &ln, portMAX_DELAY) != pdTRUE) continue;
    if (remoteDecoder != 3) continue;
    remoteSstvSendLine(ln);
  }
}

// Ask the PC to clear its picture canvas.
void remoteSstvSendClear() {
  if (remoteDecoder != 3) return;
  remoteReply("SSTV", "CLR");
}

// True for the commands that only read the radio state (HELLO, GET, STREAM).
bool remoteIsQuery(const char *line) {
  char w[8];
  uint8_t n = 0;
  while (*line == ' ') line++;
  while (*line && *line != ' ' && n < sizeof(w) - 1) w[n++] = *line++;
  w[n] = 0;
  if (remoteEq(w, "WIFI")) {
    while (*line == ' ') line++;
    return *line == 0 || remoteEq(line, "GET");
  }
  return remoteEq(w, "HELLO") || remoteEq(w, "GET") || remoteEq(w, "STREAM");
}

// Reads the serial port, runs the complete command lines and starts a decoder screen when one was requested with DEC.
// Any command that is not a query sets remoteWake, which makes the idle wait loop of loop() finish so the change is applied at once.
// During the screen saver only the queries are answered; any other command wakes the screen and is executed afterwards.
void remotePoll() {
  webTick();
  while (Serial.available()) {
    const char c = (char)Serial.read();
    if (c == '\r') continue;
    if (c == '\n') {
      remoteLine[remoteLen] = 0;
      if (remoteLen) {
        remoteDispatchLine(remoteLine);
      }
      remoteLen = 0;
    } else if (remoteLen < REMOTE_LINE_MAX - 1) {
      remoteLine[remoteLen++] = c;
    } else remoteLen = 0;
  }
  if (remoteDecoderReq && !remoteDecoder) {
    const uint8_t req = remoteDecoderReq;
    remoteDecoderReq = 0;
    if (!ForthLayer) DrawMenuPage(L_FORTH);
    x = y = 0;
    remoteDecoder = req;
    remoteDecoderExit = false;
    remoteCwPrev = "";
    remoteCrSeen = false;
    remoteReply("DEC", (req == 1) ? "RTTY" : (req == 2) ? "CW" : (req == 3) ? "SSTV" : "WEFAX");
    if (req == 1) RttyScreen();
    else if (req == 2) CwScreen();
    else if (req == 3) SstvScreen();
    else if (req == 4) WefaxScreen();
    remoteTextFlush();
    remoteDecoder = 0;
    remoteReply("DEC", "OFF");
    DrawForth();
  }
}

// Called on every pass of the RTTY (kind 1) and CW (kind 2) screens, however they were opened (touch or DEC command):
// commands, status, text and the DEC OFF request.
void remoteDecoderPoll(bool *done, uint8_t kind) {
  if (remoteDecoder != kind) {
    remoteDecoder = kind;
    remoteCwPrev = "";
    remoteCrSeen = false;
    const char *n = (kind == 1) ? "RTTY" : (kind == 2) ? "CW" : "SSTV";
    remoteReply("DEC", n);
  }
  remotePoll();
  if (remoteDecoderExit) {
    remoteDecoderExit = false;
    *done = true;
  }
  const uint32_t now = millis();
  if (kind == 2 && now - remoteCwMs >= 100) {
    remoteCwMs = now;
    remoteCwSync();
  }
  if (remoteTxtLen && now - remoteTxtMs > 120) remoteTextFlush();
  remoteStatusTick();
}

// Called at the top of loop(): if a decoder screen was just closed (with its BACK button or with DEC OFF) tells the PC,
// then handles the serial commands and the periodic status.
void remoteLoopTick() {
  remoteWake = false;
  if (remoteDecoder) {
    remoteTextFlush();
    remoteDecoder = 0;
    remoteReply("DEC", "OFF");
  }
  if (remoteHasPending) {
    char t[REMOTE_LINE_MAX];
    strcpy(t, remotePending);
    remotePending[0] = 0;
    remoteHasPending = false;
    char *p = t;
    while (*p) {
      char *nl = strchr(p, '\n');
      if (nl) *nl = 0;
      if (*p) remoteExecute(p);
      if (!nl) break;
      p = nl + 1;
    }
    remoteWake = true;
  }
  remotePoll();
  remoteStatusTick();
}

// Shows a temporary message in the info line.
static void rttyShowMsg(const char *m) {
  strncpy(rttyMsg, m, sizeof(rttyMsg) - 1);
  rttyMsg[sizeof(rttyMsg) - 1] = 0;
  rttyMsgUntil = millis() + 3500;
}

// Scrolls the text window up one line.
static void rttyTextNewLine() {
  for (int i = 0; i < RTTY_TXT_LINES - 1; ++i)
    memcpy(rttyTxt[i], rttyTxt[i + 1], RTTY_TXT_COLS + 1);
  rttyTxt[RTTY_TXT_LINES - 1][0] = 0;
  rttyTxtCol = 0;
}
// Clears the text window.
static void rttyTextClear() {
  // Keep the browser transcript synchronized with the TFT clear button.
  if (remoteDecoder == 1) {
    remoteTextFlush();
    remoteReply("CLR", "R");
  }
  for (int i = 0; i < RTTY_TXT_LINES; ++i) rttyTxt[i][0] = 0;
  rttyTxtCol = 0;
  rttyCrSeen = false;
  rttyTextDirty = true;
}
// Appends one decoded character to the text window.
static void rttyTextPut(char c) {
  remoteTextPut('R', c);
  if (c == '\r') { if (rttyTxtCol > 0) rttyTextNewLine(); rttyCrSeen = true; }
  else if (c == '\n') { if (!rttyCrSeen) rttyTextNewLine(); rttyCrSeen = false; }
  else if (c >= 32 && c < 127) {
    rttyCrSeen = false;
    if (rttyTxtCol >= RTTY_TXT_COLS) rttyTextNewLine();
    rttyTxt[RTTY_TXT_LINES - 1][rttyTxtCol++] = c;
    rttyTxt[RTTY_TXT_LINES - 1][rttyTxtCol] = 0;
  } else return;
  rttyTextDirty = true;
}

// Draws the two button rows (baud, shift, AUTO, REV, USOS, CLR, BACK).
static void rttyDrawButtons() {

  uiDrawLabelCell(0, RTTY_ROW1_Y, 40, RTTY_BTN_H, "BAUD");
  for (int i = 0; i < 3; ++i)
    uiDrawBtn(40 * (i + 1), RTTY_ROW1_Y, 40, RTTY_BTN_H,
              kRttyBaudLabels[i], rttyBaudIdx == i, C_CYAN);
  uiDrawLabelCell(160, RTTY_ROW1_Y, 40, RTTY_BTN_H, "SHIFT");
  for (int i = 0; i < 3; ++i)
    uiDrawBtn(40 * (i + 5), RTTY_ROW1_Y, 40, RTTY_BTN_H,
              kRttyShiftLabels[i], rttyShiftIdx == i, C_GREEN);

  uiDrawBtn(  0, RTTY_ROW2_Y,  53, RTTY_BTN_H, "AUTO", false,           C_YELLOW);
  uiDrawBtn( 53, RTTY_ROW2_Y,  53, RTTY_BTN_H, "REV",  rttyReverse,     C_YELLOW);
  uiDrawBtn(106, RTTY_ROW2_Y,  53, RTTY_BTN_H, "USOS", rttyUsos,        C_YELLOW);
  uiDrawBtn(159, RTTY_ROW2_Y,  53, RTTY_BTN_H, "CLR",  false,           C_YELLOW);
  uiDrawBtn(212, RTTY_ROW2_Y, 108, RTTY_BTN_H, "BACK", false,           C_GREEN);
}

// Draws the spectrum with the two tone markers.
static void rttyDrawSpectrum() {
  tft.fillRect(RTTY_SPEC_X, RTTY_SPEC_Y, RTTY_SPEC_W, RTTY_SPEC_H, C_BG2);
  tft.drawRect(RTTY_SPEC_X, RTTY_SPEC_Y, RTTY_SPEC_W, RTTY_SPEC_H, C_GRID);

  tft.setTextFont(1); tft.setTextSize(1);
  tft.setTextColor(C_GREY, C_BG2);
  tft.setTextDatum(BC_DATUM);
  for (int f = 500; f < 3000; f += 500) {
    const int x = RTTY_SPEC_X + (int)rttySpecXofF((float)f);
    tft.drawFastVLine(x, RTTY_SPEC_Y, RTTY_SPEC_H, C_GRID);
    char b[8]; snprintf(b, sizeof(b), "%d", f);
    tft.drawString(b, x, RTTY_SPEC_Y + RTTY_SPEC_H - 1);
  }
  for (int k = 1; k < 4; ++k)
    tft.drawFastHLine(RTTY_SPEC_X, RTTY_SPEC_Y + RTTY_SPEC_H * k / 4, RTTY_SPEC_W, C_GRID);

  const int plotH = RTTY_SPEC_H - 10;
  for (int b = 0; b < rtty::Spectrum::BINS; ++b) {
    const float db = 10.0f * log10f(rttySpecAvg[b] + 1.0f);
    int h = (int)((db - (rttySpecTop - 45.0f)) / 45.0f * (float)plotH);
    if (h < 0) h = 0; if (h > plotH) h = plotH;
    if (h > 0)
      tft.fillRect(RTTY_SPEC_X + b * 2, RTTY_SPEC_Y + plotH - h, 2, h,
                   (h > plotH * 3 / 4) ? C_YELLOW : C_GREEN);
  }

  const float fHigh = rttyLowHz + rttyShiftHz();
  const int xl = RTTY_SPEC_X + (int)rttySpecXofF(rttyLowHz);
  const int xh = RTTY_SPEC_X + (int)rttySpecXofF(fHigh);
  const uint16_t cl = rttyReverse ? C_BLUE : C_RED;
  const uint16_t ch = rttyReverse ? C_RED  : C_BLUE;
  tft.fillRect(xl - 1, RTTY_SPEC_Y, 3, RTTY_SPEC_H - 10, cl);
  tft.fillRect(xh - 1, RTTY_SPEC_Y, 3, RTTY_SPEC_H - 10, ch);

  tft.setTextDatum(TR_DATUM); tft.setTextColor(cl, C_BG2);
  char lb[12];
  snprintf(lb, sizeof(lb), "%c%.0f", rttyReverse ? 'S' : 'M', rttyLowHz);
  tft.drawString(lb, xl - 3, RTTY_SPEC_Y + 2);

  tft.setTextDatum(TL_DATUM); tft.setTextColor(ch, C_BG2);
  snprintf(lb, sizeof(lb), "%c%.0f", rttyReverse ? 'M' : 'S', fHigh);
  tft.drawString(lb, xh + 4, RTTY_SPEC_Y + 2);

  tft.fillCircle(RTTY_SPEC_X + RTTY_SPEC_W - 8, RTTY_SPEC_Y + 8, 4,
                 rttyDemod.squelchOpen() ? C_GREEN : C_GREY);
}

// Draws the info line (tones, baud, shift, signal).
static void rttyDrawInfo() {
  tft.setTextFont(1); tft.setTextSize(1); tft.setTextDatum(TL_DATUM);
  char b[64];
  if (!rttyDspReady) {
    tft.setTextColor(C_YELLOW, C_BG); tft.setTextPadding(304);
    tft.drawString("Midiendo la frecuencia real del ADC...", 8, RTTY_INFO_Y);
  } else if (millis() < rttyMsgUntil) {
    tft.setTextColor(C_YELLOW, C_BG); tft.setTextPadding(304);
    tft.drawString(rttyMsg, 8, RTTY_INFO_Y);
  } else {
    tft.setTextColor(C_WHITE, C_BG); tft.setTextPadding(304);
    snprintf(b, sizeof(b), "BAJO %.0f  ALTO %.0f Hz  MARCA=%s  %s bd",
             rttyLowHz, rttyLowHz + rttyShiftHz(),
             rttyReverse ? "ALTO" : "BAJO", kRttyBaudLabels[rttyBaudIdx]);
    tft.drawString(b, 8, RTTY_INFO_Y);
  }

  const int y2 = RTTY_INFO_Y + 10;
  tft.setTextColor(C_GREY, C_BG); tft.setTextPadding(0);
  tft.drawString("AJUSTE", 8, y2);
  const float fit = rttyDspReady ? rttyDemod.fit() : 0;
  const int bx = 46, bw = 90;
  tft.drawRect(bx, y2, bw, 8, C_GRID);
  tft.fillRect(bx + 1, y2 + 1, bw - 2, 6, C_BG);
  const int fw = (int)(fit * (float)(bw - 2));
  const uint16_t fc = fit > 0.6f ? C_GREEN : (fit > 0.3f ? C_YELLOW : C_RED);
  if (fw > 0) tft.fillRect(bx + 1, y2 + 1, fw, 6, fc);
  tft.setTextColor(rttyDemod.squelchOpen() ? fc : C_GREY, C_BG);
  tft.setTextPadding(28);
  snprintf(b, sizeof(b), "%d%%", (int)(fit * 100.0f));
  tft.drawString(b, 140, y2);

  tft.setTextPadding(72);
  if (isnan(rttyOffLow) || isnan(rttyOffHigh)) {
    tft.setTextColor(C_GREY, C_BG);
    tft.drawString("B -- A --", 172, y2);
  } else {
    const float worst = max(fabsf(rttyOffLow), fabsf(rttyOffHigh));
    tft.setTextColor(worst < 10 ? C_GREEN : (worst < 25 ? C_YELLOW : C_RED), C_BG);
    snprintf(b, sizeof(b), "B%+.0f A%+.0f Hz", rttyOffLow, rttyOffHigh);
    tft.drawString(b, 172, y2);
  }

  tft.setTextPadding(48);
  if (rttyPeakShown > 1900) {
    tft.setTextColor(C_RED, C_BG); tft.drawString("SATURA", 248, y2);
  } else {
    tft.setTextColor(C_GREY, C_BG);
    const int lvl = min(100, (int)(rttyPeakShown * 100UL / 2048UL));
    snprintf(b, sizeof(b), "NIV %d%%", lvl);
    tft.drawString(b, 248, y2);
  }
  tft.setTextPadding(0);
}

// Draws the decoded text window.
static void rttyDrawText() {
  tft.fillRoundRect(RTTY_TXT_X, RTTY_TXT_Y, RTTY_TXT_W, RTTY_TXT_H, 3, C_PANEL);
  tft.drawRoundRect(RTTY_TXT_X, RTTY_TXT_Y, RTTY_TXT_W, RTTY_TXT_H, 3, C_CYAN);
  tft.setTextFont(1); tft.setTextSize(1); tft.setTextDatum(TL_DATUM);
  tft.setTextColor(C_GREEN, C_PANEL); tft.setTextPadding(RTTY_TXT_W - 8);
  char hdr[48];
  snprintf(hdr, sizeof(hdr), "TEXTO RTTY   ok:%lu  err:%lu",
           (unsigned long)rttyDemod.charsOk(), (unsigned long)rttyDemod.charsErr());
  tft.drawString(hdr, RTTY_TXT_X + 4, RTTY_TXT_Y + 3);
  tft.setTextColor(TFT_WHITE, C_PANEL);
  for (int i = 0; i < RTTY_TXT_LINES; ++i)
    tft.drawString(rttyTxt[i], RTTY_TXT_X + 4, RTTY_TXT_Y + 14 + i * 8);
  tft.setTextPadding(0);
  if (((millis() / 500) & 1) == 0) {
    tft.setTextColor(C_CYAN, C_PANEL);
    tft.drawString("_", RTTY_TXT_X + 4 + rttyTxtCol * 6,
                  RTTY_TXT_Y + 14 + (RTTY_TXT_LINES - 1) * 8);
  }
  rttyTextDirty = false;
}

// Configures the demodulator and spectrum for the given sample rate.
static void rttyInitDsp(float fs) {
  rttyDemod.setSampleRate(fs);
  rttyDemod.setBaud(rtty::kBaudTable[rttyBaudIdx]);
  rttyDemod.setUsos(rttyUsos);
  rttyApplyTones();
  rttyDemod.reset();
  rttySp.setup(fs, 300.0f, 3000.0f);
  rttyDspReady = true;
}

// Finds the spectrum peak near a frequency.
static float rttyPeakNear(float f, float halfSpanHz, bool *found) {
  const float df = rttySp.df();
  int c = (int)((f - rttySp.f0()) / df + 0.5f);
  const int w = (int)(halfSpanHz / df + 0.5f);
  int a = max(1, c - w), b = min(rtty::Spectrum::BINS - 2, c + w);
  int best = a;
  for (int i = a; i <= b; ++i) if (rttySpecAvg[i] > rttySpecAvg[best]) best = i;
  *found = false;
  if (b < a) return 0;
  if (10.0f * log10f(rttySpecAvg[best] + 1.0f) < rttySpecTop - 25.0f) return 0;
  const float y0 = log10f(rttySpecAvg[best - 1] + 1e-3f);
  const float y1 = log10f(rttySpecAvg[best]     + 1e-3f);
  const float y2 = log10f(rttySpecAvg[best + 1] + 1e-3f);
  const float den = y0 - 2*y1 + y2;
  float d = (fabsf(den) > 1e-6f) ? 0.5f * (y0 - y2) / den : 0;
  d = constrain(d, -0.5f, 0.5f);
  *found = true;
  return rttySp.f0() + df * ((float)best + d);
}

// Measures how far the tones are from the spectrum peaks (tuning aid).
static void rttyUpdateOffsets() {
  const float span = rttyShiftHz() < 300 ? 70.0f : 120.0f;
  bool f1, f2;
  const float pl = rttyPeakNear(rttyLowHz, span, &f1);
  const float ph = rttyPeakNear(rttyLowHz + rttyShiftHz(), span, &f2);
  rttyOffLow  = f1 ? pl - rttyLowHz : NAN;
  rttyOffHigh = f2 ? ph - (rttyLowHz + rttyShiftHz()) : NAN;
}

// Searches the spectrum for the RTTY tone pair and sets it.
static void rttyAutoTune() {
  if (!rttyDspReady || !rttySp.ready()) { rttyShowMsg("AUTO: esperando audio..."); return; }
  float low = 0, q = 0; int si = 0;
  if (rtty::autoTune(rttySpecAvg, rtty::Spectrum::BINS, rttySp.f0(), rttySp.df(), &low, &si, &q)) {
    rttyShiftIdx = si;
    rttyLowHz    = low;
    rttyApplyTones();
    char m[48];
    snprintf(m, sizeof(m), "AUTO: %.0f / %.0f Hz  shift %s",
             rttyLowHz, rttyLowHz + rttyShiftHz(), kRttyShiftLabels[rttyShiftIdx]);
    rttyShowMsg(m);
    rttyDrawButtons();
  } else {
    char m[48];
    snprintf(m, sizeof(m), "AUTO: sin senal clara (%.0f dB)", q);
    rttyShowMsg(m);
  }
}

// Handles a touch on the RTTY buttons; sets *exitReq when BACK is pressed.
static bool rttyHandleButtons(int x, int y, bool *exitReq) {
  *exitReq = false;

  if (y >= RTTY_ROW1_Y && y < RTTY_ROW1_Y + RTTY_BTN_H) {
    const int cell = x / 40;
    if (cell >= 1 && cell <= 3) {
      rttyBaudIdx = cell - 1;
      rttyDemod.reset();
      rttyDemod.setBaud(rtty::kBaudTable[rttyBaudIdx]);
      rttyApplyTones();
    } else if (cell >= 5 && cell <= 7) {
      rttyShiftIdx = cell - 5;
      rttyApplyTones();
    }
    rttyDrawButtons();
    return true;
  }

  if (y >= RTTY_ROW2_Y && y < RTTY_ROW2_Y + RTTY_BTN_H) {
    if      (x <  53) rttyAutoTune();
    else if (x < 106) { rttyReverse = !rttyReverse; rttyApplyTones(); }
    else if (x < 159) { rttyUsos = !rttyUsos; rttyDemod.setUsos(rttyUsos); }
    else if (x < 212) rttyTextClear();
    else { *exitReq = true; return true; }
    rttyDrawButtons();
    return true;
  }

  if (y >= RTTY_SPEC_Y && y < RTTY_SPEC_Y + RTTY_SPEC_H) {
    const float f = rttyFofScreenX(x);
    const int xl = RTTY_SPEC_X + (int)rttySpecXofF(rttyLowHz);
    const int xh = RTTY_SPEC_X + (int)rttySpecXofF(rttyLowHz + rttyShiftHz());
    if (abs(x - xl) <= abs(x - xh)) rttyLowHz = f;
    else                            rttyLowHz = f - rttyShiftHz();
    rttyApplyTones();
    return true;
  }

  return false;
}

// RTTY decoder screen: runs until BACK; the rotary encoder moves the tone markers.
void RttyScreen() {
  tft.fillScreen(TFT_BLACK);
  rttyTextClear();

  rttyDspReady     = false;
  rttySpecAvgInit  = false;
  rttySpecTop      = 75.0f;
  rttyPeakAbs      = 0;
  rttyPeakShown    = 0;
  rttyOffLow       = NAN;
  rttyOffHigh      = NAN;
  rttyMsgUntil     = 0;
  for (int b = 0; b < rtty::Spectrum::BINS; ++b) rttySpecAvg[b] = 0.0f;
  encoderCount     = 0;

  rttyDrawButtons();
  rttyDrawSpectrum();
  rttyDrawInfo();
  rttyDrawText();

  if (!rttyAdc.start()) {
    rttyShowMsg("ERROR: no arranca el ADC por I2S");
    rttyDrawInfo();
    delay(2000);
    tft.fillScreen(TFT_BLACK);
    return;
  }

  uint32_t lastSpecMs = 0, lastTextMs = 0,
           lastPollMs = 0, lastPeakMs = 0;
  bool done     = false;
  bool touchWas = false;

  while (!done) {
    const uint32_t now = millis();
    remoteDecoderPoll(&done, 1);

    int16_t s; uint16_t n = 0;
    const uint32_t t0 = now;
    while (n < 2000 && rttyAdc.pop(&s)) {
      if (!rttyDspReady) rttyInitDsp(rttyAdc.fs());
      const uint16_t a = (uint16_t)(s < 0 ? -s : s);
      if (a > rttyPeakAbs) rttyPeakAbs = a;
      rttySp.push((float)s);
      const int c = rttyDemod.process((float)s);
      if (c >= 0) rttyTextPut((char)c);
      ++n;
      if ((n & 255) == 0 && millis() - t0 > 15) break;
    }
    if (now - lastPeakMs > 300) {
      lastPeakMs    = now;
      rttyPeakShown = rttyPeakAbs;
      rttyPeakAbs   = 0;
    }

    if (encoderCount != 0) {
      rttyLowHz += (encoderCount > 0) ? 5.0f : -5.0f;
      rttyApplyTones();
      encoderCount = 0;
    }

    if (now - lastPollMs >= 20) {
      lastPollMs = now;
      uint16_t tx = 0, ty = 0;
      const bool p = tft.getTouch(&tx, &ty, 350);
      if (p && !touchWas) {
        bool exitReq = false;
        rttyHandleButtons(tx, ty, &exitReq);
        if (exitReq) done = true;
      }
      touchWas = p;
    }

    if (rttyDspReady && rttySp.ready() && now - lastSpecMs >= 130) {
      lastSpecMs = now;
      rttySp.compute(rttySpecPw);
      float top = 0;
      for (int b = 0; b < rtty::Spectrum::BINS; ++b) {
        rttySpecAvg[b] = rttySpecAvgInit
          ? 0.6f * rttySpecAvg[b] + 0.4f * rttySpecPw[b]
          : rttySpecPw[b];
        const float db = 10.0f * log10f(rttySpecAvg[b] + 1.0f);
        if (db > top) top = db;
      }
      if (top < 75.0f) top = 75.0f;
      rttySpecTop = rttySpecAvgInit ? rttySpecTop + 0.3f * (top - rttySpecTop) : top;
      rttySpecAvgInit = true;
      rttyUpdateOffsets();
      rttyDrawSpectrum();
      rttyDrawInfo();
    }

    if (rttyTextDirty && now - lastTextMs >= 150) {
      lastTextMs = now;
      rttyDrawText();
    }

    delay(1);
  }

  rttyAdc.stop();

  rttyPrefs.begin("rtty", false);
  rttyPrefs.putUChar("baud",  (uint8_t)rttyBaudIdx);
  rttyPrefs.putUChar("shift", (uint8_t)rttyShiftIdx);
  rttyPrefs.putFloat("low",   rttyLowHz);
  rttyPrefs.putBool("rev",    rttyReverse);
  rttyPrefs.putBool("usos",   rttyUsos);
  rttyPrefs.end();

  encoderCount = 0;
  tft.fillScreen(TFT_BLACK);
}

static const int kCwPresets[7] = {400, 500, 600, 700, 800, 900, 1000};

static uint16_t cwPeakAbs    = 0;
static uint16_t cwPeakShown  = 0;
static char     cwMsg[48]    = "";
static uint32_t cwMsgUntil   = 0;
static bool     cwSpecReady  = false;
static int      cwPresetOn   = -1;

// Audio sample callback for CW: tracks the peak level and feeds the spectrum.
static void cwSampleTap(float v) {
  const uint16_t a = (uint16_t)(v < 0 ? -v : v);
  if (a > cwPeakAbs) cwPeakAbs = a;
  rttySp.push(v);
}

// Shows a temporary message in the info line.
static void cwShowMsg(const char *m) {
  strncpy(cwMsg, m, sizeof(cwMsg) - 1);
  cwMsg[sizeof(cwMsg) - 1] = 0;
  cwMsgUntil = millis() + 3500;
}

// Index of the pitch preset matching the current pitch, or -1.
static int cwActivePreset() {
  for (int i = 0; i < 7; ++i) if ((int)cwDec.pitch() == kCwPresets[i]) return i;
  return -1;
}

// Draws the pitch presets and the second button row.
static void cwDrawButtons() {
  uiDrawLabelCell(0, RTTY_ROW1_Y, 40, RTTY_BTN_H, "PITCH");
  cwPresetOn = cwActivePreset();
  for (int i = 0; i < 7; ++i) {
    char b[8];
    snprintf(b, sizeof(b), "%d", kCwPresets[i]);
    uiDrawBtn(40 * (i + 1), RTTY_ROW1_Y, 40, RTTY_BTN_H, b, i == cwPresetOn, C_YELLOW);
  }
  uiDrawBtn(  0, RTTY_ROW2_Y,  53, RTTY_BTN_H, "AUTO", false, C_YELLOW);
  uiDrawBtn( 53, RTTY_ROW2_Y,  53, RTTY_BTN_H, "P-",   false, C_YELLOW);
  uiDrawBtn(106, RTTY_ROW2_Y,  53, RTTY_BTN_H, "P+",   false, C_YELLOW);
  uiDrawBtn(159, RTTY_ROW2_Y,  53, RTTY_BTN_H, "CLR",  false, C_YELLOW);
  uiDrawBtn(212, RTTY_ROW2_Y, 108, RTTY_BTN_H, "BACK", false, C_GREEN);
}

// Redraws the presets only when the highlighted one changed.
static void cwRefreshPresets() {
  if (cwActivePreset() != cwPresetOn) cwDrawButtons();
}

// Draws the spectrum with the pitch marker.
static void cwDrawSpectrum() {
  tft.fillRect(RTTY_SPEC_X, RTTY_SPEC_Y, RTTY_SPEC_W, RTTY_SPEC_H, C_BG2);
  tft.drawRect(RTTY_SPEC_X, RTTY_SPEC_Y, RTTY_SPEC_W, RTTY_SPEC_H, C_GRID);

  tft.setTextFont(1); tft.setTextSize(1);
  tft.setTextColor(C_GREY, C_BG2);
  tft.setTextDatum(BC_DATUM);
  for (int f = 500; f < 3000; f += 500) {
    const int x = RTTY_SPEC_X + (int)rttySpecXofF((float)f);
    tft.drawFastVLine(x, RTTY_SPEC_Y, RTTY_SPEC_H, C_GRID);
    char b[8]; snprintf(b, sizeof(b), "%d", f);
    tft.drawString(b, x, RTTY_SPEC_Y + RTTY_SPEC_H - 1);
  }
  for (int k = 1; k < 4; ++k)
    tft.drawFastHLine(RTTY_SPEC_X, RTTY_SPEC_Y + RTTY_SPEC_H * k / 4, RTTY_SPEC_W, C_GRID);

  const int plotH = RTTY_SPEC_H - 10;
  for (int b = 0; b < rtty::Spectrum::BINS; ++b) {
    const float db = 10.0f * log10f(rttySpecAvg[b] + 1.0f);
    int h = (int)((db - (rttySpecTop - 45.0f)) / 45.0f * (float)plotH);
    if (h < 0) h = 0; if (h > plotH) h = plotH;
    if (h > 0)
      tft.fillRect(RTTY_SPEC_X + b * 2, RTTY_SPEC_Y + plotH - h, 2, h,
                   (h > plotH * 3 / 4) ? C_YELLOW : C_GREEN);
  }

  const int xa = RTTY_SPEC_X + (int)rttySpecXofF(400.0f);
  const int xb = RTTY_SPEC_X + (int)rttySpecXofF(1200.0f);
  tft.drawFastVLine(xa, RTTY_SPEC_Y + 1, 5, C_GREY);
  tft.drawFastVLine(xb, RTTY_SPEC_Y + 1, 5, C_GREY);

  const float fp = (float)cwDec.pitch();
  const int xp = RTTY_SPEC_X + (int)rttySpecXofF(fp);
  tft.fillRect(xp - 1, RTTY_SPEC_Y, 3, RTTY_SPEC_H - 10, C_RED);
  char lb[12];
  snprintf(lb, sizeof(lb), "P%.0f", fp);
  tft.setTextColor(C_RED, C_BG2);
  if (xp > RTTY_SPEC_X + RTTY_SPEC_W - 40) { tft.setTextDatum(TR_DATUM); tft.drawString(lb, xp - 3, RTTY_SPEC_Y + 8); }
  else                                     { tft.setTextDatum(TL_DATUM); tft.drawString(lb, xp + 4, RTTY_SPEC_Y + 8); }

  tft.fillCircle(RTTY_SPEC_X + RTTY_SPEC_W - 8, RTTY_SPEC_Y + 8, 4,
                 cwDec.hasAudio() ? C_GREEN : C_GREY);
}

// Level of the CW tone in the spectrum.
static float cwToneLevel() {
  if (!cwSpecReady || !rttySp.ready() || !rttySpecAvgInit) return 0.0f;
  const int c = (int)(((float)cwDec.pitch() - rttySp.f0()) / rttySp.df() + 0.5f);
  int a = c - 1, b = c + 1;
  if (a < 0) a = 0;
  if (b > rtty::Spectrum::BINS - 1) b = rtty::Spectrum::BINS - 1;
  float m = 0;
  for (int i = a; i <= b; ++i) if (rttySpecAvg[i] > m) m = rttySpecAvg[i];
  const float db = 10.0f * log10f(m + 1.0f);
  float lv = (db - (rttySpecTop - 45.0f)) / 45.0f;
  return lv < 0 ? 0 : (lv > 1 ? 1 : lv);
}

// Draws the info line (pitch, speed, level).
static void cwDrawInfo() {
  tft.setTextFont(1); tft.setTextSize(1); tft.setTextDatum(TL_DATUM);
  char b[64];
  if (!cwSpecReady) {
    tft.setTextColor(C_YELLOW, C_BG); tft.setTextPadding(304);
    tft.drawString("Midiendo la frecuencia real del ADC...", 8, RTTY_INFO_Y);
  } else if (millis() < cwMsgUntil) {
    tft.setTextColor(C_YELLOW, C_BG); tft.setTextPadding(304);
    tft.drawString(cwMsg, 8, RTTY_INFO_Y);
  } else {
    tft.setTextColor(C_WHITE, C_BG); tft.setTextPadding(304);
    snprintf(b, sizeof(b), "PITCH %u Hz   VELOCIDAD %u WPM   %s",
             cwDec.pitch(), cwDec.wpm(), cwDec.hasAudio() ? "AUDIO OK" : "SIN AUDIO");
    tft.drawString(b, 8, RTTY_INFO_Y);
  }

  const int y2 = RTTY_INFO_Y + 10;
  tft.setTextColor(C_GREY, C_BG); tft.setTextPadding(0);
  tft.drawString("TONO", 8, y2);
  const float lv = cwToneLevel();
  const int bx = 46, bw = 90;
  tft.drawRect(bx, y2, bw, 8, C_GRID);
  tft.fillRect(bx + 1, y2 + 1, bw - 2, 6, C_BG);
  const int fw = (int)(lv * (float)(bw - 2));
  const uint16_t fc = lv > 0.6f ? C_GREEN : (lv > 0.3f ? C_YELLOW : C_RED);
  if (fw > 0) tft.fillRect(bx + 1, y2 + 1, fw, 6, fc);
  tft.setTextColor(cwDec.hasAudio() ? fc : C_GREY, C_BG);
  tft.setTextPadding(28);
  snprintf(b, sizeof(b), "%d%%", (int)(lv * 100.0f));
  tft.drawString(b, 140, y2);

  tft.setTextPadding(48);
  if (cwPeakShown > 1900) {
    tft.setTextColor(C_RED, C_BG); tft.drawString("SATURA", 248, y2);
  } else {
    tft.setTextColor(C_GREY, C_BG);
    const int lvl = min(100, (int)(cwPeakShown * 100UL / 2048UL));
    snprintf(b, sizeof(b), "NIV %d%%", lvl);
    tft.drawString(b, 248, y2);
  }
  tft.setTextPadding(0);
}

// Splits the decoded text into lines for the text window.
static int cwWrapText(const char *t, char out[][RTTY_TXT_COLS + 1]) {
  const int L = (int)strlen(t);
  int pos = 0, n = 0;
  while (pos < L) {
    int cut, next;
    if (L - pos <= RTTY_TXT_COLS) {
      cut = L - pos; next = L;
    } else if (t[pos + RTTY_TXT_COLS] == ' ') {
      cut = RTTY_TXT_COLS; next = pos + cut + 1;
    } else {
      int k = RTTY_TXT_COLS - 1;
      while (k > 0 && t[pos + k] != ' ') --k;
      if (k > 0) { cut = k; next = pos + k + 1; }
      else       { cut = RTTY_TXT_COLS; next = pos + cut; }
    }
    char *dst = out[n % RTTY_TXT_LINES];
    memcpy(dst, t + pos, cut);
    dst[cut] = 0;
    ++n;
    pos = next;
  }
  return n;
}

// Hash of the decoded text, used to detect changes.
static uint32_t cwTextHash() {
  uint32_t h = 2166136261u;
  for (const char *p = cwDec.text(); *p; ++p) h = (h ^ (uint8_t)*p) * 16777619u;
  return h;
}

// Draws the decoded text window.
static void cwDrawText() {
  tft.fillRoundRect(RTTY_TXT_X, RTTY_TXT_Y, RTTY_TXT_W, RTTY_TXT_H, 3, C_PANEL);
  tft.drawRoundRect(RTTY_TXT_X, RTTY_TXT_Y, RTTY_TXT_W, RTTY_TXT_H, 3, C_CYAN);
  tft.setTextFont(1); tft.setTextSize(1); tft.setTextDatum(TL_DATUM);
  tft.setTextColor(C_GREEN, C_PANEL); tft.setTextPadding(RTTY_TXT_W - 8);
  char hdr[48];
  snprintf(hdr, sizeof(hdr), "TEXTO CW   %u WPM", cwDec.wpm());
  tft.drawString(hdr, RTTY_TXT_X + 4, RTTY_TXT_Y + 3);

  char lines[RTTY_TXT_LINES][RTTY_TXT_COLS + 1];
  const int total = cwWrapText(cwDec.text(), lines);
  const int first = total > RTTY_TXT_LINES ? total - RTTY_TXT_LINES : 0;
  tft.setTextColor(TFT_WHITE, C_PANEL);
  int row = 0;
  for (int i = first; i < total; ++i, ++row)
    tft.drawString(lines[i % RTTY_TXT_LINES], RTTY_TXT_X + 4, RTTY_TXT_Y + 14 + row * 8);
  tft.setTextPadding(0);

  int crow = row > 0 ? row - 1 : 0;
  int ccol = row > 0 ? (int)strlen(lines[(total - 1) % RTTY_TXT_LINES]) : 0;
  if (ccol < RTTY_TXT_COLS && ((millis() / 500) & 1) == 0) {
    tft.setTextColor(C_CYAN, C_PANEL);
    tft.drawString("_", RTTY_TXT_X + 4 + ccol * 6, RTTY_TXT_Y + 14 + crow * 8);
  }
}

// Looks for the strongest tone and sets it as the pitch.
static void cwAutoTune() {
  if (!cwSpecReady || !rttySp.ready() || !rttySpecAvgInit) { cwShowMsg("AUTO: esperando audio..."); return; }
  bool found = false;
  const float f = rttyPeakNear(800.0f, 400.0f, &found);
  if (found) {
    cwDec.setPitch((uint16_t)(f + 0.5f));
    char m[48];
    snprintf(m, sizeof(m), "AUTO: pitch %u Hz", cwDec.pitch());
    cwShowMsg(m);
  } else {
    cwShowMsg("AUTO: sin tono claro");
  }
}

// Handles a touch on the CW buttons; returns true when BACK is pressed.
static bool cwHandleButtons(int tx, int ty) {
  if (ty >= RTTY_ROW1_Y && ty < RTTY_ROW1_Y + RTTY_BTN_H) {
    const int cell = tx / 40;
    if (cell >= 1 && cell <= 7) cwDec.setPitch((uint16_t)kCwPresets[cell - 1]);
    cwRefreshPresets();
    return false;
  }
  if (ty >= RTTY_ROW2_Y && ty < RTTY_ROW2_Y + RTTY_BTN_H) {
    if      (tx <  53) cwAutoTune();
    else if (tx < 106) cwDec.nudgePitch(-10);
    else if (tx < 159) cwDec.nudgePitch(10);
    else if (tx < 212) { cwDec.start(); cwShowMsg("Texto borrado"); }
    else return true;
    cwRefreshPresets();
  }
  return false;
}

// CW decoder screen: runs until BACK; the pitch marker moves with touch and rotary encoder.
void CwScreen() {
  tft.fillScreen(TFT_BLACK);

  cwSpecReady     = false;
  cwPeakAbs       = cwPeakShown = 0;
  cwMsg[0]        = 0;
  cwMsgUntil      = 0;
  rttySpecAvgInit = false;
  rttySpecTop     = 75.0f;
  for (int b = 0; b < rtty::Spectrum::BINS; ++b) rttySpecAvg[b] = 0.0f;
  encoderCount    = 0;

  Preferences cwPrefs;
  cwPrefs.begin("cw", true);
  const uint16_t savedPitch = cwPrefs.getUShort("pitch", 700);
  cwPrefs.end();
  cwDec.begin();
  cwDec.setPitch(savedPitch);

  cwDrawButtons();
  cwDrawSpectrum();
  cwDrawInfo();
  cwDrawText();

  if (!rttyAdc.start()) {
    cwShowMsg("ERROR: no arranca el ADC por I2S");
    cwSpecReady = true;
    cwDrawInfo();
    delay(2000);
    tft.fillScreen(TFT_BLACK);
    encoderCount = 0;
    x = y = 0;
    pressed = false;
    return;
  }
  cwDec.setSampleTap(cwSampleTap);
  cwDec.start();

  uint32_t lastSpecMs = 0, lastInfoMs = 0, lastTextMs = 0, lastPollMs = 0, lastPeakMs = 0, lastClickMs = 0;
  uint32_t lastHash = cwTextHash();
  bool lastBlink = false;
  bool done = false, touchWas = false, dragSpec = false;

  while (!done) {
    cwDec.poll();
    const uint32_t now = millis();
    remoteDecoderPoll(&done, 2);

    if (!cwSpecReady && cwDec.calibrated()) {
      rttySp.setup(cwDec.sampleRate(), 300.0f, 3000.0f);
      cwSpecReady = true;
    }
    if (now - lastPeakMs > 300) {
      lastPeakMs  = now;
      cwPeakShown = cwPeakAbs;
      cwPeakAbs   = 0;
    }

    if (encoderCount != 0) {
      const int dir = (encoderCount > 0) ? 1 : -1;
      encoderCount = 0;
      cwDec.nudgePitch((int16_t)(dir * ((now - lastClickMs < 80) ? 25 : 5)));
      lastClickMs = now;
      cwRefreshPresets();
    }

    if (now - lastPollMs >= 20) {
      lastPollMs = now;
      uint16_t tx = 0, ty = 0;
      const bool p = tft.getTouch(&tx, &ty, 350);
      if (p && !touchWas) {
        dragSpec = (ty >= RTTY_SPEC_Y && ty < RTTY_SPEC_Y + RTTY_SPEC_H);
        if (!dragSpec && cwHandleButtons(tx, ty)) done = true;
      }
      if (p && dragSpec) {
        const float f = rttyFofScreenX((int)tx);
        cwDec.setPitch((uint16_t)(f < 0 ? 0 : f + 0.5f));
        cwRefreshPresets();
      }
      if (!p) dragSpec = false;
      touchWas = p;
    }

    if (cwSpecReady && rttySp.ready() && now - lastSpecMs >= 130) {
      lastSpecMs = now;
      rttySp.compute(rttySpecPw);
      float top = 0;
      for (int b = 0; b < rtty::Spectrum::BINS; ++b) {
        rttySpecAvg[b] = rttySpecAvgInit
          ? 0.6f * rttySpecAvg[b] + 0.4f * rttySpecPw[b]
          : rttySpecPw[b];
        const float db = 10.0f * log10f(rttySpecAvg[b] + 1.0f);
        if (db > top) top = db;
      }
      if (top < 75.0f) top = 75.0f;
      rttySpecTop = rttySpecAvgInit ? rttySpecTop + 0.3f * (top - rttySpecTop) : top;
      rttySpecAvgInit = true;
      cwDrawSpectrum();
    } else if (!cwSpecReady && now - lastSpecMs >= 130) {
      lastSpecMs = now;
      cwDrawSpectrum();
    }

    if (now - lastInfoMs >= 200) {
      lastInfoMs = now;
      cwDrawInfo();
    }

    const uint32_t hsh = cwTextHash();
    const bool blink = ((now / 500) & 1) == 0;
    if ((hsh != lastHash || blink != lastBlink) && now - lastTextMs >= 150) {
      lastTextMs = now;
      lastHash   = hsh;
      lastBlink  = blink;
      cwDrawText();
    }

    delay(1);
  }

  cwDec.stop();
  cwDec.setSampleTap(nullptr);
  rttyAdc.stop();

  cwPrefs.begin("cw", false);
  cwPrefs.putUShort("pitch", cwDec.pitch());
  cwPrefs.end();

  {
    uint16_t tx = 0, ty = 0;
    const uint32_t t0 = millis();
    while (tft.getTouch(&tx, &ty, 350) && millis() - t0 < 1500) delay(10);
  }
  encoderCount = 0;
  x = y = 0;
  pressed = false;
  tft.fillScreen(TFT_BLACK);
}

// Switches to full-screen picture view.
void sstvFullEnter() {
  sstvFull = true;
  tft.fillScreen(TFT_BLACK);
  for (int r = 0; r < SSTV_IMG_H; r++) sstvDrawRowFull(r);
}

// Returns to the normal view.
void sstvFullExit() {
  sstvFull = false;
  tft.fillScreen(TFT_BLACK);
  for (int r = 0; r < SSTV_PIC_H; r++) sstvDrawRowView(r);
  sstvDrawButtons();
  sstvHud();
}

// SSTV decoder screen: receives pictures from the audio input until BACK is pressed.
void SstvScreen() {

  remoteSstvResetReq = false;
  remoteSstvModeReq = false;
  tft.fillScreen(TFT_BLACK);
  if (sstvTxQueue) xQueueReset(sstvTxQueue);

  sstvResetDecoder(false);
  sstvFreeImage();
  sstvImg = (uint8_t *)malloc((size_t)SSTV_PIC_W * SSTV_PIC_H);
  if (sstvImg) memset(sstvImg, 0, (size_t)SSTV_PIC_W * SSTV_PIC_H);
  Serial.printf("[sstv] buffer %dx%d RGB332 %s. heap libre=%u, mayor bloque=%u\n",
                SSTV_PIC_W, SSTV_PIC_H, sstvImg ? "reservado" : "SIN MEMORIA",
                (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getMaxAllocHeap());
  if (!sstvImg) {
    sstvText("Sin memoria para la imagen SSTV", 2, 100, 300, TFT_RED, 1);
    delay(2000);
    sstvResetDecoder(false);
    encoderCount = 0;
    x = y = 0;
    pressed = false;
    return;
  }
  sstvInitPal();
  sstvFullInitTables();
  sstvDrawButtons();

  sstvDec.begin();
  sstvDec.start();
  if (!sstvDec.active()) {
    sstvText("Error al iniciar el ADC (GPIO32)", 2, 100, 300, TFT_RED, 1);
    delay(2000);
    sstvResetDecoder(true);
    sstvFreeImage();
    encoderCount = 0;
    x = y = 0;
    pressed = false;
    return;
  }
  encoderCount = 0;
  sstvHud();

  uint32_t lastHud   = millis();
  uint32_t lastHudWeb = millis();   // <-- NUEVO
  uint32_t lastTouch = 0;
  bool     wasDown   = false;
  bool     done      = false;

  remoteSstvSendClear();   // Clear the PC canvas when entering SSTV.

  while (!done) {
    remoteDecoderPoll(&done, 3);
    if (done) break;

    // Has the PC requested RESET?
    if (remoteSstvResetReq) {
      remoteSstvResetReq = false;
      sstvResetDecoder(true);
      sstvClearPicture();
      sstvDec.begin();
      sstvDec.start();
      sstvDrawButton(1, sstvPreferLabel());
      lastHud = 0;
      remoteSstvSendClear();
    }
    if (remoteSstvModeReq) {
      remoteSstvModeReq = false;
      sstvDec.cyclePreferMode();
      sstvDec.start();
      sstvDrawButton(1, sstvPreferLabel());
      lastHud = 0;
    }

    sstvDec.poll();

    // Dibuja como mucho SSTV_LINES_PER_TICK lineas por iteracion y vuelve
    // enseguida a sstvDec.poll(): asi el ADC nunca se queda sin consumir
    // mientras el TFT esta ocupado con pushImage().
    sstv::SstvLine ln;
    int drawn = 0;
    while (drawn < SSTV_LINES_PER_TICK && sstvDec.takeLine(&ln)) {
      sstvBlit(ln);
      // Si la cola TX esta llena, se descarta la copia web (la TFT ya la tiene).
      if (sstvTxQueue) xQueueSend(sstvTxQueue, &ln, 0);
      ++drawn;
    }

    if (encoderCount != 0) {
      int v = si4735.getVolume() + ((encoderCount > 0) ? 1 : -1);
      encoderCount = 0;
      if (v > MaxVOL) v = MaxVOL;
      if (v < MinVOL) v = MinVOL;
      si4735.setVolume(v);
      currentVOL = previousVOL = v;
      lastHud = 0;
    }

    const uint32_t now = millis();
    if (now - lastTouch >= 40) {
      lastTouch = now;
      uint16_t tx = 0, ty = 0;
      const bool down = tft.getTouch(&tx, &ty);
      if (down && !wasDown) {
        if (sstvFull) {
          sstvFullExit();
          lastHud = 0;
        } else if (ty >= SSTV_BTN_Y) {
          const int slot = tx / But_Width;
          if (slot == 0) {
            done = true;
          } else if (slot == 1) {
            sstvDec.cyclePreferMode();
            sstvDec.start();
            sstvDrawButton(1, sstvPreferLabel());
            lastHud = 0;
          } else if (slot == 2) {
            sstvResetDecoder(true);
            sstvClearPicture();
            sstvDec.begin();
            sstvDec.start();
            sstvDrawButton(1, sstvPreferLabel());
            lastHud = 0;
            remoteSstvSendClear();
          } else if (slot == 3) {
            if (sstvImg) sstvFullEnter();
          }
        }
      }
      wasDown = down;
    }

  static uint32_t lastSstvStatus = 0;

    if (!sstvFull && now - lastHud >= 250) {
      lastHud = now;
      sstvHud();                    // TFT a 250 ms
      // El estado a la web solo cada 1 s: no es critico y evita bloquear
      // el main loop si el cliente WS va lento.
      if (now - lastHudWeb >= 1000) {
        lastHudWeb = now;
        remoteSstvSendStatus();
      }
    }
  }

  sstvResetDecoder(true);
  sstvFreeImage();
  remoteSstvResetReq = false;
  remoteSstvModeReq = false;
  Serial.printf("[sstv] estado reiniciado. heap libre=%u, mayor bloque=%u\n",
                (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getMaxAllocHeap());
  encoderCount = 0;
  x = y = 0;
  pressed = false;
}

#define WFX_SL_SCREEN_THRESHOLD_PPM 100.0f
#define WFX_SL_ROWS_PER_TICK 8       // Máximo de filas corregidas en TFT por iteración
#define WFX_WEB_ROW_INTERVAL_MS 200  // Limita el espejo web a 5 filas por segundo.
#define WFX_MANUAL_WEB_TICK_MS 25

#define WFX_SCREEN_SHIFT_SIGN (+1)

#define WFX_SCREEN_SLANT_GAIN 2.3f

static const int kWfxLpm[4] = {60, 90, 120, 240};
static int      wfxLpmIdx = 2;
static int      wfxIocVal = 576;
static bool     wfxAutoMode = true;
static bool     wfxDspReady = false;
static int      wfxTopRow = 0;
static float    wfxLastScreenTrimPpm = 0.0f;
static bool     wfxScreenTrimInit = false;
static bool     wfxSlantActive = false;
static int      wfxSlantCursor = 0;
static char     wfxMsg[48] = "";
static uint32_t wfxMsgUntil = 0;
static bool     wfxInfoDirty = true, wfxBtnDirty = true, wfxSettingsDirty = false;
static uint16_t wfxPeakAbs = 0, wfxPeakShown = 0;
static uint32_t wfxPeakMs = 0;
static uint32_t wfxLastPollMs = 0;
static bool     wfxTouchDown = false;
static bool     wfxWrapDrag = false;
static int      wfxWrapLastX = 0;

// Releases all WeFax memory.
static void wfxFree() {
  delete wfxAdc; wfxAdc = nullptr;
  delete wfxFax; wfxFax = nullptr;
  delete wfxImg; wfxImg = nullptr;
}

// Allocates the WeFax decoder and image buffers; returns false if memory is not available.
static bool wfxAlloc() {
  wfxFree();
  wfxImg = new (std::nothrow) WfxImage;
  wfxFax = new (std::nothrow) wefax::Decoder();
  wfxAdc = new (std::nothrow) wefax::AdcTap();
  if (!wfxImg || !wfxFax || !wfxAdc) {
    wfxFree();
    return false;
  }
  memset(wfxImg, 0, sizeof(WfxImage));
  return true;
}

// Shows a temporary message in the info line.
static void wfxShowMsg(const char *m) {
  strncpy(wfxMsg, m, sizeof(wfxMsg) - 1);
  wfxMsg[sizeof(wfxMsg) - 1] = 0;
  wfxMsgUntil = millis() + 3000;
  wfxInfoDirty = true;
}

// Loads the WeFax settings from flash.
static void wfxLoadSettings() {
  Preferences p;
  p.begin("wefax", true);
  wfxAutoMode = p.getBool("auto", true);
  p.end();
  wfxLpmIdx = 2;
  wfxIocVal = 576;
}

// Saves the WeFax settings to flash.
static void wfxSaveSettings() {
  Preferences p;
  p.begin("wefax", false);
  p.putBool("auto", wfxAutoMode);
  p.end();
  wfxSettingsDirty = false;
}

// Sends the current settings to the decoder.
static void wfxApplyFaxSettings() {
  wfxFax->setLpm(kWfxLpm[wfxLpmIdx]);
  wfxFax->setIoc(wfxIocVal);
  wfxFax->setAuto(wfxAutoMode);
}

// Left edge of button i in the bottom row.
static int wfxBtnX(int i) { return (i * 320) / WFX_GRID; }

// Draws one WeFax button.
static void wfxDrawBtn(int i, const char *label, bool active, uint16_t colActive) {
  const int bx = wfxBtnX(i);
  const int bw = ((i == WFX_BACK_ID) ? 320 : wfxBtnX(i + 1)) - bx;
  const uint16_t bg = active ? colActive : C_PANEL;
  tft.fillRoundRect(bx + 1, WFX_BTN_Y, bw - 2, WFX_BTN_H, 3, bg);
  tft.drawRoundRect(bx + 1, WFX_BTN_Y, bw - 2, WFX_BTN_H, 3, active ? colActive : C_GRID);
  tft.setTextColor(active ? TFT_BLACK : C_WHITE, bg);
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextDatum(MC_DATUM);
  tft.drawString(label, bx + bw / 2, WFX_BTN_Y + WFX_BTN_H / 2 + 1);
}

// Draws all WeFax buttons.
static void wfxDrawButtons() {
  char b[8];
  wfxDrawBtn(0, wfxAutoMode ? "AUTO" : "MAN", wfxAutoMode, C_GREEN);
  snprintf(b, sizeof(b), "%d", wfxDspReady ? wfxFax->lpm() : kWfxLpm[wfxLpmIdx]);
  wfxDrawBtn(1, b, false, C_CYAN);
  snprintf(b, sizeof(b), "%d", wfxDspReady ? wfxFax->ioc() : wfxIocVal);
  wfxDrawBtn(2, b, false, C_CYAN);
  const wefax::Decoder::State st = wfxFax->state();
  const bool rx = (st == wefax::Decoder::WAIT_SYNC || st == wefax::Decoder::STARTTONE ||
                   st == wefax::Decoder::PHASING || st == wefax::Decoder::IMAGE);
  wfxDrawBtn(3, rx ? "STOP" : "START", rx, C_RED);
  wfxDrawBtn(4, "CLR", false, C_YELLOW);
  wfxDrawBtn(WFX_BACK_ID, "BACK", false, C_GREEN);
  wfxBtnDirty = false;
}

// Reads a 5-bit grey pixel from the packed image and expands it to 8-bit grey.
static inline uint8_t wfxGetGray5(int row, int col) {
  const uint16_t bitPos = (uint16_t)col * 5U;
  const uint16_t bytePos = bitPos >> 3;
  const uint8_t shift = bitPos & 7U;
  uint16_t word = wfxImg->gray[row][bytePos];
  if (shift > 3) word |= (uint16_t)wfxImg->gray[row][bytePos + 1] << 8;
  const uint8_t q = (uint8_t)((word >> shift) & 0x1F);
  return (uint8_t)(((uint16_t)q * 255U + 15U) / 31U);
}

// Writes an 8-bit grey pixel as 5-bit packed grey.
static inline void wfxSetGray5(int row, int col, uint8_t gray) {
  const uint8_t q = (uint8_t)(((uint16_t)gray * 31U + 127U) / 255U);
  const uint16_t bitPos = (uint16_t)col * 5U;
  const uint16_t bytePos = bitPos >> 3;
  const uint8_t shift = bitPos & 7U;
  uint16_t word = wfxImg->gray[row][bytePos];
  if (shift > 3) word |= (uint16_t)wfxImg->gray[row][bytePos + 1] << 8;
  const uint16_t mask = (uint16_t)0x1F << shift;
  word = (uint16_t)((word & ~mask) | ((uint16_t)q << shift));
  wfxImg->gray[row][bytePos] = (uint8_t)(word & 0xFF);
  if (shift > 3) wfxImg->gray[row][bytePos + 1] = (uint8_t)(word >> 8);
}

// Draws one stored row on the screen.
static void wfxDrawGrayRow(int screenY, int rowIndex) {
  for (int c = 0; c < wefax::COLS; ++c) wfxImg->rowRgb[c] = wfxImg->pal[wfxGetGray5(rowIndex, c)];
  tft.pushImage(0, screenY, wefax::COLS, 1, wfxImg->rowRgb);
}

// Stores a received row and draws it.
static void wfxDrawIncomingRow(int screenY, const uint8_t *px) {
  if (screenY < WFX_IMG_Y || screenY >= WFX_IMG_Y + WFX_IMG_H) return;
  const int i = screenY - WFX_IMG_Y;

  for (int c = 0; c < wefax::COLS; ++c) wfxSetGray5(i, c, px[c]);
  wfxDrawGrayRow(screenY, i);
  wfxImg->rowTrim[i] = wfxFax->trimPpm() + wfxFax->autoTrimPpm();
  wfxImg->rowRem[i] = 0.0f;
  wfxImg->rowHas[i] = true;
  wfxRowDirty[i] = true;
}

static void wfxPumpAudio();

// Shifts one stored row horizontally (slant correction).
static void wfxShiftScreenRow(int sy, int dx) {
  if (dx == 0 || sy < WFX_IMG_Y || sy >= WFX_IMG_Y + WFX_IMG_H) return;

  const int cols = wefax::COLS;
  const int i = sy - WFX_IMG_Y;

  uint8_t tmp[wefax::COLS];
  uint32_t graySum = 0;
  for (int c = 0; c < cols; ++c) {
    tmp[c] = wfxGetGray5(i, c);
    graySum += tmp[c];
  }
  const uint8_t fillGray = (uint8_t)(graySum / (uint32_t)cols);

  if (dx >= cols || dx <= -cols) {
    for (int c = 0; c < cols; ++c) wfxSetGray5(i, c, fillGray);
  } else if (dx > 0) {
    memmove(tmp + dx, tmp, (size_t)(cols - dx));
    memset(tmp, fillGray, (size_t)dx);
    for (int c = 0; c < cols; ++c) wfxSetGray5(i, c, tmp[c]);
  } else {
    const int left = -dx;
    memmove(tmp, tmp + left, (size_t)(cols - left));
    memset(tmp + cols - left, fillGray, (size_t)left);
    for (int c = 0; c < cols; ++c) wfxSetGray5(i, c, tmp[c]);
  }
  wfxDrawGrayRow(sy, i);
}

// Rotates all stored rows horizontally.
static void wfxWrapImageColumns(int dx) {
  if (dx == 0) return;

  const int cols = wefax::COLS;
  const int shift = ((dx % cols) + cols) % cols;
  if (shift == 0) return;

  uint8_t tmp[wefax::COLS];
  for (int r = 0; r < WFX_IMG_H; ++r) {
    for (int c = 0; c < cols; ++c) tmp[c] = wfxGetGray5(r, c);
    for (int c = 0; c < cols; ++c) wfxSetGray5(r, (c + shift) % cols, tmp[c]);
    wfxImg->rowRem[r] = 0.0f;
  }
  for (int r = 0; r < WFX_IMG_H; ++r) {
    wfxDrawGrayRow(WFX_IMG_Y + r, r);
  }
  if (wsWefaxActive && wsServer.connectedClients() > 0) wsWefaxWrapPending += (int16_t)dx;
}

// Applies the slant correction incrementally so the audio DMA loop never starves.
static void wfxUpdateScreenSlantCorrection() {
  if (!wfxDspReady || (wfxFax->state() != wefax::Decoder::IMAGE &&
                       wfxFax->state() != wefax::Decoder::STOPPED)) return;

  const float current = wfxFax->trimPpm() + wfxFax->autoTrimPpm();
  if (!wfxScreenTrimInit) {
    wfxLastScreenTrimPpm = current;
    wfxScreenTrimInit = true;
    wfxSlantActive = false;
    wfxSlantCursor = 0;
    return;
  }

  if (fabsf(current - wfxLastScreenTrimPpm) >= WFX_SL_SCREEN_THRESHOLD_PPM) {
    wfxLastScreenTrimPpm = current;
    wfxSlantActive = true;
    wfxSlantCursor = 0;
    if (wsWefaxActive && wsServer.connectedClients() > 0) {
      wsWefaxSlantPending = true;
    }
  }

  if (!wfxSlantActive) return;

  int redrawn = 0;
  while (wfxSlantCursor < WFX_IMG_H) {
    const int i = wfxSlantCursor++;
    if (!wfxImg->rowHas[i]) continue;

    const int logicalRow = wfxTopRow + i;
    const int ageRows = wfxMaxRow - logicalRow;
    if (ageRows <= 0) {
      wfxImg->rowTrim[i] = wfxLastScreenTrimPpm;
      continue;
    }

    const float dPpm = wfxLastScreenTrimPpm - wfxImg->rowTrim[i];
    wfxImg->rowTrim[i] = wfxLastScreenTrimPpm;
    wfxImg->rowRem[i] += WFX_SCREEN_SHIFT_SIGN * WFX_SCREEN_SLANT_GAIN * dPpm * 1.0e-6f *
                         (float)ageRows * (float)wefax::COLS / 0.4f;
    const int dx = (int)lroundf(wfxImg->rowRem[i]);
    if (dx != 0) {
      wfxShiftScreenRow(WFX_IMG_Y + i, dx);
      wfxImg->rowRem[i] -= (float)dx;
      if (++redrawn >= WFX_SL_ROWS_PER_TICK) break;
    }
  }

  if (wfxSlantCursor >= WFX_IMG_H) {
    wfxSlantActive = false;
  }
}

// Clears the image area and its buffer.
static void wfxClearImageArea() {
  tft.fillRect(0, WFX_IMG_Y, 320, WFX_IMG_H, TFT_BLACK);
  memset(wfxImg->gray, 0, sizeof(wfxImg->gray));
  wfxMaxRow = -1;
  wfxTopRow = 0;
  const float cur = wfxFax->trimPpm() + wfxFax->autoTrimPpm();
  for (int i = 0; i < WFX_IMG_H; ++i) {
    wfxImg->rowTrim[i] = cur;
    wfxImg->rowRem[i] = 0.0f;
    wfxImg->rowHas[i] = false;
  }
  wfxLastScreenTrimPpm = cur;
  wfxScreenTrimInit = true;
  wfxSlantActive = false;
  wfxSlantCursor = 0;

  // The browser clear is deferred and never performs network I/O in the START/CLR path.
  memset(wfxRowDirty, 0, sizeof(wfxRowDirty));
  if (wsWefaxActive) {
    wsWefaxClearPending = true;
    wsWefaxInfoPending = true;
    wsWefaxNeedFullSync = false;
    wsWefaxSlantPending = false;
    wsWefaxWrapPending = 0;
    wsWefaxScrollPending = 0;
    wsWefaxNextRow = 0;
  }
}

// Scrolls the image up one row when the picture is taller than the area.
static void wfxScrollImageUpOneRow() {

  memmove(wfxImg->gray[0], wfxImg->gray[1], (size_t)(WFX_IMG_H - 1) * sizeof(wfxImg->gray[0]));
  memset(wfxImg->gray[WFX_IMG_H - 1], 0, sizeof(wfxImg->gray[WFX_IMG_H - 1]));
  for (int i = 0; i < WFX_IMG_H - 1; ++i) {
    wfxDrawGrayRow(WFX_IMG_Y + i, i);
    if ((i & 31) == 31) wfxPumpAudio();
  }
  for (int i = 0; i < WFX_IMG_H - 1; ++i) {
    wfxImg->rowTrim[i] = wfxImg->rowTrim[i + 1];
    wfxImg->rowRem[i] = wfxImg->rowRem[i + 1];
    wfxImg->rowHas[i] = wfxImg->rowHas[i + 1];
  }
  memmove(wfxRowDirty, wfxRowDirty + 1, (WFX_IMG_H - 1) * sizeof(wfxRowDirty[0]));
  wfxImg->rowHas[WFX_IMG_H - 1] = false;
  wfxImg->rowRem[WFX_IMG_H - 1] = 0.0f;
  wfxImg->rowTrim[WFX_IMG_H - 1] = wfxFax->trimPpm() + wfxFax->autoTrimPpm();
  wfxRowDirty[WFX_IMG_H - 1] = true;
  if (wfxSlantActive && wfxSlantCursor > 0) --wfxSlantCursor;
  if (wsWefaxActive && wsServer.connectedClients() > 0) ++wsWefaxScrollPending;
  tft.fillRect(0, WFX_IMG_Y + WFX_IMG_H - 1, 320, 1, TFT_BLACK);
}
// Encodes one row from the original contiguous 5-bit image buffer for the browser.
static bool wefaxSendRow(int y) {
  if (!wfxImg || y < 0 || y >= WFX_IMG_H || wsServer.connectedClients() <= 0) return false;
  static const char HEX_DIGITS[] = "0123456789abcdef";
  static char line[712];
  long tr = lroundf(wfxImg->rowTrim[y]);
  if (tr > 32767L) tr = 32767L;
  if (tr < -32767L) tr = -32767L;
  int pos = snprintf(line, sizeof(line), "@WEFAX LN %d %ld ", y, tr);
  if (pos < 0 || pos + wefax::COLS * 2 + 1 >= (int)sizeof(line)) return false;
  for (int x = 0; x < wefax::COLS; ++x) {
    const uint8_t g = wfxGetGray5(y, x);
    line[pos++] = HEX_DIGITS[g >> 4];
    line[pos++] = HEX_DIGITS[g & 0x0F];
  }
  line[pos++] = '\n';
  return wsBroadcastRaw(line, (size_t)pos, 0);
}

// Streams dirty rows and compact slant/scroll/wrap commands to the browser.
static void wefaxWebTick() {
  if (!wsWefaxActive || !wfxImg || !wfxFax) return;

  if (wsServer.connectedClients() <= 0) return;

  if (wsWefaxNeedFullSync) {
    for (int i = 0; i < WFX_IMG_H; ++i) wfxRowDirty[i] = wfxImg->rowHas[i];
    wsWefaxInfoPending = true;
    wsWefaxScrollPending = 0;
    wsWefaxSlantPending = false;
    wsWefaxWrapPending = 0;
    wsWefaxNextRow = 0;
    wsWefaxNeedFullSync = false;
  }

  static uint32_t lastSendMs = 0;
  const uint32_t now = millis();
  if (now - lastSendMs < WFX_WEB_ROW_INTERVAL_MS) return;

  if (wsWefaxClearPending) {
    static const char clear[] = "@WEFAX CLR\n";
    if (!wsBroadcastRaw(clear, sizeof(clear) - 1, 0)) return;
    wsWefaxClearPending = false;
    wsWefaxSlantPending = false;
    wsWefaxWrapPending = 0;
    lastSendMs = now;
    return;
  }
  if (wsWefaxInfoPending) {
    char start[48];
    const float tr = wfxScreenTrimInit ? wfxLastScreenTrimPpm : (wfxFax->trimPpm() + wfxFax->autoTrimPpm());
    const int n = snprintf(start, sizeof(start), "@WEFAX ST %d %d %.1f %d %d\n",
                           wefax::COLS, WFX_IMG_H, tr, wfxTopRow, wfxMaxRow);
    if (n <= 0 || !wsBroadcastRaw(start, (size_t)n, 0)) return;
    wsWefaxInfoPending = false;
    lastSendMs = now;
    return;
  }
  if (wsWefaxScrollPending) {
    static const char up[] = "@WEFAX UP\n";
    if (!wsBroadcastRaw(up, sizeof(up) - 1, 0)) return;
    --wsWefaxScrollPending;
    lastSendMs = now;
    return;
  }
  if (wsWefaxSlantPending) {
    char sl[48];
    const int n = snprintf(sl, sizeof(sl), "@WEFAX SL %.1f %d %d\n",
                           wfxLastScreenTrimPpm, wfxMaxRow, wfxTopRow);
    if (n <= 0 || !wsBroadcastRaw(sl, (size_t)n, 0)) return;
    wsWefaxSlantPending = false;
    lastSendMs = now;
    return;
  }
  if (wsWefaxWrapPending != 0) {
    char wr[28];
    const int n = snprintf(wr, sizeof(wr), "@WEFAX WR %d\n", (int)wsWefaxWrapPending);
    if (n <= 0 || !wsBroadcastRaw(wr, (size_t)n, 0)) return;
    wsWefaxWrapPending = 0;
    lastSendMs = now;
    return;
  }

  // Enviar la fila más reciente primero (para que la imagen viva se actualice cuanto antes)
  const int latestY = wfxMaxRow - wfxTopRow;
  if (latestY >= 0 && latestY < WFX_IMG_H && wfxRowDirty[latestY]) {
    if (wefaxSendRow(latestY)) {
      wfxRowDirty[latestY] = false;
      wsWefaxNextRow = (uint16_t)((latestY + 1) % WFX_IMG_H);
      lastSendMs = now;
    }
    return; // Solo una fila por tick
  }

  // Si no hay fila reciente pendiente, enviamos como máximo 1 fila pendiente por tick
  for (int k = 0; k < WFX_IMG_H; ++k) {
    const int y = (wsWefaxNextRow + k) % WFX_IMG_H;
    if (!wfxRowDirty[y]) continue;
    if (wefaxSendRow(y)) {
      wfxRowDirty[y] = false;
      wsWefaxNextRow = (uint16_t)((y + 1) % WFX_IMG_H);
      lastSendMs = now;
    }
    break;
  }
}


// Callback: a new image row has been decoded.
static void wfxOnRow(const wefax::RowMsg &m) {
  const int ry = (int)m.y;
  if (wfxMaxRow < 0) {
    wfxMaxRow = ry;
    wfxTopRow = ry;
  } else if (ry > wfxMaxRow) {
    while (ry - wfxTopRow >= WFX_IMG_H) {
      wfxScrollImageUpOneRow();
      ++wfxTopRow;
    }
    wfxMaxRow = ry;
  }
  if (ry < wfxTopRow) return;
  wfxDrawIncomingRow(WFX_IMG_Y + (ry - wfxTopRow), m.px);
}

// Draws the info line (state, speed, IOC, slant).
static void wfxDrawInfo() {
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextDatum(TL_DATUM);
  char b[64];
  using D = wefax::Decoder;

  uint16_t col = C_WHITE;
  if (!wfxDspReady) {
    snprintf(b, sizeof(b), "Midiendo la frecuencia real del ADC...");
    col = C_YELLOW;
  } else if (millis() < wfxMsgUntil) {
    snprintf(b, sizeof(b), "%s", wfxMsg);
    col = C_YELLOW;
  } else {
    switch (wfxFax->state()) {
      case D::IDLE:
        snprintf(b, sizeof(b), "ESPERA  %s  LPM %d  IOC %d", wfxAutoMode ? "auto" : "manual", wfxFax->lpm(), wfxFax->ioc());
        col = C_GREY;
        break;
      case D::STARTTONE:
        snprintf(b, sizeof(b), "TONO DE INICIO  IOC %d", wfxFax->ioc());
        col = C_CYAN;
        break;
      case D::WAIT_SYNC:
        snprintf(b, sizeof(b), "MANUAL: ESPERANDO FASADO  LPM %d IOC %d", wfxFax->lpm(), wfxFax->ioc());
        col = C_YELLOW;
        break;
      case D::PHASING:
        snprintf(b, sizeof(b), "FASADO %d lin   LPM %d  IOC %d", wfxFax->phasingLines(), wfxFax->lpm(), wfxFax->ioc());
        col = C_YELLOW;
        break;
      case D::IMAGE:
        snprintf(b, sizeof(b), "IMAGEN lin %lu fila %d  LPM %d IOC %d", (unsigned long)wfxFax->imageLines(), wfxFax->currentRow() + 1,
                 wfxFax->lpm(), wfxFax->ioc());
        col = C_GREEN;
        break;
      default:
        snprintf(b, sizeof(b), "FIN  %lu lineas", (unsigned long)wfxFax->imageLines());
        col = C_CYAN;
        break;
    }
  }
  tft.setTextColor(col, C_BG);
  tft.setTextPadding(320);
  tft.drawString(b, 2, WFX_INFO_Y);

  tft.setTextColor(C_GREY, C_BG);
  tft.setTextPadding(250);
  if (wfxDspReady && (wfxFax->state() == D::PHASING || wfxFax->state() == D::IMAGE || wfxFax->state() == D::STOPPED)) {
    snprintf(b, sizeof(b), "N%.0f B%.0f Hz  AFC%+.0f  SL%+.0f ppm", wfxFax->blackHz(), wfxFax->whiteHz(), wfxFax->afcHz(),
             wfxFax->trimPpm() + wfxFax->autoTrimPpm());
  } else if (wfxDspReady) {
    snprintf(b, sizeof(b), "f=%.0f Hz  tonos %.2f %.2f %.2f  pulsos %d", wfxFax->freqHz(), wfxFax->toneRho(0), wfxFax->toneRho(2),
             wfxFax->toneRho(1), wfxFax->pulseEvents());
  } else {
    snprintf(b, sizeof(b), "f=-- Hz");
  }
  tft.drawString(b, 2, WFX_INFO_Y + 10);

  tft.setTextPadding(66);
  const int lvl = min(100, (int)(wfxPeakShown * 100UL / 2048UL));
  if (wfxPeakShown > 1900) {
    tft.setTextColor(C_RED, C_BG);
    tft.drawString("SATURA", 254, WFX_INFO_Y + 10);
  } else {
    tft.setTextColor(C_GREY, C_BG);
    snprintf(b, sizeof(b), "NIV %d%%", lvl);
    tft.drawString(b, 254, WFX_INFO_Y + 10);
  }
  tft.setTextPadding(0);
  wfxInfoDirty = false;
}

// Executes a button; returns true when BACK is pressed.
static bool wfxButtonAction(int id) {
  using D = wefax::Decoder;
  if (id == WFX_BACK_ID) return true;
  if (id == 0) {
    wfxAutoMode = !wfxAutoMode;
    wfxFax->setAuto(wfxAutoMode);
    wfxSettingsDirty = true;
    wfxShowMsg(wfxAutoMode ? "AUTO: detecta inicio, LPM y fase" : "MANUAL: usa START y los ajustes");
  } else if (id == 1) {
    wfxLpmIdx = (wfxLpmIdx + 1) % 4;
    wfxFax->setLpm(kWfxLpm[wfxLpmIdx]);
    wfxSettingsDirty = true;
  } else if (id == 2) {
    wfxIocVal = (wfxIocVal == 576) ? 288 : 576;
    wfxFax->setIoc(wfxIocVal);
    wfxSettingsDirty = true;
  } else if (id == 3) {
    const D::State st = wfxFax->state();
    if (st == D::WAIT_SYNC || st == D::PHASING || st == D::IMAGE || st == D::STARTTONE) {
      wfxFax->stopRx();
      wfxShowMsg("Recepcion parada");
    } else {
      wfxFax->setLpm(kWfxLpm[wfxLpmIdx]);
      wfxFax->setIoc(wfxIocVal);
      wfxFax->startManual();
      wfxClearImageArea();
      wfxShowMsg("MANUAL: esperando los pulsos de fasado");
    }
  } else if (id == 4) {
    wfxFax->clearImage();
    wfxFax->resetTrim();
    wfxClearImageArea();
    wfxShowMsg("Imagen borrada; SL=0 ppm");
  }
  wfxBtnDirty = wfxInfoDirty = true;
  return false;
}

// Sends the current WeFax controls and decoder state to the browser.
static void wfxSendWebControlStatus() {
  if (!wsWefaxActive || wsServer.connectedClients() <= 0 || !wfxFax) return;
  using D = wefax::Decoder;
  static uint32_t lastMs = 0;
  const uint32_t now = millis();
  if (now - lastMs < 500) return;
  lastMs = now;
  char b[80];
  snprintf(b, sizeof(b), "%u %d %d %u %u %u",
           wfxAutoMode ? 1u : 0u,
           wfxDspReady ? wfxFax->lpm() : kWfxLpm[wfxLpmIdx],
           wfxDspReady ? wfxFax->ioc() : wfxIocVal,
           (wfxFax->state() == D::IMAGE || wfxFax->state() == D::WAIT_SYNC || wfxFax->state() == D::STARTTONE) ? 1u : 0u,
           wfxFax->state() == D::STOPPED ? 1u : 0u,
           wfxFax->state() == D::PHASING ? 1u : 0u);
  char packet[112];
  const int n = snprintf(packet, sizeof(packet), "@WEFAX CTL %s\n", b);
  if (n > 0) wsBroadcastRaw(packet, (size_t)n, 0);
}

// Rotary encoder adjusts the slant.
static void wfxRotarySlant() {
  if (encoderCount == 0) return;
  const float d = (encoderCount > 0) ? 10.0f : -10.0f;
  encoderCount = 0;
  wfxFax->trim(d);
  char m[32];
  snprintf(m, sizeof(m), "Inclinacion: %+.0f ppm", wfxFax->trimPpm());
  wfxShowMsg(m);
}

// Polls the touch screen and handles the buttons.
static bool wfxHandleTouch() {
  const uint32_t now = millis();
  if (now - wfxLastPollMs < 25) return false;
  wfxLastPollMs = now;
  uint16_t tx = 0, ty = 0;
  const bool p = tft.getTouch(&tx, &ty, 350);
  if (p && !wfxTouchDown) {
    wfxTouchDown = true;
    wfxWrapDrag = false;
    wfxWrapLastX = (int)tx;

    if (ty >= WFX_BTN_Y) {
      int id = (int)tx * WFX_GRID / 320;
      if (id > WFX_BACK_ID) id = WFX_BACK_ID;
      if (wfxButtonAction(id)) return true;
    } else if (ty >= WFX_IMG_Y && ty < WFX_IMG_Y + WFX_IMG_H) {

      if (wfxFax->state() == wefax::Decoder::STOPPED) {
        wfxWrapDrag = true;
        wfxShowMsg("WRAP H: arrastra horizontalmente");
      } else if (wfxFax->state() == wefax::Decoder::IMAGE ||
                 wfxFax->state() == wefax::Decoder::PHASING) {
        wfxFax->shiftPhaseCols((int)tx);
        char m[40];
        snprintf(m, sizeof(m), "Fase ajustada: borde en columna %d", (int)tx);
        wfxShowMsg(m);
      }
    }
  }

  if (p && wfxTouchDown && wfxWrapDrag && wfxFax->state() == wefax::Decoder::STOPPED) {
    const int dx = (int)tx - wfxWrapLastX;
    if (abs(dx) >= 2) {
      wfxWrapImageColumns(dx);
      wfxWrapLastX = (int)tx;
    }
    return false;
  }

  if (!p) {
    wfxTouchDown = false;
    wfxWrapDrag = false;
  }
  return false;
}

// Configures the decoder for the given sample rate.
static void wfxInitDsp(float fs) {
  wfxFax->setSampleRate(fs);
  wfxFax->reset();
  wfxApplyFaxSettings();
  wfxDspReady = true;
  wfxInfoDirty = true;
  Serial.printf("[wefax] DSP listo a fs=%.0f Hz\n", fs);
}

// Moves audio samples from the ADC buffer into the decoder.
static void wfxPumpAudio() {
  int16_t s;
  uint16_t n = 0;
  const uint32_t t0 = millis();
  while (n < 2000 && wfxAdc->pop(&s)) {
    if (!wfxDspReady) wfxInitDsp(wfxAdc->fs());
    const uint16_t a = (uint16_t)(s < 0 ? -s : s);
    if (a > wfxPeakAbs) wfxPeakAbs = a;
    wfxFax->process((float)s);
    ++n;
    if ((n & 255) == 0 && millis() - t0 > 15) break;
  }
  if (millis() - wfxPeakMs > 300) {
    wfxPeakShown = wfxPeakAbs;
    wfxPeakAbs = 0;
    wfxPeakMs = millis();
    wfxInfoDirty = true;
  }
}

// WeFax decoder screen: runs until BACK; memory is allocated on entry and freed on exit.
void WefaxScreen() {
  using D = wefax::Decoder;
  const bool ownRemoteSession = (remoteDecoder != 4);
  if (ownRemoteSession) {
    remoteDecoder = 4;
    remoteDecoderExit = false;
    remoteReply("DEC", "WEFAX");
  }
  wsWefaxActive = true;
  remoteWfxActionReq = -1;
  remoteWfxPhaseReq = -1;
  remoteWfxWrapReq = 0;
  wsWefaxInfoPending = true;
  wsWefaxNeedFullSync = false;
  wsWefaxClearPending = false;
  wsWefaxSlantPending = false;
  wsWefaxWrapPending = 0;
  wsWefaxScrollPending = 0;
  wsWefaxNextRow = 0;
  wfxSlantActive = false;
  wfxSlantCursor = 0;

  tft.fillScreen(TFT_BLACK);
  tft.setTextFont(1);
  tft.setTextSize(1);
  tft.setTextDatum(MC_DATUM);
  tft.setTextPadding(0);
  tft.setTextColor(C_YELLOW, TFT_BLACK);

  if (!wfxAlloc()) {
    Serial.printf("[wefax] sin memoria: heap libre=%u, mayor bloque=%u\n",
                  (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getMaxAllocHeap());
    tft.drawString("WEFAX: memoria insuficiente", 160, 120);
    delay(2000);
    tft.fillScreen(TFT_BLACK);
    wsWefaxActive = false;
    wsWefaxInfoPending = wsWefaxNeedFullSync = wsWefaxClearPending = wsWefaxSlantPending = false;
    wsWefaxWrapPending = 0;
    if (ownRemoteSession) { remoteDecoder = 0; remoteDecoderExit = false; remoteReply("DEC", "OFF"); }
    encoderCount = 0;
    x = y = 0;
    pressed = false;
    return;
  }
  Serial.printf("[wefax] memoria reservada. heap libre=%u, mayor bloque=%u\n",
                (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getMaxAllocHeap());

  for (int g = 0; g < 256; ++g) {
    const uint16_t c = tft.color565(g, g, g);
    wfxImg->pal[g] = (uint16_t)((c >> 8) | (c << 8));
  }

  wfxLoadSettings();
  wfxDspReady = false;
  wfxMsg[0] = 0;
  wfxMsgUntil = 0;
  wfxPeakAbs = wfxPeakShown = 0;
  wfxPeakMs = 0;
  wfxSettingsDirty = false;
  wfxInfoDirty = wfxBtnDirty = true;
  wfxLastPollMs = 0;
  wfxTouchDown = true;
  wfxWrapDrag = false;

  tft.fillScreen(C_BG);
  wfxClearImageArea();
  wfxDrawButtons();
  wfxDrawInfo();

  if (!wfxAdc->start()) {
    wfxShowMsg("ERROR: no arranca el ADC por I2S");
    wfxDrawInfo();
    delay(2000);
    wfxFree();
    tft.fillScreen(TFT_BLACK);
    wsWefaxActive = false;
    wsWefaxInfoPending = wsWefaxNeedFullSync = wsWefaxClearPending = wsWefaxSlantPending = false;
    wsWefaxWrapPending = 0;
    wsWefaxScrollPending = 0;
    if (ownRemoteSession) { remoteDecoder = 0; remoteDecoderExit = false; remoteReply("DEC", "OFF"); }
    encoderCount = 0;
    x = y = 0;
    pressed = false;
    return;
  }
  encoderCount = 0;
  Serial.println(F("[wefax] listo"));

  uint32_t lastInfoMs = 0, lastLogMs = 0;
  // In MANUAL image reception the normal remotePoll() is deliberately skipped
  // to keep the audio loop responsive.  Keep the WebSocket server serviced
  // independently, otherwise wsServer.loop() stops running as soon as IMAGE
  // starts and the browser connection eventually becomes unresponsive.
  uint32_t lastManualWebTickMs = 0;
  D::State lastState = D::IDLE;
  bool done = false;

  while (!done) {
    wfxPumpAudio();
    wfxUpdateScreenSlantCorrection();
    wfxRotarySlant();
    if (wfxHandleTouch()) { done = true; break; }

    // Apply browser controls here, in the decoder loop, never in the WebSocket callback.
    if (remoteWfxActionReq >= 0) {
      const int action = remoteWfxActionReq;
      remoteWfxActionReq = -1;
      if (wfxButtonAction(action)) { done = true; break; }
    }
    if (remoteWfxPhaseReq >= 0) {
      const int phaseCol = remoteWfxPhaseReq;
      remoteWfxPhaseReq = -1;
      if (wfxFax->state() == D::IMAGE || wfxFax->state() == D::PHASING) {
        wfxFax->shiftPhaseCols(phaseCol);
        wfxShowMsg("Fase ajustada desde web");
      }
    }
    if (remoteWfxWrapReq != 0) {
      const int wrapDx = remoteWfxWrapReq;
      remoteWfxWrapReq = 0;
      if (wfxFax->state() == D::STOPPED) wfxWrapImageColumns(wrapDx);
    }

    wefax::RowMsg m;
    int guard = 0;
    while (guard++ < 8 && wfxFax->takeRow(&m)) wfxOnRow(m);

    wefaxWebTick();
    wfxSendWebControlStatus();
    const bool manualRealtime = (!wfxAutoMode && wfxFax->state() == D::IMAGE);
    if (!manualRealtime) {
      // remotePoll() already calls webTick(), then handles Serial commands.
      remotePoll();
      remoteStatusTick();
    } else {
      // Do not parse Serial or send periodic status while protecting the
      // real-time manual decoder, but continue servicing HTTP/WebSocket.
      // This is needed for incoming DEC OFF commands, heartbeat and socket RX.
      const uint32_t webNow = millis();
      if (webNow - lastManualWebTickMs >= WFX_MANUAL_WEB_TICK_MS) {
        lastManualWebTickMs = webNow;
        webTick();
      }
    }

    // Check this in both modes: a WebSocket DEC OFF is received by webTick().
    if (remoteDecoderExit) {
      remoteDecoderExit = false;
      done = true;
      break;
    }

    const uint32_t now = millis();
    if (wfxFax->state() != lastState) {
      static const char *kNames[6] = {"ESPERA", "TONO_INICIO", "FASADO", "IMAGEN", "FIN", "MANUAL_WAIT_SYNC"};
      lastState = wfxFax->state();
      wfxBtnDirty = wfxInfoDirty = true;
      Serial.printf("[wefax] %s  lpm=%d ioc=%d T=%.5f s  negro=%.0f blanco=%.0f Hz  lineas=%lu  fs=%.0f\n", kNames[(int)lastState],
                    wfxFax->lpm(), wfxFax->ioc(), wfxFax->periodS(), wfxFax->blackHz(), wfxFax->whiteHz(),
                    (unsigned long)wfxFax->imageLines(), wfxFax->sampleRateUsed());
    }
    if (wfxDspReady && now - lastLogMs > 10000) {
      lastLogMs = now;
      Serial.printf("[wefax] estado=%d f=%.0f Hz tonos(300/675/450)=%.2f/%.2f/%.2f pulsos=%d lineas=%lu T=%.5f trim=%+.0f/%+.0f ppm nivel=%u\n",
                    (int)wfxFax->state(), wfxFax->freqHz(), wfxFax->toneRho(0), wfxFax->toneRho(2), wfxFax->toneRho(1),
                    wfxFax->pulseEvents(), (unsigned long)wfxFax->imageLines(), wfxFax->periodS(), wfxFax->trimPpm(),
                    wfxFax->autoTrimPpm(), (unsigned)wfxPeakShown);
    }
    if (wfxBtnDirty) wfxDrawButtons();
    if (wfxInfoDirty && now - lastInfoMs >= 200) {
      wfxDrawInfo();
      lastInfoMs = now;
    }
    delay(1);
  }

  wfxAdc->stop();
  wfxFax->resetTrim();
  if (wfxSettingsDirty) wfxSaveSettings();
  if (wsServer.connectedClients() > 0) {
    static const char clearMsg[] = "@WEFAX CLR\n";
    wsBroadcastRaw(clearMsg, sizeof(clearMsg) - 1, pdMS_TO_TICKS(5));
  }
  wsWefaxActive = false;
  remoteWfxActionReq = -1;
  remoteWfxPhaseReq = -1;
  remoteWfxWrapReq = 0;
  wsWefaxInfoPending = false;
  wsWefaxNeedFullSync = false;
  wsWefaxClearPending = false;
  wsWefaxSlantPending = false;
  wsWefaxWrapPending = 0;
  wsWefaxScrollPending = 0;
  wfxSlantActive = false;
  wfxSlantCursor = 0;
  memset(wfxRowDirty, 0, sizeof(wfxRowDirty));
  wfxFree();
  wfxDspReady = false;
  wfxScreenTrimInit = false;
  wfxMaxRow = -1;
  wfxTopRow = 0;
  Serial.printf("[wefax] memoria liberada. heap libre=%u, mayor bloque=%u\n",
                (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getMaxAllocHeap());

  {
    uint16_t tx = 0, ty = 0;
    const uint32_t t0 = millis();
    while (tft.getTouch(&tx, &ty, 350) && millis() - t0 < 1500) delay(10);
  }
  tft.setTextPadding(0);
  encoderCount = 0;
  x = y = 0;
  pressed = false;
  tft.fillScreen(TFT_BLACK);
  if (ownRemoteSession) {
    remoteDecoder = 0;
    remoteDecoderExit = false;
    remoteReply("DEC", "OFF");
  }
}

// Draws the buttons of page 1 and marks the disabled / active ones for the current mode.
void DrawButFila() {

  drawButtons(L_FIRST);

  if (currentMode != LSB && currentMode != USB && currentMode != CW) drawButton(L_FIRST, B_BFO, B_BLOCK);
  if (bfoOn) drawButton(L_FIRST, B_BFO, B_SELECT);

  si4735.getAutomaticGainControl();
  if (si4735.isAgcEnabled()) drawButton(L_FIRST, B_AGC, B_JAM);

  if (Mutestat) drawButton(L_FIRST, B_MUTE, B_JAM);

  if (currentMode == FM) drawButton(L_FIRST, B_MODE, B_BLOCK);

  if (currentMode == LSB || currentMode == USB || currentMode == CW) drawButton(L_FIRST, B_STEP, B_BLOCK);
}

// Draws the buttons of page 2 and marks the disabled / active ones for the current mode.
void DrawButThla() {

  drawButtons(L_THIRD);

  if (currentMode == LSB || currentMode == USB || currentMode == CW) {
    drawButton(L_THIRD, B_SEEKUP, B_BLOCK);
    drawButton(L_THIRD, B_SEEKDN, B_BLOCK);
  }

  if (RDS) drawButton(L_THIRD, B_RDS, B_JAM);

  if (displayPower) drawButton(L_THIRD, B_LIGHT, B_BLOCK);
}

// Draws the volume bar background.
void DrawVolumeIndicator()  {

  tft.setTextSize(1);
  tft.fillRect(XVolInd + 2, YVolInd - 1, 157, 28, TFT_GREY);
  tft.setTextColor(TFT_WHITE, TFT_GREY);
  tft.setCursor(XVolInd +  11, YVolInd + 7);
  tft.print("0%");
  tft.setCursor(XVolInd + 126, YVolInd + 7);
  tft.print("100%");
}

// Draws the battery icon area.
void DrawBatteryIndicator()  {

  tft.fillRect(XVolInd + 161, YVolInd - 1, 77, 28, TFT_GREY);
  if (batShow) tft.fillRect(XVolInd + 176, YVolInd + 5, 46, 16, TFT_NAVY);
}

// Draws the S-meter scale.
void DrawSmeter()  {

  String IStr;
  tft.setTextSize(1);
  tft.fillRect(Xsmtr + 2, Ysmtr + 6, 236, 46, TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextDatum(BC_DATUM);
  for (int i = 0; i < 10; i++) {
    tft.fillRect(Xsmtr + 15 + (i * 12), Ysmtr + 24, 2, 8, TFT_WHITE);
    IStr = String(i);
    tft.setCursor((Xsmtr + 14 + (i * 12)), Ysmtr + 13);
    tft.print(i);
  }
  for (int i = 1; i < 7; i++) {
    tft.fillRect((Xsmtr + 123 + (i * 16)), Ysmtr + 24, 3, 8, TFT_RED);
    IStr = String(i * 10);
    tft.setCursor((Xsmtr + 117 + (i * 16)), Ysmtr + 13);
    if ((i == 2) or (i == 4) or (i == 6))  {
      tft.print("+");
      tft.print(i * 10);
    }
  }
  tft.fillRect(Xsmtr + 15, Ysmtr + 32 , 112, 3, TFT_WHITE);
  tft.fillRect(Xsmtr + 127, Ysmtr + 32 , 100, 3, TFT_RED);

}

// Shows the seek direction on screen.
void SEEKdispl (int dir)  {

  tft.setTextSize(2);
  tft.setTextColor(TFT_RED, TFT_BLACK);
  tft.setTextDatum(BL_DATUM);
  tft.drawString("SEEK", XFreqDispl, YFreqDispl + 40);
  if (dir) tft.drawString("<<<<", XFreqDispl, YFreqDispl + 60); else tft.drawString(">>>>", XFreqDispl, YFreqDispl + 60);
}

// Draws a selection list screen (bands, steps, bandwidths...) with its title.
void drawList(uint8_t lay, String text) {

  tft.fillScreen(COLOR_BACKGROUND);
  FreqDispl();
  int d = 0;
  if (!screenV and !BroadBand and !FREQbut){
    d = 40;
    for (int n = 1; n <= 20; n++) {
      tft.fillRect(40 - (n * 2), 0, 2, 240, ((int(n / 2) * 4096) + (n * 32)));
      tft.fillRect((n * 2) + 278, 0, 2, 240, ((int(n / 2) * 4096) + (n * 32)));
    }
  }
  tft.fillRect(d, 0, 240, 20, TFT_GREY);
  tft.setTextSize(2);
  tft.setTextColor(TFT_CYAN, TFT_GREY);
  tft.setTextDatum(BC_DATUM);
  tft.drawString(text, 120 + d, 20);
  drawListBut(lay);
}

// Draws the buttons of a list screen and highlights the current choice.
void drawListBut(uint8_t lay) {

  drawButtons(lay);
  if (BroadBand || HamBand) {
    drawButton(lay, bandIdx, B_JAM);
  } else if (BandWidth) {
    if (currentMode == AM) drawButton(lay, bwIdxAM, B_JAM);
    else if (currentMode == FM) drawButton(lay, bwIdxFM, B_JAM);
    else drawButton(lay, bwIdxSSB, B_JAM);
  } else if (STEPbut) {
    if (band[bandIdx].bandType == MW_BAND_TYPE or band[bandIdx].bandType == LW_BAND_TYPE) drawButton(lay, ssIdxMW, B_JAM);
    else if (currentMode == FM) drawButton(lay, ssIdxFM, B_JAM);
    else drawButton(lay, ssIdxAM, B_JAM);
  } else if (Modebut) drawButton(lay, currentMode, B_JAM);
}

// Shows the RDS / radio status screen (INFO).
void subrstatus() {

  tft.fillScreen(TFT_BLACK);

  tft.setTextDatum(TL_DATUM);
  tft.setTextSize(1);
  tft.setCursor(0, 0);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.drawString("Software version V5.2b  17-09-2022 IU4ALH Mod", 5, 0);
  tft.drawString("Mode     : " + String(bandModeDesc[band[bandIdx].prefmod]), 5, 10);
  if ( currentMode != FM)  tft.drawString("Freq.    : " + String(currentFrequency, 0) + " KHz", 5, 20);
  else tft.drawString("Freq.    : " + String(currentFrequency / 100, 1) + " MHz", 5, 20);
  si4735.getCurrentReceivedSignalQuality();
  tft.drawString("RSSI     : " + String(si4735.getCurrentRSSI()) + "dBuV", 5, 30);
  tft.drawString("SNR      : " + String(si4735.getCurrentSNR()) + "uV", 5, 40);
  if (  currentMode == FM ) {
    sprintf(buffer, "%s", (si4735.getCurrentPilot()) ? "STEREO" : "MONO");
    tft.drawString("         : " + String(buffer), 5, 50);
  }
  si4735.getAutomaticGainControl();
  si4735.getCurrentReceivedSignalQuality();
  tft.drawString("LNA GAIN index: " + String(si4735.getAgcGainIndex()) + "/" + String(currentAGCgain), 5, 60);
  tft.drawString("Volume   : )" + String(si4735.getVolume()), 5, 70);
  sprintf(buffer, "%s", (si4735.isAgcEnabled()) ? "AGC ON " : "AGC OFF");
  tft.drawString(buffer, 5, 80);
  if (bfoOn) tft.drawString("BFO ON  ", 5, 90);
  else tft.drawString("BFO OFF ", 5, 90);
  tft.drawString("AVC max GAIN  : " + String(si4735.getCurrentAvcAmMaxGain()), 5, 100);
  tft.drawString("Ant. Cap = " + String(si4735.getAntennaTuningCapacitor()) , 5, 110);

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString("Band          :  " + String(bandIdx) + "  " + String(band[bandIdx].bandName) , 5, 120);
  tft.drawString("Bandwidth SSB : " + String(bandwidthSSB[bwIdxSSB]) + " KHz", 5, 130);
  tft.drawString("Bandwidth AM  : " + String(bandwidthAM[bwIdxAM]) + " KHz", 5, 140);
  tft.drawString("Bandwidth FM  : " + String(bandwidthFM[bwIdxFM]) + " KHz", 5, 150);
  tft.drawString("Stepsize  MW  :   " + String(ssIdxMW) + " KHz", 5, 160);
  tft.drawString("Stepsize  AM  :   " + String(ssIdxAM) + " KHz", 5, 170);
  tft.drawString("Stepsize SSB  :   " "1 KHz fixed", 5, 180);
  tft.drawString("Stepsize  FM  : " + String(ssIdxFM * 10) + " KHz", 5, 190);

  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  float vsupply;
  if (batShow) vsupply = 3.324 * analogRead(BAT_INFO) / 2047; else vsupply = ((1.66 / 1850) * analogRead(ENCODER_SWITCH)) * 2;
  tft.drawString("Power Supply   : " + String(vsupply, 2) + " V", 5, 200);
  tft.drawString("EEPROM SIZE    : " + String(EEPROM_SIZE) + " byte | FREE: " + String(EEPROM_SIZE - offsetEEPROM - sizeof(MemoBank) - sizeof(storage)) + " byte", 5, 210);
  tft.drawString("EEPROM storage : " + String(sizeof(storage)) + " byte. Offset: " + String(offsetEEPROM), 5, 220);
  tft.drawString("EEPROM MemoBank: " + String(sizeof(MemoBank)) + " byte. Offset: " + String(offsetMemoEEPROM), 5, 230);

  while (x == 0 and (elapsedSaver + 120000) > millis()) {
    presStat = tft.getTouch(&x, &y);
  }
  x = y = 0;
  Beep(1, 0);
  uiPause(400);
  elapsedSaver = millis();
}

// Updates the RDS station name; TFT drawing can be disabled while the saver is active.
void showRDSStation(bool drawToTft) {
  String estacion = (String)stationName;
  if (estacion != oldStation) {
    oldStation = estacion;
    remoteRdsSend('N', stationName);
    if (drawToTft && (FirstLayer or ThirdLayer or ForthLayer)) {
      tft.setCursor(XFreqDispl + 80, YFreqDispl + 58);
      tft.print(Adaptar_RDS(stationName));
    }
  }
  if (drawToTft) delay(75);
}

// Number of 4-character RDS segments in which two texts differ.
int rdsDiffSegments(String a, String b) {
  int n = max(a.length(), b.length());
  uint32_t mask = 0;
  for (int i = 0; i < n; i++) {
    char ca = (i < (int)a.length()) ? a.charAt(i) : 0;
    char cb = (i < (int)b.length()) ? b.charAt(i) : 0;
    if (ca != cb && (i / 4) < 32) mask |= (1UL << (i / 4));
  }
  int count = 0;
  while (mask) { count += (mask & 1); mask >>= 1; }
  return count;
}

// Decides whether a text different from the one on screen has been stable long enough to be shown (see the filter above).
bool rdsMessageSettled(String candidate) {
  unsigned long now = millis();
  if (candidate != rdsCandidate) {
    rdsCandidate = candidate;
    rdsCandidateCount = 1;
    rdsCandidateSince = now;
#if RDS_DEBUG
    Serial.print("RDS candidate: "); Serial.println(candidate);
#endif
    return false;
  }
  if (rdsCandidateCount < 255) rdsCandidateCount++;
  bool suspicious = (candidate.length() == 0) || (rdsFullText.length() > 0 && rdsDiffSegments(candidate, rdsFullText) <= 1);
  if (suspicious) return (now - rdsCandidateSince) >= RDS_GLITCH_HOLD_MS;
  return rdsCandidateCount >= 2;
}

// Updates the RDS radio text. TFT drawing is optional so the saver can keep
// the remote RDS stream current without painting over its animation.
void showrdsMsg(bool drawToTft) {
  if (rdsMsg != NULL) {
    String programa = Recortar_RDS(Quitar_espacios(Adaptar_RDS(rdsMsg)));

    if (programa == rdsFullText) {
      rdsCandidate = "";
      rdsCandidateCount = 0;
    } else if (rdsMessageSettled(programa)) {
      rdsFullText = programa;
      rdsScrollPos = 0;
      rdsScrollTime = millis() + RDS_SCROLL_START_MS;
      rdsCandidate = "";
      rdsCandidateCount = 0;
      oldProgram = rdsWindow();
      remoteRdsSend('M', rdsMsg);
#if RDS_DEBUG
      Serial.print("RDS message: "); Serial.println(programa);
#endif
      if (drawToTft && (FirstLayer or ThirdLayer or ForthLayer)) {
        String padded = oldProgram;
        while (padded.length() < RDS_MSG_MAXCHARS) padded += ' ';
        tft.setTextSize(1);
        tft.setTextColor(TFT_ORANGE, TFT_BLACK);
        tft.setCursor(0, YFreqDispl + 75);
        tft.print(padded);
      }
    }
  }
  if (drawToTft) delay(75);
}

// Returns the text to display: the whole message if it fits, otherwise the visible window of the circular scroll.
String rdsWindow() {
  if (rdsFullText.length() <= RDS_MSG_MAXCHARS) return rdsFullText;
  String loopText = rdsFullText + RDS_SCROLL_GAP;
  int n = loopText.length();
  String w = "";
  w.reserve(RDS_MSG_MAXCHARS);
  for (int i = 0; i < RDS_MSG_MAXCHARS; i++) w += loopText.charAt((rdsScrollPos + i) % n);
  return w;
}

// Moves the long RDS message one character to the left every RDS_SCROLL_MS (called on every pass of loop()).
void rdsScrollTick() {
  if (rdsFullText.length() <= RDS_MSG_MAXCHARS) return;
  if ((long)(millis() - rdsScrollTime) < 0) return;
  rdsScrollTime = millis() + RDS_SCROLL_MS;
  rdsScrollPos = (rdsScrollPos + 1) % (rdsFullText.length() + strlen(RDS_SCROLL_GAP));
  oldProgram = rdsWindow();
  tft.setTextSize(1);
  tft.setTextColor(TFT_ORANGE, TFT_BLACK);
  tft.setCursor(0, YFreqDispl + 75);
  tft.print(oldProgram);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.setTextDatum(BC_DATUM);
}

// Removes trailing spaces from the RDS text (long messages are no longer cut, they scroll).
String Recortar_RDS(String texto) {
  while (texto.length() > 0 && texto.charAt(texto.length() - 1) == ' ') texto.remove(texto.length() - 1);
  return texto;
}

// Converts raw RDS characters into displayable text.
String Adaptar_RDS (char* entrada){
  String TextoRDS="";
  TextoRDS=(String) entrada;
  String TextoRDS2="                                                                                                                        ";
  int i=0;
  int j=0;
  String Texto3="";

  while(((uint8_t)TextoRDS.charAt(i)!=13) && (i <TextoRDS.length()))
{
  TextoRDS2.setCharAt(i,convertRDS(TextoRDS.charAt(i)));

  i=i+1;
}

j=i-1;
while (((int)TextoRDS.charAt(j)==32) && (j>2)){
j=j-1;
}

Texto3=TextoRDS2.substring(0,j+1);

return Texto3;
}

// Maps one RDS character code to its display character.
char convertRDS(char letra){

  uint8_t txt=(uint8_t)letra;
  switch (txt) {
    case 0x80:
      return (char)(160);
    case 0x82:
      return (char)(130);
    case 0x84:
      return (char)(161);
    case 0x86:
      return (char)(162);
    case 0x88:
      return (char)(163);
    case 0x8A:
      return (char)(165);
    case 0x9A:
      return (char)(164);
    case 0x8B:
      return (char)(128);
    case 0x9B:
      return (char)(135);
    case 0xD9:
      return (char)(154);
    case 0x99:
      return (char)(129);
    case 0xC0:
      return (char)(143);
    case 0xC2:
      return (char)(144);
    case 0xC4:
      return (char)(161);
    case 0xC6:
      return (char)(162);
    case 0xC8:
      return (char)(163);
    default:
      if (txt>127) {return ' ';}
      else
      return letra;
  }
  }

// Removes trailing spaces.
String Quitar_espacios(String Tentrada){
String Tsalida=Tentrada;
int i=Tentrada.length();
while(Tentrada.charAt(i-1)==' '){
if (i>2)
  {
    Tsalida=Tentrada.substring(0,i-1);
    i=i-1;
  }
}

return Tsalida;
}

// Updates the RDS clock; TFT drawing is optional while the saver is active.
void showRDSTime(bool drawToTft) {
  if (rdsTime != NULL) {
    calcRDSTime();
    remoteRdsSend('T', rdsTime);
    oldRdsTime = String(rdsTime);
    if (drawToTft && (FirstLayer or ThirdLayer or ForthLayer)) {
      tft.setTextSize(1);
      tft.setTextColor(TFT_YELLOW, TFT_BLACK);
      tft.setTextDatum(BC_DATUM);
      tft.setCursor(0, YFreqDispl + 59);
      tft.print(rdsTime);
      tft.setTextColor(TFT_GREEN, TFT_BLACK);
      tft.setTextDatum(BC_DATUM);
      tft.setCursor(0, YFreqDispl + 50);
      tft.print(" Time");
      delay(75);
    }
  }
}

// Converts the RDS time (UTC + offset) into local time text.
void calcRDSTime() {

  if (strlen(rdsTime) > 10) {
    int gmtHour = 0;
    int gmtMinute = 0;
    int gmtHourOffset = 0;
    int gmtMinuteOffset = 0;
    gmtHour = gmtHour + ((rdsTime[0] - 48) * 10);
    gmtHour = gmtHour + (rdsTime[1] - 48);
    gmtMinute = gmtMinute + ((rdsTime[3] - 48) * 10);
    gmtMinute = gmtMinute + (rdsTime[4] - 48);
    gmtHourOffset = gmtHourOffset + ((rdsTime[7] - 48) * 10);
    gmtHourOffset = gmtHourOffset + (rdsTime[8] - 48);
    gmtMinuteOffset = gmtMinuteOffset + ((rdsTime[10] - 48) * 10);
    gmtMinuteOffset = gmtMinuteOffset + (rdsTime[11] - 48);
    if (rdsTime[6] == '-') {
      gmtHour = gmtHour + gmtHourOffset;
      if (gmtHour > 23) gmtHour = gmtHour - 24;
      gmtMinute = gmtMinute + gmtMinuteOffset;
    } else {
      gmtHour = gmtHour - gmtHourOffset;
      if (gmtHour < 0) gmtHour = gmtHour + 24;
      gmtMinute = gmtMinute - gmtMinuteOffset;
    }
    rdsTime[0] = (trunc(gmtHour / 10)) + 48;
    rdsTime[1] = gmtHour - (trunc(gmtHour / 10) * 10) + 48;
    rdsTime[3] = (trunc(gmtMinute / 10)) + 48;
    rdsTime[4] = gmtMinute - (trunc(gmtMinute / 10) * 10) + 48;
    rdsTime[5] = '\0';
  }
}

// Repaints the RDS texts after a screen change.
void RepaintRDS() {

  if (!(PRESbut or RDSalways) or !RDS or currentMode != FM) return;
  if (!(FirstLayer or ThirdLayer or ForthLayer)) return;
  if (currentFrequency != previousFrequency or NewSNR < 9) return;

  tft.setTextDatum(BC_DATUM);
  if (oldStation.length() > 0) {
    tft.setTextSize(2);
    tft.setTextColor(TFT_CYAN, TFT_BLACK);
    tft.setCursor(XFreqDispl + 80, YFreqDispl + 58);
    tft.print(Adaptar_RDS((char*)oldStation.c_str()));
  }
  tft.setTextSize(1);
  if (oldProgram.length() > 0) {
    tft.setTextColor(TFT_ORANGE, TFT_BLACK);
    tft.setCursor(0, YFreqDispl + 75);
    tft.print(oldProgram);
  }
  if (oldRdsTime.length() > 0) {
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.setCursor(0, YFreqDispl + 59);
    tft.print(oldRdsTime);
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.setCursor(0, YFreqDispl + 50);
    tft.print(" Time");
  }
}

// Reads the RDS data from the Si4735. When drawToTft is false, only the
// remote RDS state is updated; the screen saver remains visually untouched.
void checkRDS(bool drawToTft) {
  si4735.getRdsStatus();
  if (si4735.getRdsReceived() && si4735.getRdsSync() && si4735.getRdsSyncFound()) {
    stationName = si4735.getRdsStationName();
    rdsMsg = si4735.getRdsProgramInformation();
    rdsTime = si4735.getRdsTime();

    if (drawToTft) {
      tft.setTextSize(2);
      tft.setTextColor(TFT_CYAN, TFT_BLACK);
      tft.setTextDatum(BC_DATUM);
    }
    if (stationName != NULL) showRDSStation(drawToTft);

    if (drawToTft) {
      tft.setTextSize(1);
      tft.setTextColor(TFT_ORANGE, TFT_BLACK);
      tft.setTextDatum(BC_DATUM);
    }
    if (rdsMsg != NULL) showrdsMsg(drawToTft);

    if (drawToTft) {
      tft.setTextSize(1);
      tft.setTextColor(TFT_YELLOW, TFT_BLACK);
      tft.setTextDatum(BC_DATUM);
    }
    if (rdsTime != NULL) showRDSTime(drawToTft);
  }
}

// Polls RDS during the saver without issuing any TFT drawing commands.
static void saverRdsTick() {
  if (!(FirstLayer || ThirdLayer || ForthLayer)) return;
  if (!(PRESbut || RDSalways) || !RDS || currentMode != FM) return;

  if (currentFrequency != previousFrequency) {
    previousFrequency = currentFrequency;
    oldStation = "";
    oldProgram = "";
    oldRdsTime = "";
    rdsFullText = "";
    rdsScrollPos = 0;
    rdsCandidate = "";
    rdsCandidateCount = 0;
    remoteRdsSend('X', "");
  }

  if (NewSNR >= 9 && !VOLbut && !AGCgainbut) checkRDS(false);
}

// Draws a frequency with the seven-segment font.
void Segment(String freq, String mask, int d) {

 if (Saver) {
  spr.createSprite(140, 38);
  spr.fillScreen(COLOR_BACKGROUND);
  spr.setTextSize(1);
  spr.setTextPadding(0);
  spr.setFreeFont(&DSEG7_Classic_Mini_Regular_34);
  spr.setTextDatum(BR_DATUM);
  spr.setTextColor(TFT_DARKCYAN);
  spr.drawString(freq, 140, 38);
  spr.pushSprite(saverX, saverY);
 } else {
  if (!digitLigth) mask = "";
  if (SEEK) {
    spr.createSprite(194, 38);
    d = 46;
  } else {
    if (RETRObut) {
      if (RETROband) spr.createSprite(150, 38); else spr.createSprite(110, 38);
    } else {
#ifdef IhaveSI5351
      spr.createSprite(240, 38);
#endif
#ifdef IhaveCrystal
      if (bfoOn) spr.createSprite(110, 38); else spr.createSprite(240, 38);
#endif
    }
  }
  spr.fillScreen(COLOR_BACKGROUND);
  spr.setTextSize(1);
  spr.setTextPadding(0);
  spr.setFreeFont(&DSEG7_Classic_Mini_Regular_34);
  spr.setTextDatum(BR_DATUM);
  int x = 222;
  if (bfoOn and !RETRObut) {
#ifdef IhaveCrystal
    x = 110;
#endif
    spr.setTextColor(TFT_BROWN);
    spr.drawString(mask, x, 38);
    spr.setTextColor(TFT_ORANGE);
    spr.drawString(freq, x, 38);
  } else {
    if ((currentMode == AM || currentMode == FM) and !RETRObut) x = 190;
    if (SEEK) x = 144;
    if (RETRObut) {
      if (RETROband) x = 150; else x = 110;
    }
    if (bfoOn) spr.setTextColor(TFT_BROWN); else spr.setTextColor(TFT_DARKCYAN);
    spr.drawString(mask, x, 38);
    if (PREtap) {
      spr.setTextColor(TFT_LIGTHYELLOW);
    } else {
      if (bfoOn) spr.setTextColor(TFT_ORANGE); else spr.setTextColor(COLOR_INDICATOR_FREQ);
    }
    spr.drawString(freq, x, 38);
  }
  if (RETRObut) {
    if (screenV) {
      if (RETROband) spr.pushSprite(15, 200); else spr.pushSprite(50, 200);
    } else spr.pushSprite(125, -3);
  } else spr.pushSprite(XFreqDispl + d, YFreqDispl + 20);
 }
 spr.setFreeFont(NULL);
 spr.deleteSprite();
}

// Redraws the frequency area according to the current mode and pop-ups.
void FreqDispl() {

  if (FirstLayer or ThirdLayer or SecondLayer or ForthLayer) {
    int d = 0;
    if ((SCANbut or HamBand or Modebut or STEPbut or BandWidth or MEMObut) and !screenV) d = 40;
    currentFrequency = si4735.getFrequency();
    if (!FREQbut and !HamBand and !Modebut and !BandWidth and !BroadBand and !SCANbut and !MEMObut and !STEPbut) {
      AGCfreqdisp();
      BFOStepdisp();
    }
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.setTextSize(4);
    tft.setTextDatum(BC_DATUM);
    if ((VOLbut) or (AGCgainbut) or (SQUELCHbut)) {
      int y = 40;
      if ((currentMode == LSB || currentMode == USB  || currentMode == CW ) and (FirstLayer or ThirdLayer)) y = 48;
      if (volDisp) tft.fillRect( XFreqDispl + d + 40, YFreqDispl + 20 , 40, y, TFT_BLACK); else tft.fillRect( XFreqDispl + d, YFreqDispl + 20 , 240, y, TFT_BLACK);
      tft.setTextColor(TFT_WHITE, TFT_BLACK);
      tft.setTextSize(3);

      if (SQUELCHbut) {
        tft.drawString(String(currentSquelch), XFreqDispl + 60 + d, YFreqDispl + 53);
        tft.setTextSize(2);
        tft.drawString("SQUELCH dB", XFreqDispl + 160 + d, YFreqDispl + 53);
      }

      if (VOLbut) {
        tft.drawString(String(currentVOL), XFreqDispl + 60 + d, YFreqDispl + 53);
        tft.setTextSize(2);
        tft.drawString("VOLUME", XFreqDispl + 160 + d, YFreqDispl + 53);
      }
      if (AGCgainbut) {
        tft.drawString(String(currentAGCgain), XFreqDispl + 60, YFreqDispl + 53);
        tft.setTextSize(2);
        tft.drawString("RF ATT", XFreqDispl + 160, YFreqDispl + 53);
      }
      volDisp = true;
    } else {
      volDisp = false;
      if (currentMode == LSB || currentMode == USB  || currentMode == CW ) {

       Displayfreq = (currentFrequency * 1000) - (band[bandIdx].lastBFO);
       if (CWShift) Displayfreq = Displayfreq + 700;
       int mhz = trunc(Displayfreq / 1000000);
       int khz = Displayfreq - (mhz * 1000000);
       khz = trunc(khz / 1000);
       int hz = Displayfreq - (mhz * 1000000) - (khz * 1000);
       char s[20] = {'\0'};
       if (mhz > 0) snprintf(s, sizeof(s), "%i %03i.%02i", mhz, khz, hz / 10); else snprintf(s, sizeof(s), "%i.%02i", khz, hz / 10);

       if (!bfoOn or bfoTr) {
        tft.setTextDatum(BR_DATUM);
        tft.setTextColor(COLOR_INDICATOR_FREQ, COLOR_BACKGROUND);
        if (bfoTr) {
          bfoTr = false;
          for (int i = 4; i > 1; i--) {
            if (bfoOn) tft.setTextSize(i); else tft.setTextSize(6 - i);
            tft.fillRect( XFreqDispl + d, YFreqDispl + 20 , 240, 48, TFT_BLACK);
            tft.drawString(String(s), XFreqDispl + 230 + d, YFreqDispl + 62);
            delay(100);
          }
        }
        if (!bfoOn) Segment(String(s), "88 888.88", d);
        tft.setTextSize(2);
        if (FREQbut or HamBand or Modebut or BandWidth or BroadBand or SCANbut or MEMObut or STEPbut) {
          tft.fillRect(XFreqDispl + d, YFreqDispl + 60, 240, 20, TFT_GREY);
          tft.setTextColor(TFT_YELLOW, TFT_GREY);
          tft.drawString("KHz", XFreqDispl + 234 + d, YFreqDispl + 78);
        } else {
          tft.setTextColor(TFT_YELLOW, TFT_BLACK);
          tft.drawString("KHz", XFreqDispl + 229 + d, YFreqDispl + 84);
        }
        if (bfoOn == false and (FREQbut or HamBand or Modebut or BandWidth or BroadBand or SCANbut or MEMObut) == false) {
          tft.fillRect(XFreqDispl + 141 + d, YFreqDispl + 60, 81, 5, TFT_BLACK);
          if (freqstepnr == 0)  tft.fillRect(XFreqDispl + 141 + d, YFreqDispl + 60, 21, 5, TFT_ORANGE);
          if (freqstepnr == 1)  tft.fillRect(XFreqDispl + 171 + d, YFreqDispl + 60, 21, 5, TFT_ORANGE);
          if (freqstepnr == 2)  tft.fillRect(XFreqDispl + 200 + d, YFreqDispl + 60, 21, 5, TFT_ORANGE);
        }
       }
        if (bfoOn) {
#ifdef IhaveCrystal
          Segment(String(currentBFOmanu), "-888", d);
          tft.setTextSize(2);
          tft.setTextDatum(BL_DATUM);
          tft.setTextColor(TFT_ORANGE, TFT_BLACK);
          tft.drawString("Hz", XFreqDispl + 120 + d, YFreqDispl + 40);
          tft.setTextColor(TFT_BLACK, TFT_ORANGE);
          tft.fillRect(XFreqDispl + 156 + d, YFreqDispl + 21, 42, 20, TFT_ORANGE);
          tft.drawString("BFO", XFreqDispl + 160 + d, YFreqDispl + 40);
          tft.setTextDatum(BR_DATUM);
          if (PREtap) tft.setTextColor(TFT_LIGTHYELLOW, COLOR_BACKGROUND); else tft.setTextColor(COLOR_INDICATOR_FREQ, COLOR_BACKGROUND);
          tft.drawString(String(s), XFreqDispl + 230 + d, YFreqDispl + 62);
#endif
#ifdef IhaveSI5351
          float temp = FreqSI5351 + calibratvalSI5351;
          Segment(String((temp / 100), 2), "88 888.88", d);
          if (stepsizesynth == 10)  tft.fillRect(XFreqDispl + 171 + d, YFreqDispl + 60, 21, 5, TFT_ORANGE);
          if (stepsizesynth ==  1)  tft.fillRect(XFreqDispl + 200 + d, YFreqDispl + 60, 21, 5, TFT_ORANGE);
#endif
        }
        tft.setTextDatum(BC_DATUM);
      } else {
        FreqDraw(currentFrequency, d);
        if (FREQbut or HamBand or Modebut or BandWidth or BroadBand or SCANbut or MEMObut or STEPbut) tft.fillRect(XFreqDispl + d, YFreqDispl + 60, 240, 20, TFT_GREY);
      }
    }
  }
}

// Draws the frequency digits and units.
void FreqDraw (float freq, int d)  {

  tft.fillRect( XFreqDispl + 46 + d, YFreqDispl + 20 , 194, 48, TFT_BLACK);
  if (currentMode == FM) {
    Displayfreq =  freq / 100;
    Segment(String(Displayfreq, 2), "188.88", d);
    tft.setTextDatum(BC_DATUM);
    tft.setTextSize(2);
    if (Saver) {
      tft.setTextColor(TFT_DARKCYAN, TFT_BLACK);
      tft.drawString("MHz", saverX + 165, saverY + 38);
    } else {
      tft.setTextColor(TFT_YELLOW, TFT_BLACK);
      tft.drawString("MHz", XFreqDispl + 215 + d, YFreqDispl + 50);
    }
  } else {
    if (band[bandIdx].bandType == MW_BAND_TYPE || band[bandIdx].bandType == LW_BAND_TYPE) {
      Displayfreq =  freq;
      Segment(String(Displayfreq, 0), "1888", d);
      tft.setTextDatum(BC_DATUM);
      tft.setTextSize(2);
      if (Saver) {
        tft.setTextColor(TFT_DARKCYAN, TFT_BLACK);
        tft.drawString("MHz", saverX + 165, saverY + 38);
      } else {
        tft.setTextColor(TFT_YELLOW, TFT_BLACK);
        tft.drawString("KHz", XFreqDispl + 215 + d, YFreqDispl + 60);
      }
    } else {
      Displayfreq =  freq / 1000;
      Segment(String(Displayfreq, 3), "88.888", d);
      tft.setTextDatum(BC_DATUM);
      tft.setTextSize(2);
      if (Saver) {
        tft.setTextColor(TFT_DARKCYAN, TFT_BLACK);
      tft.drawString("MHz", saverX + 165, saverY + 38);
      } else {
        tft.setTextColor(TFT_YELLOW, TFT_BLACK);
        tft.drawString("MHz", XFreqDispl + 215 + d, YFreqDispl + 60);
      }
    }
  }
}

// True when the user touches the screen or turns the encoder (aborts a seek).
bool checkStopSeeking() {

  return (bool) encoderCount || tft.getTouch(&x, &y) || analogRead(ENCODER_SWITCH) < 500;
}

// Callback of the seek function: shows the frequency being scanned.
void SeekFreq (uint16_t freq)  {

  FreqDraw(float(freq), 0);
}

// Draws the frequency display frame with band, mode and bandwidth info.
void DrawDispl() {

  tft.fillRect(XFreqDispl, YFreqDispl, 240, 86, TFT_BLACK);

  tft.setTextSize(1);
  tft.setTextDatum(BC_DATUM);

  tft.setTextColor(2031, TFT_BLACK);
  tft.drawString(band[bandIdx].bandName, XFreqDispl + 180, YFreqDispl + 15);
  tft.drawRect(XFreqDispl + 160, YFreqDispl + 2, 39, 16, 2031);

  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  Modtext = bandModeDesc[currentMode];
  if ((Modtext == "USB") and (CWShift == true)) Modtext = "CW";
  tft.drawString(Modtext, XFreqDispl + 95, YFreqDispl + 15);
  tft.drawRect(XFreqDispl + 80, YFreqDispl + 2, 29, 16, TFT_YELLOW);

  if (currentMode == AM) BWtext = bandwidthAM[bwIdxAM];
  if (currentMode == LSB || currentMode == USB || currentMode == CW) BWtext = bandwidthSSB[bwIdxSSB];
  if (currentMode == FM) BWtext = bandwidthFM[bwIdxFM];
  tft.setTextColor(64799, TFT_BLACK);
  if (BWtext == "AUTO") {
    tft.drawString("F AUTO", XFreqDispl + 135, YFreqDispl + 15);
  } else tft.drawString("F" + BWtext + "KHz", XFreqDispl + 135, YFreqDispl + 15);
  tft.drawRect(XFreqDispl + 110, YFreqDispl + 2, 49, 16, 64799);

  tft.setTextColor(TFT_SKYBLUE, TFT_BLACK);
  if (currentMode == FM) {
    tft.drawString(String((band[bandIdx].currentStep) * 10) + "KHz", XFreqDispl + 220, YFreqDispl + 15);
  } else  tft.drawString(String(band[bandIdx].currentStep) + "KHz", XFreqDispl + 220, YFreqDispl + 15);
  tft.drawRect(XFreqDispl + 200, YFreqDispl + 2, 39, 16, TFT_SKYBLUE);

  FreqDispl();
}

// Shows the AGC / attenuator state.
void AGCfreqdisp() {

  uint16_t col = TFT_SILVER;
  if (AGCgain) col = 64528;
  tft.setTextSize(1);
  tft.setTextColor(col, TFT_BLACK);
  tft.setTextDatum(BC_DATUM);
  if (AGCgain > 1) {
    if (currentAGCgain > 9) tft.drawString("ATT" + String(currentAGCgain), XFreqDispl + 60, YFreqDispl + 15); else tft.drawString("ATT " + String(currentAGCgain), XFreqDispl + 60, YFreqDispl + 15);
  } else tft.drawString(" AGC ", XFreqDispl + 60, YFreqDispl + 15);
  tft.drawRect(XFreqDispl + 40, YFreqDispl + 2, 39, 16, col);
}

// Shows the BFO step.
void BFOStepdisp() {

  uint16_t col = TFT_SILVER;
  if ((currentMode == LSB || currentMode == USB || currentMode == CW) and currentBFOmanu) col = TFT_ORANGE;
  tft.setTextSize(1);
  tft.setTextColor(col, TFT_BLACK);
  tft.setTextDatum(BC_DATUM);
  if (bfoOn) {
#ifdef IhaveCrystal
    tft.drawString(String(currentBFOStep) + " Hz", XFreqDispl + 20, YFreqDispl + 15);
#endif
  } else {
    tft.drawString(" BFO ", XFreqDispl + 20, YFreqDispl + 15);
  }
  tft.drawRect(XFreqDispl, YFreqDispl + 2, 39, 16, col);
}

// Double beep for an invalid action.
void ErrorBeep()  {

  Beep(2, 100);
}

// Mutes the audio while the receiver is changing.
void MuteAudOn() {

  si4735.setHardwareAudioMute(1);
  AudioMut = true;
  elapsedAudMut = millis();
}

// Releases the temporary mute after the delay.
void MuteAud() {

  if (((millis() - elapsedAudMut) > MIN_ELAPSED_AudMut_TIME ) and (AudioMut == true))
  {
    AudioMut = false;
    si4735.setHardwareAudioMute(0);
  }
}

// Shows the Si4735 firmware information screen.
void showFirmwareInformation() {

  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  int xp;
  int yp;
  if (screenV) {
    tft.setCursor(0, 20);
    tft.println("Firmware Information");
    tft.setCursor(0, 35);
    tft.println("====================");
    xp = 35;
    yp = 50;
  } else {
    tft.setCursor(40, 20);
    tft.println("Firmware Information");
    tft.setCursor(40, 35);
    tft.println("====================");
    xp = 75;
    yp = 50;
  }
  tft.setTextSize(1);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.setCursor(xp, yp + 20);
  tft.print("Part Number (HEX)........: ");
  tft.println(si4735.getFirmwarePN(), HEX);
  tft.setCursor(xp, yp + 40);
  tft.print("Firmware Major Revision..: ");
  tft.println(si4735.getFirmwareFWMAJOR());
  tft.setCursor(xp, yp + 60);
  tft.print("Firmware Minor Revision..: ");
  tft.println(si4735.getFirmwareFWMINOR());
  tft.setCursor(xp, yp + 80);
  tft.print("Patch ID ................: ");
  tft.print(si4735.getFirmwarePATCHH(), HEX);
  tft.println(si4735.getFirmwarePATCHL(), HEX);
  tft.setCursor(xp, yp + 100);
  tft.print("Component Major Revision.: ");
  tft.println(si4735.getFirmwareCMPMAJOR());
  tft.setCursor(xp, yp + 120);
  tft.print("Component Minor Revision.: ");
  tft.println(si4735.getFirmwareCMPMINOR());
  tft.setCursor(xp, yp + 140);
  tft.print("Chip Revision............: ");
  tft.println(si4735.getFirmwareCHIPREV());

  while (x == 0 and (elapsedSaver + 120000) > millis()) {
    presStat = tft.getTouch(&x, &y);
  }
  x = y = 0;
  Beep(1, 0);
  uiPause(400);
  elapsedSaver = millis();
}

// Pauses / resumes the scanner.
void pauseSCAN() {

  int d = screenV * 40;
  if (SCANpause) {
    si4735.setAudioMute(audioMuteOff);
    if (band[bandIdx].bandType == MW_BAND_TYPE or band[bandIdx].bandType == LW_BAND_TYPE) si4735.setFrequencyStep(ssIdxMW);
    else if (currentMode == FM) si4735.setFrequencyStep(ssIdxFM);
    else si4735.setFrequencyStep(ssIdxAM);
    setFreq(currentScanFreq + int((currentScanLine - 159 + d + deltaScanLine) * SCANstep));
    AGCgain = ScanAGC;
    checkAGC();
    drawButton(L_SCAN, 1, B_JAM);
  } else {
    si4735.setAudioMute(audioMuteOn);
    si4735.setFrequencyStep(1);
    posScanFreq = currentScanFreq + int((deltaScanLine - 159 + d + posScan) * SCANstep);
    setFreq(posScanFreq);
    if (currentMode == LSB or currentMode == USB or currentMode == CW) band[bandIdx].lastBFO = currentBFO = 0;
    AGCgain = 0;
    checkAGC();
    drawButton(L_SCAN, 1, B_NORMAL);
  }
}

// Shows the signal of the scanner.
void DisplaySCANsignal() {

  int d = screenV * 40;
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE, TFT_GREY);
  tft.setTextDatum(BL_DATUM);
  if (SCANpause) tft.drawString("RSSI " + String(si4735.getCurrentRSSI()) + " dBuV ", 130 - d, 70); else tft.drawString("RSSI " + String((198 - ScanValueRSSI[int(currentScanLine)]) / signalScale, 0) + " dBuV ", 130 - d, 70);
  tft.setTextColor(TFT_ORANGE, TFT_GREY);
  if (SCANpause) tft.drawString(" SNR " + String(si4735.getCurrentSNR()) + " dB ", 130 - d, 80); else tft.drawString(" SNR " + String(ScanValueSNR[int(currentScanLine)]) + " dB ", 130 - d, 80);
}

// Draws the scanner screen.
void drawSCAN() {

  setFreq(currentScanFreq + int((currentScanLine - 159 + (screenV * 40) + deltaScanLine) * SCANstep));
  FreqDispl();
  drawList(L_SCAN, String(band[bandIdx].bandName) + " BAND SCANNER");
  if ((currentMode == LSB || currentMode == USB || currentMode == CW) and bfoOn == false) drawButton(L_SCAN, 2, B_BLOCK);

  DrawSCANind();
}

// Draws (or erases) the scan graph.
void drawSCANgraf(bool erase) {

  int d = screenV * 80;
  if (erase) {
    ScanEmpty = true;
    posScanFreq = currentScanFreq + int((deltaScanLine - 159 + d) * SCANstep);
    for (int i = 0; i < 320; i++) ScanMark[i] = false;
  }
  ScanBeginBand = -1;
  ScanEndBand = 320 - d;
  for (int n = 0; n < (320 - d); n++) {
    if (erase) {
      ScanValueRSSI[n] = 198 + (d / 2);
      ScanValueSNR[n] = 0;
    }
    ScanScaleLine[n] = 0;
    drawSCANline(n);
  }
}

// Measures and draws one column of the scan graph.
void drawSCANline(int n) {

  int d = screenV * 40;

  int frq = currentScanFreq + ((n - 159 + d + deltaScanLine) * SCANstep);
  bool tmpLine = false;

  if (n == int(currentScanLine)) {
    tft.drawLine(int(currentScanLine), 81, int(currentScanLine), 198 + d, TFT_RED);
    DisplaySCANsignal();
  } else {
    int16_t colf = TFT_NAVY;
    int16_t colb = TFT_BLACK;

    if (!ScanScaleLine[n]) {
      if (SCANstep > 4) {
        if ((frq - (int(frq / 1000) * 1000)) < SCANstep) ScanScaleLine[n] = 2;
      } else {
        if ((frq - (int(frq / 100) * 100)) < SCANstep) {
          if (!prevScaleLine) ScanScaleLine[n] = 2;
          if (SCANstep < 2) tmpLine = true;
        }
      }
    }
    if (ScanScaleLine[n] == 2) {
      colf = TFT_BLACK;
      colb = TFT_OLIVE;
    }

    if (ScanValueSNR[n] > 0) {
      colf = TFT_NAVY + 0x8000;
      if (ScanValueSNR[n] < 16) {
        colf += (ScanValueSNR[n] * 2048);
      } else {
        colf = 0xF810;
        if (ScanValueSNR[n] < 24) colf += ((ScanValueSNR[n] - 16) * 258); else colf = 0xFF1E;
      }
    }

    if ((currentScanFreq + ((n - 159 + d + deltaScanLine) * SCANstep)) > band[bandIdx].maximumFreq) {
      colf = TFT_GREY;
      if (ScanEndBand == (320 - (d * 2))) ScanEndBand = n;
    }
    if ((currentScanFreq + ((n - 159 + d + deltaScanLine) * SCANstep)) < band[bandIdx].minimumFreq) {
      colf = TFT_GREY;
      if (ScanBeginBand < n) ScanBeginBand = n;
    }

    int tmpValue = ScanValueRSSI[n];
    if (tmpValue < 82) tmpValue = 82;
    tft.drawLine(n, tmpValue + 1, n, 198 + d, colf);
    tft.drawLine(n, 81, n, tmpValue - 1, colb);

    if (!ScanScaleLine[n]) {
      if (SCANstep <= 2){
        if (SCANstep == 2) {
          if ((frq + 50 - (int((frq + 50) / 100) * 100)) < 2) ScanScaleLine[n] = 3;
        } else {
          if ((frq + 50 - (int((frq + 50) / 100) * 100)) == 0) {
            if (!prevScaleLine) ScanScaleLine[n] = 3;
            tmpLine = true;
          }
        }
      }
    }
    if (ScanScaleLine[n] == 3) tft.drawLine(n, 81, n, 95, TFT_OLIVE);

    if (!ScanScaleLine[n]) {
      if (SCANstep < 2){
        for (int i = 10; i < 50; i +=10) {
          if ((frq + i - (int((frq + i) / 100) * 100)) == 0) {
            if (!prevScaleLine) ScanScaleLine[n] = 4;
            tmpLine = true;
          }
          if ((frq + i + 50 - (int((frq + i + 50) / 100) * 100)) == 0) {
            if (!prevScaleLine) ScanScaleLine[n] = 4;
            tmpLine = true;
          }
        }
      }
    }
    if (ScanScaleLine[n] == 4) tft.drawLine(n, 81, n, 88, TFT_OLIVE);

    prevScaleLine = tmpLine;
    if (!ScanScaleLine[n]) ScanScaleLine[n] = 1;

    int tmpValuePrev = (n > 0) ? ScanValueRSSI[n - 1] : 82;
    if (tmpValuePrev < 82) tmpValuePrev = 82;
    if (n == 0 or n == int(currentScanLine) + 1) tft.drawPixel(n, tmpValue, TFT_SILVER); else tft.drawLine(n - 1, tmpValuePrev, n, tmpValue, TFT_SILVER);
  }

  if (ScanMark[n]) tftTransRect(n, 95, 1, 5, TFT_YELLOW);
}

// Runs the scanner and moves the cursor.
void DisplaySCAN() {

  int d = screenV * 40;
  bool setf = false;
  posScan = (int(posScanFreq - currentScanFreq) / SCANstep) + 159 - d - deltaScanLine;
  if (posScan < 0) posScan = 0;
  if (posScan >= ScanEndBand and !ScanEmpty) {
    posScan = 0;
    setf = true;
  }
  if (posScan > (319 - (d * 2))) {
    posScan = 0;
    setf = true;
    ScanEmpty = false;
  }
  if (posScan < 0) {
    posScan = 0;
    setf = true;
  }
  if (posScan <= ScanBeginBand and !ScanEmpty) {
    posScan = ScanBeginBand +1;
    setf = true;
  }
  if (setf) {
    setFreq(currentScanFreq + int((deltaScanLine - 159 + d + posScan) * SCANstep));
  } else {
    if (posScan == posScanLast) ScanValueRSSI[posScan] = (ScanValueRSSI[posScan] + getSignal(true)) / 2; else ScanValueRSSI[posScan] = getSignal(true);
    if (posScan == posScanLast) ScanValueSNR[posScan] = (ScanValueSNR[posScan] + getSignal(false)) / 2; else ScanValueSNR[posScan] = getSignal(false);
    if (ScanValueSNR[posScan] >= ScanMarkSNR and posScan > ScanBeginBand and posScan < ScanEndBand) ScanMark[posScan] = true;
    if (!Saver) {
      drawSCANline(posScan);
      DrawSCANtxt(false);
    }
    if (SCANstep < 1) {
      for (int i = 1; i < 1 / SCANstep; i++) {
        posScan++;
        if (posScan < (320 - (d * 2))) {
          if ((currentMode == LSB or currentMode == USB or currentMode == CW) and !ScanEmpty) {
            si4735.setSSBBfo(1000 * SCANstep * i);
            ScanValueRSSI[posScan] = getSignal(true);
            ScanValueSNR[posScan] = getSignal(false);
          } else {
            ScanValueRSSI[posScan] = ScanValueRSSI[posScan - 1];
            ScanValueSNR[posScan] = ScanValueSNR[posScan - 1];
          }
          if (ScanValueSNR[posScan] >= ScanMarkSNR) ScanMark[posScan] = true;
          if (!Saver) {
            drawSCANline(posScan);
            DrawSCANtxt(false);
          }
        }
      }
      if ((currentMode == LSB or currentMode == USB or currentMode == CW) and !ScanEmpty) si4735.setSSBBfo(0);
    }
    posScanLast = posScan;

    if (ScanEmpty) setFreq(currentScanFreq + int((deltaScanLine - 159 + d + posScan + 1) * SCANstep)); else freqUp();
  }
}

// Average RSSI or SNR over countScanSignal readings.
int getSignal(bool rssi) {

  int res = 0;
  for (int i = 0; i < countScanSignal; i++) {
    si4735.getCurrentReceivedSignalQuality();
    if (rssi) res += si4735.getCurrentRSSI(); else res += si4735.getCurrentSNR();
  }
  if (rssi) res = 198 + (screenV * 40) - ((res / countScanSignal) * signalScale); else res /= countScanSignal;
  return (int) res;
}

// Tunes to a frequency (keeping the BFO in SSB).
void setFreq(float f) {

  posScanFreq = f;
  si4735.setFrequency(f);
  if (currentMode == LSB or currentMode == USB or currentMode == CW) si4735.setAutomaticGainControl(1, 0);
}

// Steps one frequency up.
void freqUp() {

  posScanFreq++;
  si4735.frequencyUp();
  if (currentMode == LSB or currentMode == USB or currentMode == CW) si4735.setAutomaticGainControl(1, 0);
}

// Draws the scanner text labels.
void DrawSCANtxt(bool all) {

  int d = screenV * 80;
  tft.setTextSize(1);
  tft.setTextColor(TFT_SILVER, TFT_BLACK);
  if ((ScanEndBand < (315 - d)) and ((posScan > (ScanEndBand + 5)) and (posScan < (ScanEndBand + 45))) or all) {
    tft.fillRect(ScanEndBand + 3, 110, 40, 32, TFT_BLACK);
    tft.setTextDatum(BL_DATUM);
    tft.drawString("END OF", ScanEndBand + 5, 120);
    tft.drawString("BAND", ScanEndBand + 5, 130);
    tft.drawString(band[bandIdx].bandName, ScanEndBand + 5, 140);
  }
  if ((ScanBeginBand > 5) and ((posScan > (ScanBeginBand - 43)) and (posScan < (ScanBeginBand - 3))) or all) {
    tft.fillRect(ScanBeginBand - 43, 110, 40, 32, TFT_BLACK);
    tft.setTextDatum(BR_DATUM);
    tft.drawString("BEGIN", ScanBeginBand - 5, 120);
    tft.drawString("BAND", ScanBeginBand - 5, 130);
    tft.drawString(band[bandIdx].bandName, ScanBeginBand - 5, 140);
  }
  if (posScan < 60 or all) {

    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.setTextDatum(BL_DATUM);
    if (currentMode == FM) tft.drawString(String((currentScanFreq + (SCANstep * (deltaScanLine - 159 + (d / 2)))) / 100) + " MHz ", 0, 90); else tft.drawString(String(int(currentScanFreq + (SCANstep * (deltaScanLine - 159 + (d / 2))))) + " KHz ", 0, 90);

    tft.fillRect(0, 181 + (d / 2), 47, 17, TFT_BLACK);
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    if (currentMode == FM and SCANstep > 4) tft.drawString("10 MHz", 0, 195 + (d / 2));
    if ((currentMode == FM and SCANstep == 4) or (currentMode != FM and SCANstep > 4)) tft.drawString("1 MHz", 0, 195 + (d / 2));
    if (currentMode == FM and SCANstep == 2) tft.drawString("500 KHz", 0, 195 + (d / 2));
    if ((currentMode == FM and SCANstep < 2) or (currentMode != FM and SCANstep == 4)) tft.drawString("100 KHz", 0, 195 + (d / 2));
    if (currentMode != FM and SCANstep == 2) tft.drawString("50 KHz", 0, 195 + (d / 2));
    if (currentMode != FM and SCANstep < 2) tft.drawString("10 KHz", 0, 195 + (d / 2));
  }
  if (posScan > (240 - d) or all) {

    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.setTextDatum(BR_DATUM);
    if (currentMode == FM) tft.drawString(" " + String((currentScanFreq + (SCANstep * (160 - (d / 2) + deltaScanLine))) / 100) + " MHz", 319 - d, 90); else tft.drawString(" " + String(int(currentScanFreq + (SCANstep * (160 - (d / 2) + deltaScanLine)))) + " KHz", 319 - d, 90);

    tft.fillRect(296 - d, 181 + (d / 2), 23, 17, TFT_BLACK);
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    if (SCANstep >= 1) tft.drawString("1:" + String(int(SCANstep)), 319 - d, 195 + (d / 2)); else tft.drawString("x" + String(int(1 / SCANstep)), 319 - d, 195 + (d / 2));
  }
}

// Draws the scanner indicator box.
void DrawSCANind() {

  int d = !screenV * 40;
  tft.fillRect(d, 60, 80, 20, TFT_GREY);
  tft.setTextSize(1);
  tft.setTextDatum(BC_DATUM);

  tft.drawRect(d, 64, 49, 13, TFT_SKYBLUE);
  tft.setTextColor(TFT_SKYBLUE, TFT_GREY);
  if (currentMode == FM) tft.drawString(String((band[bandIdx].currentStep) * 10) + " KHz", d + 25, 75); else  tft.drawString(String(band[bandIdx].currentStep) + " KHz", d + 25, 75);

  tft.drawRect(d + 50, 64, 29, 13, TFT_YELLOW);
  tft.setTextColor(TFT_YELLOW, TFT_GREY);
  Modtext = bandModeDesc[currentMode];
  if ((Modtext == "USB") and (CWShift == true)) Modtext = "CW";
  tft.drawString(Modtext, d + 65, 75);
}

// Enters the retro screen and selects its band.
void initRetro() {

  drawRETRO();
  if (bandIdx != bandRetro[RETROband].band or currentMode != bandMode[bandIdx]) {
    bandIdx = bandRetro[RETROband].band;
    currentMode = bandMode[bandIdx];
    BandSet();
  }
  if (bandRetro[RETROband].currentFreq < bandRetro[RETROband].minimumFreq or bandRetro[RETROband].currentFreq > bandRetro[RETROband].maximumFreq) bandRetro[RETROband].currentFreq = bandRetro[RETROband].minimumFreq;
  float freq = bandRetro[RETROband].currentFreq;
  if (bandIdx == 0) freq *= 100;
  si4735.setFrequency(freq);
  si4735.setFrequencyStep(bandRetro[RETROband].hardStep);
  band[bandIdx].currentStep = bandRetro[RETROband].hardStep;
  band[bandIdx].currentFreq = si4735.getFrequency();
}

// Draws the retro dial screen.
void drawRETRO() {

  tft.fillScreen(COLOR_BACKGROUND);
  int d = screenV * 80;
  if (screenV) {
    for (int n = 1; n <= 20; n++) {
      tft.fillRect(40 - (n * 2), 200, 2, 40, ((int(n / 2) * 4096) + (n * 32)));
      tft.fillRect((n * 2) + 198, 200, 2, 40, ((int(n / 2) * 4096) + (n * 32)));
    }
  }

  tft.fillRect(0, 36, 320 - d, 4, TFT_LIGTHYELLOW);

  tftRusSetFont(T1516_T);
  tftRusSetSize(1);
  tftRusSetColor(TFT_OLIVE, TFT_TRANS);
  tftRusSetDatum(BL_T);
  tftRusSetStyle(NCB_T);
  tftRusSetCut(0, 10 + (d / 10));
  tftRusPrint(String(presetNameLoad()), 0, 18);
  tftRusSetCut(0, 0);
  if (tftRusLength(String(presetNameLoad())) > (10 + (d / 10))) {
    textScroll = 0;
    elapsedScroll = millis() + 3000;
  }

  tftRusSetColor(TFT_RED, TFT_TRANS);
  tftRusSetStyle(NBL_T);
  if (RETROband or screenV) {
    x = 284 - (d * 1.375);
    y = 16 + (d * 2.525);
  } else {
    x = 293;
    y = 18;
  }
  if (langRetroEN) tftRusPrint(String(bandRetro[RETROband].BandName), x, y); else tftRusPrint(String(bandRetro[RETROband].BandNameRU), x, y);

  tft.setTextSize(1);
  tft.setTextDatum(BL_DATUM);
  tft.setTextColor(TFT_LIGTHYELLOW, TFT_BLACK);
  if (!RETROband or screenV) {
    tft.drawString("STEREO", 250 - d, 32);
    tft.drawRect(295 - d, 22, 20, 11, TFT_LIGTHYELLOW);
  }

  tft.drawString("VOLUME", 0, 32);
  tft.drawLine(46, 21, 127, 21, TFT_DARKCYAN);
  drawRetroVol();

  tft.setTextSize(2);
  if (RETROband or screenV) {
    x = 284 - (d * 1.375);
    y = 35 + (d * 2.5);
  } else {
    x = 250;
    y = 20;
  }
  if (RETROband > 1) tft.drawString("KHz", x, y); else tft.drawString("MHz", x, y);

  for (int i = 0; i < 6; i++) {
    tft.fillRect(0, i * 12 + 51, 320 - d, 1, TFT_LIGTHYELLOW);
    tft.fillRect(0, i * 12 + 139, 320 - d, 1, TFT_LIGTHYELLOW);
  }

  drawButtons(L_RETRO);
}

// Draws the volume lights of the retro screen.
void drawRetroVol() {

  int vol = map(si4735.getVolume(), MinVOL, MaxVOL, 0, 19);
  for (int i = 0; i < 20; i++) {
    int color = (31 - (abs(10 - i) * 2)) * 2113;
    if (i == vol) color = TFT_RED;
    tft.drawRect((i * 4) + 47, 24, 2, 7, color);
  }
}

// Draws the moving frequency scale and pointer.
void drawRETROscale() {

  int d = screenV * 80;

  Displayfreq = si4735.getFrequency();
  if (bandHamRetro) Displayfreq -= (currentBFO / 1000);
  if (bandIdx == 0) Displayfreq /= 100;
  if (RETROband == 0) Segment(String(Displayfreq, 1), "188.8", 0);
  else
  if (RETROband == 1) Segment(String(Displayfreq, 2), "88.88", 0);
  else
  if (RETROband == 2) Segment(String(Displayfreq, 0), "888", 0);
  else
  if (RETROband == 3) Segment(String(Displayfreq, 0), "1888", 0);
  else Segment(String(Displayfreq, 0), "88888", 0);

  int color = TFT_LIGTHYELLOW;
  if (band[bandIdx].currentStep == bandRetro[RETROband].softStep and bandRetro[RETROband].hardStep != bandRetro[RETROband].softStep) color = 0xFE10;
  if (band[bandIdx].currentStep != bandRetro[RETROband].softStep and band[bandIdx].currentStep != bandRetro[RETROband].hardStep) color = 0xFF14;
  tftRusSetFont(T1012_T);
  tftRusSetSize(1);
  tftRusSetColor(TFT_BLACK, TFT_TRANS);
  tftRusSetDatum(BC_T);
  tftRusSetStyle(NBL_T);

  float tmp = 160 - (d / 2);
  float tmpMark = currentRetroScale * bandRetro[RETROband].mark;
  while (tmp >= tmpMark) tmp -= tmpMark;
  float freq = (Displayfreq - (trunc(Displayfreq / bandRetro[RETROband].mark) * bandRetro[RETROband].mark)) * currentRetroScale;
  tft.fillRect(0, 112, 320 - d, 16, color);

  for (float i = tmp - freq - tmpMark; i < (320 - d + (tmpMark / 2)); i += tmpMark) {
    freq = Displayfreq + ((i - 160 + (d / 2)) / currentRetroScale);
    if (freq > bandRetro[RETROband].maximumFreq or freq < bandRetro[RETROband].minimumFreq) {
      for (int n = 0; n < (tmpMark / 2); n += 4) tft.fillRect(i + n, 112, 2, 15, TFT_BLACK);
    } else {
      tftRusPrint(String(freq, 0), i, 126);
    }
    freq = Displayfreq + ((i + (tmpMark / 2) - 160 + (d / 2)) / currentRetroScale);
    if (freq > bandRetro[RETROband].maximumFreq or (freq + (bandRetro[RETROband].mark / 2)) < bandRetro[RETROband].minimumFreq) {
      for (int n = 0; n < (tmpMark / 2); n += 4) tft.fillRect(i + n + (tmpMark / 2), 112, 2, 15, TFT_BLACK);
    } else {
      tft.fillRect(i + (tmpMark / 2), 115, 2, 10, TFT_BLACK);
    }
  }

  if (RETROband > 3) {
    int i = 1;
    tft.fillRect(0, RetroStationPos[5] - 2, 319 - d, 9, TFT_BLACK);
    while (i < 29) {
      if (bandMode[i] == LSB or bandMode[i] == USB) {
        if (band[i].currentFreq >= bandRetro[RETROband].minimumFreq and band[i].currentFreq <= bandRetro[RETROband].maximumFreq) {
          int minPos = ((band[i].minimumFreq - bandRetro[RETROband].currentFreq) * currentRetroScale) + 159 - (d / 2);
          int maxPos = ((band[i].maximumFreq - bandRetro[RETROband].currentFreq) * currentRetroScale) + 159 - (d / 2);
          if (maxPos > -(currentRetroScale * 10) and minPos < (319 - d + (currentRetroScale * 10))) {
            if (minPos < -11) minPos = -11;
            if (maxPos > 330) maxPos = 330 - d;
            tft.fillRect(minPos, RetroStationPos[5] - 2, maxPos - minPos + 1, 9, TFT_BROWN);
          }
        }
      }
      i++;
    }
  }

  tftRusSetFont(T1012_T);
  tftRusSetSize(1);
  tftRusSetDatum(BR_T);
  tftRusSetStyle(NBL_T);
  tftRusBottomCut = true;
  for (int i = 0; i <= lastPreset; i++) {
    if (preset[i].presetIdx >= bandRetro[RETROband].minimumFreq and preset[i].presetIdx <= bandRetro[RETROband].maximumFreq) {
      freq = (((preset[i].presetIdx) - Displayfreq) * currentRetroScale) + 160 - (d / 2);
      int tmplen = tftRusLength(preset[i].PresetName) * 8;
      if (freq > -20 and freq < tmplen + 350 - d) {
        tft.fillRect(freq - tmplen - 40, preset[i].presetPos - 3, tmplen + 60, 11, TFT_BLACK);
        if ((preset[i].presetIdx) == Displayfreq) {
          tftRusSetColor(TFT_WHITE, TFT_TRANS);
          tft.fillRect(freq - 10, preset[i].presetPos, 20, 5, TFT_LIGTHYELLOW);
        } else {
          tftRusSetColor(TFT_SILVER, TFT_TRANS);
          tft.fillRect(freq - 10, preset[i].presetPos, 20, 5, TFT_OLIVE);
        }
        tftRusPrint(String(preset[i].PresetName), freq - 20, preset[i].presetPos + 9);
      }
    }
  }
  tftRusBottomCut = false;

  for (int i = 0; i < 6; i++) {
    tft.fillRect(158 - (d / 2), (i * 12) + 40, 4, 11, TFT_RED);
    tft.fillRect(158 - (d / 2), (i * 12) + 128, 4, 11, TFT_RED);
  }

}

// Draws the city list of the retro screen.
void drawRetroCity() {

  int d = !screenV * 40;
  if (!cityRetroRotary) {
    tft.fillScreen(COLOR_BACKGROUND);
    tft.fillRect(d, 0, 240, 20, TFT_GREY);
    tft.setTextSize(2);
    tft.setTextColor(TFT_CYAN, TFT_GREY);
    tft.setTextDatum(BC_DATUM);
    tft.drawString("CITY", 120 + d, 20);
    if (!screenV) {
      for (int n = 1; n <= 20; n++) {
        tft.fillRect(40 - (n * 2), 0, 2, 240, ((int(n / 2) * 4096) + (n * 32)));
        tft.fillRect((n * 2) + 278, 0, 2, 240, ((int(n / 2) * 4096) + (n * 32)));
      }
    }
  }

  int id = 0;
  for (int i = 0; i <= lastGroup; i++) if (group[i].groupIdx == PresetId) id = i;

  id += cityRetroRotary;
  if (id < 0 or id > lastGroup) {
    id -= cityRetroRotary;
  } else {
    PresetId = group[id].groupIdx;

    uint16_t col;
    tftRusSetFont(T1012_T);
    tftRusSetSize(2);
    tftRusSetDatum(BC_T);
    tftRusSetStyle(NRG_T);

    for (int i = 0; i < 7; i++) {
      if (!screenV) {
        for (int n = 1; n <= 20; n++) {
          tft.fillRect(40 - (n * 2), (i * 30) + 20, 2, 30, ((int(n / 2) * 4096) + (n * 32)));
          tft.fillRect((n * 2) + 278, (i * 30) + 20, 2, 30, ((int(n / 2) * 4096) + (n * 32)));
        }
      }
      tft.fillRect(d, (i * 30) + 20, 240, 30, TFT_BLACK);
      if (i == 3) {
        tft.fillRect(d, (i * 30) + 20, 240, 1, TFT_CYAN);
        tft.fillRect(d, (i * 30) + 49, 240, 1, TFT_CYAN);
      }
      if ((id + i - 3) >= 0 and (id + i - 3) <= lastGroup) {
        switch (i) {
          case 0:
          case 6:
            col = 520;
            break;
          case 1:
          case 5:
            col = 780;
            break;
          case 2:
          case 4:
            col = TFT_DARKCYAN;
            break;
          default:
            col = TFT_WHITE;
            break;
        }
        tftRusSetColor(col, TFT_TRANS);
        tftRusPrint(String(group[id + i - 3].PresetName), 120 + d, (i * 30) + 45);
      }
    }
  }
  cityRetroRotary = 0;
}

// Draws the band selection of the retro screen.
void drawRetroBand() {

  int d = !screenV * 40;
  if (!screenV) {
    for (int n = 1; n <= 20; n++) {
      tft.fillRect(40 - (n * 2), 0, 2, 40, ((int(n / 2) * 4096) + (n * 32)));
      tft.fillRect((n * 2) + 278, 0, 2, 40, ((int(n / 2) * 4096) + (n * 32)));
    }
  }
  tft.fillScreen(COLOR_BACKGROUND);
  tft.fillRect(d, 0, 240, 20, TFT_GREY);
  tft.setTextSize(2);
  tft.setTextColor(TFT_CYAN, TFT_GREY);
  tft.setTextDatum(BC_DATUM);
  tft.drawString("BAND", 120 + d, 20);

  drawRetroBandBut();
}

// Draws the band buttons of the retro screen.
void drawRetroBandBut() {

  spr.createSprite(But_Width, But_Height);
  tftRusSetSize(1);
  for (int n = 0 ; n <= lastBandRetro; n++) {
    spr.fillScreen(COLOR_BACKGROUND);
    drawBtnFace(spr, 2, But_Width - 4, B_GOLD, (n == RETROband) ? B_SELECT : ((VHFon or n != 1) ? B_NORMAL : B_BLOCK));
    if (screenV) spr.pushSprite(bandRetro[n].xPosV, bandRetro[n].yPosV); else  spr.pushSprite(bandRetro[n].xPosH, bandRetro[n].yPosH);
    tftRusSetFont(T1516_T);
    tftRusSetStyle(NBL_T);
    tftRusSetDatum(BC_T);
    if (n == RETROband) {
      tftRusSetColor(TFT_LIGTHYELLOW, TFT_TRANS);
    } else {
      tftRusSetColor(TFT_WHITE, TFT_TRANS);
      if (langRetroEN) {
        if (screenV) tftRusPrint(String(bandRetro[n].BandName), bandRetro[n].xPosV + (But_Width / 2) + 3, bandRetro[n].yPosV + (But_Height / 2) + 9); else tftRusPrint(String(bandRetro[n].BandName), bandRetro[n].xPosH + (But_Width / 2) + 3, bandRetro[n].yPosH + (But_Height / 2) + 9);
      } else {
        if (screenV) tftRusPrint(String(bandRetro[n].BandNameRU), bandRetro[n].xPosV + (But_Width / 2) + 3, bandRetro[n].yPosV + (But_Height / 2) + 9); else tftRusPrint(String(bandRetro[n].BandNameRU), bandRetro[n].xPosH + (But_Width / 2) + 3, bandRetro[n].yPosH + (But_Height / 2) + 9);
      }
      tftRusSetColor(TFT_OLIVE, TFT_TRANS);
    }
    if (langRetroEN) {
      if (screenV) tftRusPrint(String(bandRetro[n].BandName), bandRetro[n].xPosV + (But_Width / 2) + 2, bandRetro[n].yPosV + (But_Height / 2) + 8); else tftRusPrint(String(bandRetro[n].BandName), bandRetro[n].xPosH + (But_Width / 2) + 2, bandRetro[n].yPosH + (But_Height / 2) + 8);
    } else {
      if (screenV) tftRusPrint(String(bandRetro[n].BandNameRU), bandRetro[n].xPosV + (But_Width / 2) + 2, bandRetro[n].yPosV + (But_Height / 2) + 8); else tftRusPrint(String(bandRetro[n].BandNameRU), bandRetro[n].xPosH + (But_Width / 2) + 2, bandRetro[n].yPosH + (But_Height / 2) + 8);
    }
    if ((langRetroEN and bandRetro[n].RetroBandTime[0] != 0) or (!langRetroEN and bandRetro[n].RetroBandTimeRU[0] != 0)) {
      if (screenV) tft.drawRect(bandRetro[n].xPosV, bandRetro[n].yPosV, 220, 40, TFT_OLIVE); else tft.drawRect(bandRetro[n].xPosH, bandRetro[n].yPosH, 220, 40, TFT_OLIVE);
    }
    tftRusSetFont(T1012_T);
    tftRusSetStyle(NRG_T);
    tftRusSetDatum(BL_T);
    tftRusSetColor(TFT_LIGTHYELLOW, TFT_TRANS);
    if (langRetroEN) {
      if (screenV) tftRusPrint(String(bandRetro[n].RetroBandTime), bandRetro[n].xPosV + 90, bandRetro[n].yPosV + 27); else tftRusPrint(String(bandRetro[n].RetroBandTime), bandRetro[n].xPosH + 90, bandRetro[n].yPosH + 27);
    } else {
      if (screenV) tftRusPrint(String(bandRetro[n].RetroBandTimeRU), bandRetro[n].xPosV + 90, bandRetro[n].yPosV + 27); else tftRusPrint(String(bandRetro[n].RetroBandTimeRU), bandRetro[n].xPosH + 90, bandRetro[n].yPosH + 27);
    }
  }
  spr.deleteSprite();
}

// Draws the memory editor.
void displMEMO() {

  int d = !screenV * 40;
  tft.setTextSize(2);
  tft.setTextDatum(BC_DATUM);
  tft.setTextColor(TFT_YELLOW, TFT_GREY);
  if (presetBank) tft.drawString("PRESETS", XFreqDispl + d + 120, YFreqDispl + 78); else tft.drawString("       ", XFreqDispl + d + 120, YFreqDispl + 78);
  tft.setTextSize(1);
  tftRusSetSize(1);
  tftRusSetStyle(NBL_T);
  for (int i = -1; i < (2 + screenV); i++) {
    if (MEMOdel) {
      tftTransRect(d, 120, 240, 40, TFT_RED);
    } else {
      if (i) {
        if (presetBank) tft.fillRect(d, (i * 40) + 120, 240, 40, TFT_NAVY); else tft.fillRect(d, (i * 40) + 120, 240, 40, TFT_BLACK);
      } else tft.fillRect(d, 120, 240, 40, TFT_DARKCYAN);
    }
    if (presetBank) {
      if ((currentMemo + i) >= 0 and (currentMemo + i) <= lastPreset ) {
        tftRusSetDatum(BL_T);
        tftRusSetFont(T1516_T);
        tftRusSetColor(TFT_YELLOW, TFT_TRANS);
        tftRusPrint(String(currentMemo + i + 1), d, (i * 40) + 141);
        tftRusSetColor(TFT_WHITE, TFT_TRANS);
        tftRusSetCut(0, 20);
        tftRusWidth = 12;
        tftRusPrint(String(preset[currentMemo + i].PresetName), d, (i * 40) + 157);
        tftRusSetCut(0, 0);
        tftRusSetDatum(BR_T);
        tftRusSetColor(TFT_CYAN, TFT_TRANS);
        if (preset[currentMemo + i].presetIdx < 109) tftRusPrint(String(preset[currentMemo + i].presetIdx, 2) + " MHz", d + 155, (i * 40) + 141); else tftRusPrint(String(preset[currentMemo + i].presetIdx, 0) + " KHz", d + 155, (i * 40) + 141);

        if (i) tft.setTextColor(2031, TFT_NAVY); else tft.setTextColor(2031, TFT_DARKCYAN);
        tft.drawString(band[bandFreq(preset[currentMemo + i].presetIdx)].bandName, d + 175, (i * 40) + 137);
        tft.drawRect(d + 155, (i * 40) + 124, 39, 16, 2031);

        if (i) tft.setTextColor(TFT_YELLOW, TFT_NAVY); else tft.setTextColor(TFT_YELLOW, TFT_DARKCYAN);
        tft.drawString(bandModeDesc[bandMode[bandFreq(preset[currentMemo + i].presetIdx)]], d + 215, (i * 40) + 137);
        tft.drawRect(d + 195, (i * 40) + 124, 39, 16, TFT_YELLOW);
      }
    } else {
      if ((currentMemo + i) >= 0 and (currentMemo + i) <= lastMemoBank ) {
        tftRusSetDatum(BL_T);
        tftRusSetFont(T1516_T);
        tftRusSetColor(TFT_YELLOW, TFT_TRANS);
        tftRusPrint(String(currentMemo + i + 1), d, (i * 40) + 141);
        if ((MemoBank[currentMemo + i].freq < 153 or MemoBank[currentMemo + i].freq > 30000) and !(!i and MEMOadd))  {
          if (!i and MEMOdel) {
            MEMOdel = false;
            ErrorBeep();
          }
          tftRusSetColor(TFT_WHITE, TFT_TRANS);
          tftRusPrint("empty", d, (i * 40) + 157);
        } else {
          tftRusSetColor(TFT_WHITE, TFT_TRANS);
          tftRusSetCut(0, 20);
          tftRusWidth = 12;
          if (MEMOadd and !i) tftRusPrint(String(addMemoName), d, 157); else tftRusPrint(String(MemoBank[currentMemo + i].Name), d, (i * 40) + 157);
          tftRusSetCut(0, 0);
          tftRusSetDatum(BR_T);
          tftRusSetColor(TFT_CYAN, TFT_TRANS);
          if (MEMOadd and !i) {
            if (addMemoBand == FM) tftRusPrint(String(float(addMemoFreq) / 100, 2) + " MHz", d + 155, 141); else tftRusPrint(String(addMemoFreq) + " KHz", d + 155, 141);
          } else {
            if (MemoBank[currentMemo + i].band == FM) tftRusPrint(String(float(MemoBank[currentMemo + i].freq) / 100, 2) + " MHz", d + 155, (i * 40) + 141); else tftRusPrint(String(MemoBank[currentMemo + i].freq) + " KHz", d + 155, (i * 40) + 141);
          }

          if (i) tft.setTextColor(2031, TFT_BLACK); else tft.setTextColor(2031, TFT_DARKCYAN);
          if (MEMOadd and !i) tft.drawString(band[addMemoBand].bandName, d + 175, 137); else tft.drawString(band[(MemoBank[currentMemo + i].band & 0x1F)].bandName, d + 175, (i * 40) + 137);
          tft.drawRect(d + 155, (i * 40) + 124, 39, 16, 2031);

          if (i) tft.setTextColor(TFT_YELLOW, TFT_BLACK); else tft.setTextColor(TFT_YELLOW, TFT_DARKCYAN);
          if (MEMOadd and !i) tft.drawString(bandModeDesc[addMemoMode], d + 215, 137); else tft.drawString(bandModeDesc[int(MemoBank[currentMemo + i].band / 32)], d + 215, (i * 40) + 137);
          tft.drawRect(d + 195, (i * 40) + 124, 39, 16, TFT_YELLOW);
        }
      }
    }
  }
}

// Returns the band index containing a frequency.
int bandFreq(float freq) {

  int n = 0;
  if (freq < 64 or freq > 108) {
    n = 1;
    bool flag = false;
    while (n < 29 and !flag) if (freq >= band[n].minimumFreq and freq <= band[n].maximumFreq) flag = true; else n++;
  }
  return n;
}

// ---------------- WiFi station configuration screen ----------------
//
// El driver WiFi del ESP32 NO se puede inicializar desde la app del radio:
// WiFi.mode()/disconnect()/begin() reinician el subsistema SPI de la flash
// y corrompen el ultimo frame del TFT_eSPI, dejando la pantalla en blanco.
//
// Solucion:
//   1) En setup() se hace UNA SOLA VEZ:
//        WiFi.persistent(false);
//        WiFi.mode(WIFI_STA);
//        WiFi.disconnect(false, false);
//      (ver setup()).
//   2) La pantalla WiFi NUNCA vuelve a llamar a WiFi.mode().
//   3) El scan es ASINCRONO (WiFi.scanNetworks(true, true)) y se consulta
//      con WiFi.scanComplete() desde wifiTick(). No bloquea el loop, no
//      toca SPI durante el scan y no corrompe el frame.
//   4) WiFi.begin() es no bloqueante; se lanza en un tick separado del
//      dibujo, tras un guard de 80 ms.
//   5) WiFi.disconnect(false, false) solo se usa al pulsar DESCONECTAR o
//      CANCELAR, tambien tras un guard.

static bool     wifiEnterRequested   = false;   // hay que dibujar la pantalla de entrada
static uint32_t wifiEnterMs          = 0;
static uint32_t wifiDrawGuardMs      = 0;       // instante del ultimo dibujo completo
static bool     wifiConnectRequested = false;   // hay que lanzar WiFi.begin()
static bool     wifiDisconnectReq    = false;   // hay que lanzar WiFi.disconnect()
static uint8_t  wifiScanTries        = 0;       // intentos de arrancar el scan (maximo 3)
static uint32_t wifiScanRetryAt      = 0;       // instante a partir del cual se puede reintentar
static uint32_t wifiScanStartedMs    = 0;       // instante del ultimo scanNetworks()
static bool     wifiScanRunning      = false;   // scanNetworks(true) lanzado y aun sin resultado
static bool     wifiScanFailedSeen   = false;   // ya vimos WIFI_SCAN_FAILED (para no tratar -2 como fallo inmediato)

#define WIFI_TFT_GUARD_MS   80

// Dibuja un boton rectangular redondeado con etiqueta centrada.
static void wifiDrawButton(int x, int y, int w, int h, const String &label, uint16_t fill = TFT_NAVY) {
  tft.fillRoundRect(x + 1, y + 1, w - 2, h - 2, 5, fill);
  tft.drawRoundRect(x + 1, y + 1, w - 2, h - 2, 5, TFT_CYAN);
  tft.setTextDatum(MC_DATUM);
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE, fill);
  tft.drawString(label, x + w / 2, y + h / 2);
}

// Numero de filas visibles en la lista de redes.
static int wifiListVisibleRows() {
  const int W = tft.width();
  const int H = tft.height();
  const bool portrait = (H > W);
  const int bottomY = H - 42;
  const int rowTop = 54;
  const int rowH = portrait ? 27 : 23;
  return (bottomY - rowTop - 4) / rowH;
}

// Repinta la pantalla WiFi completa segun wifiUiPage.
void wifiDrawScreen() {
  if (!wifiScreen) return;
  const int W = tft.width();
  const int H = tft.height();
  const bool portrait = (H > W);
  const int bottomY = H - 42;

  tft.fillScreen(TFT_BLACK);
  tft.setTextDatum(TC_DATUM);
  tft.setTextSize(2);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.drawString("CONFIGURACION WIFI", W / 2, 5);
  tft.drawFastHLine(8, 30, W - 16, TFT_DARKGREY);
  tft.setTextSize(1);
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);

  if (wifiUiPage == WIFI_UI_SCAN) {
    tft.drawString("Buscando redes WiFi disponibles...", 10, 55);
    tft.drawString(wifiMessage, 10, 78);
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.drawString("Por favor espera...", 10, 105);
    wifiDrawButton(8, bottomY, W - 16, 34, "VOLVER");
  }
  else if (wifiUiPage == WIFI_UI_LIST) {
    tft.drawString(wifiMessage.length() ? wifiMessage : "Selecciona una red:", 10, 36);
    const int rowTop = 54;
    const int rowH = portrait ? 27 : 23;
    const int visible = wifiListVisibleRows();
    for (int row = 0; row < visible; ++row) {
      const int idx = wifiListOffset + row;
      if (idx >= wifiNetworkCount) break;
      const int yy = rowTop + row * rowH;
      const uint16_t bg = wifiNetworkSecure[idx] ? TFT_DARKCYAN : TFT_DARKGREEN;
      tft.fillRect(8, yy, W - 16, rowH - 2, bg);
      tft.setTextColor(TFT_WHITE, bg);
      String name = wifiNetworks[idx];
      const int maxChars = portrait ? 23 : 34;
      if ((int)name.length() > maxChars) name = name.substring(0, maxChars - 1) + "~";
      tft.drawString(name, 13, yy + 4);
      tft.setTextDatum(TR_DATUM);
      tft.drawString(String(wifiNetworkRSSI[idx]) + " dBm", W - 13, yy + 4);
      tft.setTextDatum(TL_DATUM);
    }
    wifiDrawButton(4, bottomY, W / 3 - 6, 34, "BUSCAR");
    wifiDrawButton(W / 3 + 2, bottomY, W / 3 - 4, 34, "MAS REDES");
    wifiDrawButton(2 * W / 3 + 2, bottomY, W / 3 - 6, 34, "VOLVER");
    if (wifiNetworkCount == 0) {
      tft.setTextColor(TFT_YELLOW, TFT_BLACK);
      tft.drawString("No se encontraron redes.", 10, 90);
    } else {
      const int page = (wifiListOffset / visible) + 1;
      const int pages = (wifiNetworkCount + visible - 1) / visible;
      tft.setTextDatum(TR_DATUM);
      tft.setTextColor(TFT_YELLOW, TFT_BLACK);
      tft.drawString(String(page) + "/" + String(pages), W - 10, 36);
      tft.setTextDatum(TL_DATUM);
    }
  }
  else if (wifiUiPage == WIFI_UI_PASSWORD) {
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.drawString("Red: " + wifiSelectedSSID, 8, 36);
    String shown = wifiPassword;
    const int maxPwdChars = portrait ? 22 : 34;
    if ((int)shown.length() > maxPwdChars) shown = "..." + shown.substring(shown.length() - maxPwdChars + 3);
    tft.fillRect(8, 51, W - 96, 25, TFT_DARKGREY);
    tft.setTextColor(TFT_WHITE, TFT_DARKGREY);
    tft.drawString(shown, 13, 58);
    wifiDrawButton(W - 82, 49, 74, 29, wifiSymbolMode ? "ABC" : "!#");

    const char *rowsNormal[] = {"1234567890", "qwertyuiop", "asdfghjkl;", "zxcvbnm-_."};
    const char *rowsSymbols[] = {"!@#$%^&*()", "-_=+[]{};:", ",.?/\\|~`'\"", "<>*+()[]{}"};
    tft.setTextDatum(TL_DATUM);
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    String hint = wifiMessage;
    const int hintMax = portrait ? 36 : 48;
    if ((int)hint.length() > hintMax) hint = hint.substring(0, hintMax - 1);
    tft.drawString(hint, 8, 80);
    const int keyTop = portrait ? 105 : 94;
    const int keyH = portrait ? 34 : 24;
    const int keyW = W / 10;
    for (int r = 0; r < 4; ++r) {
      String row = wifiSymbolMode ? String(rowsSymbols[r]) : String(rowsNormal[r]);
      for (int c = 0; c < 10; ++c) {
        const int xx = c * keyW;
        const int yy = keyTop + r * keyH;
        const char ch = (c < (int)row.length()) ? row[c] : ' ';
        tft.fillRoundRect(xx + 1, yy + 1, keyW - 2, keyH - 2, 3, TFT_NAVY);
        tft.drawRoundRect(xx + 1, yy + 1, keyW - 2, keyH - 2, 3, TFT_DARKCYAN);
        if (ch != ' ') {
          String label(ch);
          if (wifiUpperCase && !wifiSymbolMode && ch >= 'a' && ch <= 'z') label.toUpperCase();
          tft.setTextDatum(MC_DATUM);
          tft.setTextColor(TFT_WHITE, TFT_NAVY);
          tft.drawString(label, xx + keyW / 2, yy + keyH / 2);
        }
      }
    }
    const int actionY = H - 39;
    wifiDrawButton(2, actionY, W / 4 - 3, 36, "CANCEL");
    wifiDrawButton(W / 4 + 1, actionY, W / 4 - 3, 36, "ESPACIO");
    wifiDrawButton(W / 2 + 1, actionY, W / 4 - 3, 36, "BORRAR");
    wifiDrawButton(3 * W / 4 + 1, actionY, W / 4 - 3, 36, "CONECTAR", TFT_DARKGREEN);
    tft.setTextDatum(TR_DATUM);
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.drawString(wifiUpperCase ? "MAYUS" : "minus", W - 8, 36);
  }
  else if (wifiUiPage == WIFI_UI_CONNECTING) {
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.drawString("Conectando a:", 10, 65);
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.drawString(wifiSelectedSSID, 10, 85);
    tft.setTextColor(TFT_CYAN, TFT_BLACK);
    tft.drawString(wifiMessage.length() ? wifiMessage : "Esperando respuesta del punto de acceso...", 10, 115);
    wifiDrawButton(8, bottomY, W - 16, 34, "CANCELAR");
  }
  else if (wifiUiPage == WIFI_UI_CONNECTED) {
    tft.setTextDatum(TC_DATUM);
    tft.setTextSize(2);
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.drawString("WIFI CONECTADO", W / 2, 55);
    tft.setTextSize(1);
    tft.setTextDatum(TL_DATUM);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.drawString("Red: " + WiFi.SSID(), 12, 100);
    tft.setTextColor(TFT_CYAN, TFT_BLACK);
    tft.drawString("Direccion IP:", 12, 130);
    tft.setTextSize(2);
    tft.drawString(WiFi.localIP().toString(), 12, 151);
    wifiDrawButton(8, bottomY, W / 2 - 12, 34, "DESCONECTAR", TFT_MAROON);
    wifiDrawButton(W / 2 + 4, bottomY, W / 2 - 12, 34, "VOLVER");
  }
  wifiDrawGuardMs = millis();
}

// Entrada a la pantalla WiFi. Solo dibuja. La radio WiFi ya esta inicializada
// desde setup(), asi que aqui no se llama nunca a WiFi.mode().
void wifiEnterScreen() {
  wifiScreen = true;
  remoteWifiTrying = false;
  elapsedSaver = millis();
  FirstLayer = ThirdLayer = ForthLayer = false;
  SecondLayer = false;
  wifiPassword = "";
  wifiSymbolMode = false;
  wifiUpperCase = false;
  x = y = 0;

  // Liberar el sprite global por si quedo vivo de las pantallas DECODERS.
  spr.deleteSprite();

  wifiConnectRequested = false;
  wifiDisconnectReq    = false;
  wifiScanRunning      = false;
  wifiScanFailedSeen   = false;
  wifiScanTries        = 0;
  wifiScanRetryAt      = 0;
  wifiNetworkCount     = 0;
  wifiListOffset       = 0;

  if (WiFi.status() == WL_CONNECTED) {
    wifiUiPage  = WIFI_UI_CONNECTED;
    wifiMessage = "Conectado";
  } else {
    wifiUiPage  = WIFI_UI_SCAN;
    wifiMessage = "Escaneando redes...";
  }
  wifiDrawScreen();
}

// Pide un escaneo ASINCRONO. Marca la peticion y deja que wifiTick() la lance
// tras el guard del TFT. NO bloquea.
void wifiStartScan() {
  wifiNetworkCount   = 0;
  wifiListOffset     = 0;
  wifiUiPage         = WIFI_UI_SCAN;
  wifiMessage        = "Escaneando redes...";
  wifiScanRunning    = false;
  wifiScanFailedSeen = false;
  wifiScanTries      = 0;
  wifiScanRetryAt    = 0;
  wifiDrawScreen();
  // El scan real lo lanza wifiTick() tras WIFI_TFT_GUARD_MS.
}

// Pide desconectar de la red (lo ejecuta wifiTick() tras el guard del TFT). Lo usa el control remoto por el puerto serie.
void wifiRequestDisconnect() {
  remoteWifiRetryPending = false;
  remoteWifiTrying = false;
  wifiDisconnectReq = true;
}

// Inicia la conexion. WiFi.begin() es no bloqueante, pero se lanza en el
// siguiente tick para no pisar un posible fillScreen en curso.
void wifiStartConnection() {
  if (!wifiSelectedSSID.length()) {
    wifiMessage = "Selecciona primero una red.";
    wifiDrawScreen();
    return;
  }
  wifiConnectStarted   = millis();
  remoteWifiFail       = 0;
  wifiUiPage           = WIFI_UI_CONNECTING;
  wifiMessage          = "Conectando...";
  wifiDrawScreen();
  wifiConnectRequested = true;
}

// Maquina de estados no bloqueante. Se llama desde loop() mientras
// wifiScreen == true. NUNCA llama a WiFi.mode(); el driver ya esta
// inicializado desde setup().
void wifiTick() {
  if (!wifiScreen) return;

  const uint32_t now = millis();

  // ---- Fase 0: guard tras cualquier dibujo antes de tocar WiFi ----
  if (wifiDisconnectReq) {
    if (now - wifiDrawGuardMs < WIFI_TFT_GUARD_MS) return;
    wifiDisconnectReq = false;
    WiFi.disconnect(false, false);
    return;
  }
  if (wifiConnectRequested) {
    if (now - wifiDrawGuardMs < WIFI_TFT_GUARD_MS) return;
    wifiConnectRequested = false;
    WiFi.begin(wifiSelectedSSID.c_str(), wifiPassword.c_str());
    return;
  }

  // ---- Fase 1: lanzar el scan asincrono si toca ----
  if (wifiUiPage == WIFI_UI_SCAN && !wifiScanRunning && wifiScanFailedSeen == false) {
    if (now - wifiDrawGuardMs < WIFI_TFT_GUARD_MS) return;
    if ((int32_t)(now - wifiScanRetryAt) < 0) return;      // esperando entre intentos
    WiFi.scanDelete();
    const int r = WiFi.scanNetworks(true, true);   // async
    wifiScanStartedMs = now;
    if (r == WIFI_SCAN_FAILED) {
      // Arrancar el scan puede fallar un instante (por ejemplo si la ESP32 esta intentando conectarse a la red guardada):
      // se corta ese intento de conexion y se reintenta hasta 3 veces con 500 ms entre intentos.
      if (++wifiScanTries < 3) {
        if (WiFi.status() != WL_CONNECTED) WiFi.disconnect(false, false);
        wifiScanRetryAt = now + 500;
      } else {
        wifiScanFailedSeen = true;
      }
    } else {
      wifiScanRunning = true;
    }
    return;
  }

  // ---- Fase 2: recoger el resultado del scan ----
  if (wifiUiPage == WIFI_UI_SCAN) {
    const int n = WiFi.scanComplete();
    if (n >= 0) {
      wifiNetworkCount = min(n, 24);
      for (int i = 0; i < wifiNetworkCount; ++i) {
        wifiNetworks[i]      = WiFi.SSID(i);
        wifiNetworkRSSI[i]   = WiFi.RSSI(i);
        wifiNetworkSecure[i] = (WiFi.encryptionType(i) != WIFI_AUTH_OPEN);
      }
      WiFi.scanDelete();
      wifiListOffset = 0;
      wifiMessage    = wifiNetworkCount ? "Selecciona una red:" : "No se encontraron redes.";
      wifiUiPage     = WIFI_UI_LIST;
      wifiScanRunning = false;
      wifiDrawScreen();
      remoteWifiReportScan();
    } else if (n == WIFI_SCAN_FAILED) {
      // Si el core devuelve -2, esperar al menos 2 s antes de darlo por fallo.
      if (wifiScanFailedSeen || (now - wifiScanStartedMs) > 2000) {
        wifiScanRunning    = false;
        wifiScanFailedSeen = true;
        wifiMessage        = "Error al buscar redes. Pulsa BUSCAR de nuevo.";
        wifiUiPage         = WIFI_UI_LIST;
        wifiDrawScreen();
        remoteWifiScanFailed();
      }
    }
    return;
  }

  // ---- Fase 3: estado de la conexion ----
  if (wifiUiPage == WIFI_UI_CONNECTING) {
    const wl_status_t st = WiFi.status();
    if (st == WL_CONNECTED) {
      wifiCredSave(wifiSelectedSSID, wifiPassword);
      remoteWifiFail = 0;
      wifiUiPage  = WIFI_UI_CONNECTED;
      wifiMessage = "Conectado";
      wifiDrawScreen();
    } else if (st == WL_CONNECT_FAILED || st == WL_NO_SSID_AVAIL || st == WL_CONNECTION_LOST) {
      wifiUiPage = WIFI_UI_PASSWORD;
      remoteWifiFail = (st == WL_NO_SSID_AVAIL) ? 1 : 2;
      if (st == WL_NO_SSID_AVAIL)       wifiMessage = "ERROR: no se encuentra esa red.";
      else if (st == WL_CONNECT_FAILED) wifiMessage = "ERROR: clave incorrecta o conexion rechazada.";
      else                              wifiMessage = "ERROR: conexion perdida.";
      wifiDrawScreen();
      wifiDisconnectReq = true;
    } else if (now - wifiConnectStarted >= WIFI_CONNECT_TIMEOUT_MS) {
      wifiUiPage        = WIFI_UI_PASSWORD;
      remoteWifiFail = 3;
      wifiMessage       = "TIME OUT: no se pudo conectar en 20 segundos.";
      wifiDrawScreen();
      wifiDisconnectReq = true;
    }
    return;
  }

  // ---- Fase 4: si estabamos conectados y se cae la red ----
  if (wifiUiPage == WIFI_UI_CONNECTED && WiFi.status() != WL_CONNECTED) {
    wifiUiPage  = WIFI_UI_LIST;
    wifiMessage = "Conexion perdida. Buscando redes...";
    wifiStartScan();
    return;
  }
}

// Gestion del toque. Solo cambia estado y encola peticiones; nunca bloquea.
void wifiHandleTouch(uint16_t tx, uint16_t ty) {
  if (!wifiScreen) return;
  const int W = tft.width();
  const int H = tft.height();
  const bool portrait = (H > W);
  const int bottomY = H - 42;

  if (wifiUiPage == WIFI_UI_SCAN) {
    if (ty >= bottomY) {
      wifiScreen  = false;
      SecondLayer = false;
      DrawFila();
    }
    return;
  }

  if (wifiUiPage == WIFI_UI_LIST) {
    const int rowTop = 54;
    const int rowH = portrait ? 27 : 23;
    const int visible = wifiListVisibleRows();
    if (ty >= bottomY) {
      if (tx < W / 3) {
        wifiStartScan();
      } else if (tx < (2 * W) / 3) {
        if (wifiNetworkCount > visible) {
          wifiListOffset += visible;
          if (wifiListOffset >= wifiNetworkCount) wifiListOffset = 0;
        }
        wifiDrawScreen();
      } else {
        wifiScreen  = false;
        SecondLayer = false;
        DrawFila();
      }
      return;
    }
    if (ty >= rowTop && wifiNetworkCount > 0) {
      const int row = (ty - rowTop) / rowH;
      const int idx = wifiListOffset + row;
      if (row < visible && idx < wifiNetworkCount) {
        wifiSelectedSSID = wifiNetworks[idx];
        wifiPassword     = "";
        wifiMessage      = wifiNetworkSecure[idx]
                           ? "Introduce la contrasena de la red."
                           : "Red abierta: deja la contrasena vacia.";
        wifiUiPage       = WIFI_UI_PASSWORD;
        wifiDrawScreen();
      }
    }
    return;
  }

  if (wifiUiPage == WIFI_UI_PASSWORD) {
    const int actionY = H - 39;
    if (ty >= actionY) {
      const int action = (tx * 4) / W;
      if (action == 0) {
        wifiUiPage  = WIFI_UI_LIST;
        wifiMessage = "Selecciona una red:";
        wifiDrawScreen();
      } else if (action == 1) {
        if (wifiPassword.length() < 63) wifiPassword += ' ';
        wifiDrawScreen();
      } else if (action == 2) {
        if (wifiPassword.length()) wifiPassword.remove(wifiPassword.length() - 1);
        wifiDrawScreen();
      } else {
        wifiStartConnection();
      }
      return;
    }
    if (ty >= 49 && ty < 80 && tx >= W - 90) {
      wifiSymbolMode = !wifiSymbolMode;
      wifiDrawScreen();
      return;
    }
    if (ty >= 30 && ty < 48 && tx >= W - 96) {
      wifiUpperCase = !wifiUpperCase;
      wifiDrawScreen();
      return;
    }
    const int keyTop = portrait ? 105 : 94;
    const int keyH = portrait ? 34 : 24;
    if (ty >= keyTop && ty < keyTop + 4 * keyH) {
      const int row = (ty - keyTop) / keyH;
      const int col = min(9, (tx * 10) / W);
      const char *rowsNormal[] = {"1234567890", "qwertyuiop", "asdfghjkl;", "zxcvbnm-_."};
      const char *rowsSymbols[] = {"!@#$%^&*()", "-_=+[]{};:", ",.?/\\|~`'\"", "<>*+()[]{}"};
      const char *src = wifiSymbolMode ? rowsSymbols[row] : rowsNormal[row];
      const int len = strlen(src);
      if (col < len && wifiPassword.length() < 63) {
        char ch = src[col];
        if (wifiUpperCase && !wifiSymbolMode && ch >= 'a' && ch <= 'z') ch = (char)toupper((unsigned char)ch);
        wifiPassword += ch;
        wifiDrawScreen();
      }
    }
    return;
  }

  if (wifiUiPage == WIFI_UI_CONNECTING) {
    if (ty >= bottomY) {
      wifiUiPage        = WIFI_UI_PASSWORD;
      wifiMessage       = "Conexion cancelada.";
      wifiDrawScreen();
      wifiDisconnectReq = true;
    }
    return;
  }

  if (wifiUiPage == WIFI_UI_CONNECTED && ty >= bottomY) {
    if (tx < W / 2) {
      wifiMessage = "Desconectado. Buscando redes...";
      wifiAutoSet(false);
      wifiStartScan();
      wifiDisconnectReq = true;
    } else {
      wifiScreen  = false;
      SecondLayer = false;
      DrawFila();
    }
  }
}

// Draws the current page of the SETUP menu.
void displSETUP() {

  int d = !screenV * 40;
  if (!screenV) {
    for (int n = 1; n <= 20; n++) {
      tft.fillRect(40 - (n * 2), 40, 2, 160, ((int(n / 2) * 4096) + (n * 32)));
      tft.fillRect((n * 2) + 278, 40, 2, 160, ((int(n / 2) * 4096) + (n * 32)));
    }
  }
  // Clear the complete settings text area. Some pages draw four rows down to y=190;
  // the old 100 px clear left stale labels/highlights from the previous page underneath.
  tft.fillRect(d, 20, 240, 180, TFT_BLACK);

  tft.setTextSize(2);
  tft.setTextDatum(BR_DATUM);
  tft.setTextColor(TFT_LIGTHYELLOW, TFT_BLACK);

  switch (pageSetup) {
    case 0:
      tft.drawString("SI473X", 240 + d, 40);
      displSETUPitem     ("FM start 64 MHz  ", 80,  prevVHFon, (VHFon != prevVHFon));
      displSETUPitem     ("Seek AM 1 KHz    ", 120,  prevseekAccuracy, (seekAccuracy != prevseekAccuracy));
      break;
    case 1:
      tft.drawString("USAGE", 240 + d, 40);
      displSETUPitem     ("RDS only FMbutton", 40,  !prevRDSalways, (RDSalways != prevRDSalways));
      displSETUPitem     ("Digit backlight  ", 80,  prevdigitLigth, (digitLigth != prevdigitLigth));
      displSETUPitem     ("Memo in preset   ", 120, prevmemoPreset, (memoPreset != prevmemoPreset));
      displSETUPitem     ("Retro language RU", 160, !prevlangRetroEN, (langRetroEN != prevlangRetroEN));
      break;
    case 2:
      tft.drawString("DISPLAY", 240 + d, 40);
      displSETUPitem     ("Screen saver     ", 40,  prevsaverOn, (saverOn != prevsaverOn));
      displSETUPitem     ("Display light off", 80,  prevdisplayOff, (displayOff != prevdisplayOff));
      displSETUPitemValue("Saver time in min", 120, String(prevsaverTime), (saverTime != prevsaverTime));
      displSETUPitem     ("Vertical screen  ", 160, prevscreenV, (screenV != prevscreenV));
      break;
    case 3:
      tft.drawString("SCAN", 240 + d, 40);
      displSETUPitemValue("Minimum scale    ", 40,  String("x" + String(int(1 / prevminSCANstep))), (minSCANstep != prevminSCANstep));
      displSETUPitemValue("Maximum scale    ", 80,  String("1:" + String(int(prevmaxSCANstep))), (maxSCANstep != prevmaxSCANstep));
      displSETUPitem     ("Auto scale       ", 120, prevautoSCANstep, (autoSCANstep != prevautoSCANstep));
      displSETUPitem     ("Scan accuracy    ", 160, prevSCANaccuracy, (SCANaccuracy != prevSCANaccuracy));
      break;
    case 4:
      tft.drawString("HARDWARE", 240 + d, 40);
      displSETUPitem     ("Battery show     ", 80,  prevbatShow, (batShow != prevbatShow));
      displSETUPitem     ("Beeper On        ", 120, prevbeeperOn, (beeperOn != prevbeeperOn));
      displSETUPitem     ("Bright disp power", 160, prevdisplayPower, (displayPower != prevdisplayPower));
      break;
    case 5:
      tft.drawString("DEFAULT", 240 + d, 40);
      displSETUPitem     ("Load default Memo", 80,  prevloadMemory, (loadMemory != prevloadMemory));
      displSETUPitem     ("Reset to factory ", 120, prevloadDefault, (loadDefault != prevloadDefault));
      break;
  }
}

// Draws a checkbox item of the SETUP menu.
void displSETUPitem(String itemName, int pos, bool state, bool changed) {

  int d = !screenV * 40;
  if (changed) tftTransRect(d, pos + 2, 240, 36, 0xC000);
  tft.drawRect(d, pos + 5, 30, 30, TFT_WHITE);
  if (state) tft.fillRect(d + 5, pos + 10, 20, 20, TFT_WHITE);
  tftRusSetSize(1);
  tftRusSetStyle(NBL_T);
  tftRusSetDatum(BL_T);
  tftRusSetFont(T1516_T);
  tftRusSetColor(TFT_WHITE, TFT_TRANS);
  tftRusWidth = 12;
  tftRusPrint(itemName, d + 40, pos + 30);
}

// Draws a value item of the SETUP menu.
void displSETUPitemValue(String itemName, int pos, String state, bool changed) {

  int d = !screenV * 40;
  if (changed) tftTransRect(d, pos + 2, 280, 36, 0xC000);
  tft.drawRect(d, pos + 5, 30, 30, TFT_WHITE);
  tft.setTextSize(1);
  tft.setTextDatum(BC_DATUM);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString(state, d + 15, pos + 25);
  tftRusSetSize(1);
  tftRusSetStyle(NBL_T);
  tftRusSetDatum(BL_T);
  tftRusSetFont(T1516_T);
  tftRusSetColor(TFT_WHITE, TFT_TRANS);
  tftRusWidth = 12;
  tftRusPrint(itemName, d + 40, pos + 30);
}

// Restores the default options after confirmation.
void defaultSETUP() {

  if (confirm("LOAD DEFAULT?") == 1) {
    prevVHFon = true;
    prevseekAccuracy = false;

    prevRDSalways = true;
    prevdigitLigth = true;
    prevmemoPreset = false;
    prevlangRetroEN = true;

    prevsaverOn = true;
    prevdisplayOff = false;
    prevsaverTime = 10;
    prevscreenV = false;

    prevminSCANstep = 0.125;
    prevmaxSCANstep = 8;
    prevautoSCANstep = true;
    prevSCANaccuracy = true;

    prevbatShow = false;
    prevbeeperOn = true;
    prevdisplayPower = false;

    prevloadMemory = false;
    prevloadDefault = false;
  }
  drawList(L_SETUP,"SETUP");
  if (!pageSetup) drawButton(L_SETUP, 0, B_BLOCK);
  if (pageSetup == maxPageSetup) drawButton(L_SETUP, 1, B_BLOCK);
}

// Changes the setting at a touched position of the SETUP page.
void changeSETUP(int pos) {

  switch (pageSetup) {
    case 0:
      switch (pos) {
        case 1:
          prevVHFon = !prevVHFon;
          break;
        case 2:
          prevseekAccuracy = !prevseekAccuracy;
          break;
      }
      break;
    case 1:
      switch (pos) {
        case 0:
          prevRDSalways = !prevRDSalways;
          break;
        case 1:
          prevdigitLigth = !prevdigitLigth;
          break;
        case 2:
          prevmemoPreset = !prevmemoPreset;
          break;
        case 3:
          prevlangRetroEN = !prevlangRetroEN;
          break;
      }
      break;
    case 2:
      switch (pos) {
        case 0:
          prevsaverOn = !prevsaverOn;
          break;
        case 1:
          prevdisplayOff = !prevdisplayOff;
          break;
        case 2:
          if (prevsaverTime == 2) prevsaverTime = 5;
          else
          if (prevsaverTime == 5) prevsaverTime = 10;
          else
          if (prevsaverTime == 10) prevsaverTime = 30;
          else
          if (prevsaverTime == 30) prevsaverTime = 2;
          break;
        case 3:
          prevscreenV = !prevscreenV;
          break;
      }
      break;
    case 3:
      switch (pos) {
        case 0:
          prevminSCANstep *= 2;
          if (prevminSCANstep == 1) prevminSCANstep = 0.125;
          break;
        case 1:
          prevmaxSCANstep *= 2;
          if (prevmaxSCANstep == 16) prevmaxSCANstep = 1;
          break;
        case 2:
          prevautoSCANstep = !prevautoSCANstep;
          break;
        case 3:
          prevSCANaccuracy = !prevSCANaccuracy;
          break;
      }
      break;
    case 4:
      switch (pos) {
        case 1:
          prevbatShow = !prevbatShow;
          break;
        case 2:
          prevbeeperOn = !prevbeeperOn;
          break;
        case 3:
          prevdisplayPower = !prevdisplayPower;
          break;
      }
      break;
    case 5:
      switch (pos) {
        case 1:
          prevloadMemory = !prevloadMemory;
          if (prevloadMemory) prevloadDefault = false;
          break;
        case 2:
          prevloadDefault = !prevloadDefault;
          if (prevloadDefault) prevloadMemory = false;
          break;
      }
      break;
  }
}

// Saves the options if they changed (reboots when the orientation changed).
void saveSETUP() {

  if (VHFon != prevVHFon or langRetroEN != prevlangRetroEN or beeperOn != prevbeeperOn or digitLigth != prevdigitLigth or loadMemory != prevloadMemory or
      batShow != prevbatShow or memoPreset != prevmemoPreset or loadDefault != prevloadDefault or saverOn != prevsaverOn or saverTime != prevsaverTime or
      screenV != prevscreenV or displayOff != prevdisplayOff or minSCANstep != prevminSCANstep or maxSCANstep != prevmaxSCANstep or
      autoSCANstep != prevautoSCANstep or SCANaccuracy != prevSCANaccuracy or displayPower != prevdisplayPower or RDSalways != prevRDSalways or
      seekAccuracy != prevseekAccuracy) {
    int n = confirm("SAVE CHANGES?");
    if (n == 1) {
      if (VHFon != prevVHFon) {
        VHFon = prevVHFon;
        if (VHFon) band[0].minimumFreq = 6400; else band[0].minimumFreq = 8750;
        si4735.setSeekFmLimits(band[0].minimumFreq, band[0].maximumFreq);
        if (!bandIdx) si4735.setFM(band[0].minimumFreq, band[0].maximumFreq, band[0].currentFreq, band[0].currentStep);
      }
      if (memoPreset != prevmemoPreset) {
        memoPreset = prevmemoPreset;
        presetLoad();
        presetSort();
      }
      if (loadDefault != prevloadDefault) {
        loadDefault = prevloadDefault;
        if (loadDefault) storage.chkDigit = 32; else storage.chkDigit = 64;
      }
      if (screenV != prevscreenV) {
        screenV = prevscreenV;
        screenRotate();
      }
      langRetroEN = prevlangRetroEN;
      beeperOn = prevbeeperOn;
      digitLigth = prevdigitLigth;
      loadMemory = prevloadMemory;
      batShow = prevbatShow;
      saverOn = prevsaverOn;
      saverTime = prevsaverTime;
      displayOff = prevdisplayOff;
      minSCANstep = prevminSCANstep;
      maxSCANstep = prevmaxSCANstep;
      autoSCANstep = prevautoSCANstep;
      SCANaccuracy = prevSCANaccuracy;
      displayPower = prevdisplayPower;
      RDSalways = prevRDSalways;
      seekAccuracy = prevseekAccuracy;
      if (SCANaccuracy) countScanSignal = 3; else countScanSignal = 1;

      if (loadMemory or loadDefault) {
        if (confirm("REEBOOT NOW?") == 1) {
          tft.fillRect(!screenV * 40, 40, 240, 120, TFT_BLACK);
          tft.setTextSize(2);
          tft.setTextDatum(BC_DATUM);
          tft.setTextColor(TFT_WHITE, TFT_BLACK);
          tft.drawString("REBOOTING...", 160 - (screenV * 40), 100);
          delay(5000);
          ESP.restart();
        }
      }
    } else if (n == -1) {
      drawList(L_SETUP,"SETUP");
      if (!pageSetup) drawButton(L_SETUP, 0, B_BLOCK);
      if (pageSetup == maxPageSetup) drawButton(L_SETUP, 1, B_BLOCK);
      SETUPbut = true;
    }
  }
}

// YES / NO pop-up; returns 1 for YES.
int confirm(String text) {

  int d = !screenV * 40;
  if (!screenV) tftTransRect(0, 0, 320, 240, TFT_MAROON); else tftTransRect(0, 0, 240, 320, TFT_MAROON);
  tft.fillRect(d, 40, 240, 120, TFT_BLACK);
  tft.setTextSize(2);
  tft.setTextDatum(BC_DATUM);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString(String(text), 120 + d, 80);
  drawButtons(L_CONFIRM);
  int n = -1;
  while (n < 0 and (elapsedSaver + 120000) > millis()) {
    presStat = tft.getTouch(&x, &y);
    n = jamButton(L_CONFIRM);
  }
  if (n >= 0) {
    elapsedSaver = millis();
    x = y = 0;
  }
  return n;
}

// Draws a semi-transparent (dithered) rectangle.
void tftTransRect(int x, int y, int w, int h, uint16_t c) {

  bool z = 0;
  for (int i = x; i < x + w; i++) {
    for (int j = y; j < y + h; j += 2) {
      tft.drawPixel(i, j + z, c);
    }
    z = !z;
  }
}

// Name of the selected preset group.
String presetNameLoad() {

  String ret = "";
  for (int i = 0; i <= lastGroup; i++) if (group[i].groupIdx == PresetId) ret = String(group[i].PresetName);
  return (String) ret;
}

// Builds the preset list of the selected group.
void presetLoad() {

  int count = 0;
  for (int i = 0; i <= lastMemory; i++) {
    if (memory[i].memoryGroup == "" and presetBank) {
        preset[count].presetIdx = memory[i].memoryIdx;
        preset[count].PresetName = memory[i].MemoryName;
        count++;
    } else {
      int n = strlen(memory[i].memoryGroup) + 1;
      char p[n];
      char *pp = memory[i].memoryGroup;
      for (int j = 0; j < n; j++) p[j] = pp[j];
      char *str = strtok(p, " ");
      while (str != NULL) {
        if (String(str) == String(PresetId) or String(str) == "ALL") {
          preset[count].presetIdx = memory[i].memoryIdx;
          preset[count].PresetName = memory[i].MemoryName;
          preset[count].presetPos = 0;
          count++;
        }
        str = strtok(NULL, " ");
      }
    }
  }

  if (memoPreset and !presetBank) {
    for (int i = 0; i <= lastMemoBank; i++) {
      if (MemoBank[i].freq >= 153 and MemoBank[i].freq <= 30000) {
        if (MemoBank[i].band) preset[count].presetIdx = MemoBank[i].freq; else preset[count].presetIdx = float(MemoBank[i].freq) / 100;
        preset[count].PresetName = MemoBank[i].Name;
        int j = 19;
        while (j > 0 and (MemoBank[i].Name[j] == char(32) or MemoBank[i].Name[j] == char(0))) j--;
        preset[count].PresetName[j + 1] = NULL;
        preset[count].presetPos = 0;
        count++;
      }
    }
  }

  lastPreset = count - 1;
}

// Sorts presets by frequency.
void presetSort() {

  for (int i = 0; i < lastPreset; i++) {
    for (int j = i + 1; j <= lastPreset; j++) {
      if (preset[j].presetIdx < preset[i].presetIdx) {
        float f = preset[i].presetIdx;
        char *n = preset[i].PresetName;
        preset[i].presetIdx = preset[j].presetIdx;
        preset[i].PresetName = preset[j].PresetName;
        preset[j].presetIdx = f;
        preset[j].PresetName = n;
      }
    }
  }
}

// Computes the positions of the stations on the retro scale.
void presetSetPos() {

  currentRetroScale = bandRetro[RETROband].scale;
  int y = random(3);
  float tmpPos[12];
  for (int i = 0; i <= lastPreset; i++) {
    if (preset[i].presetIdx >= bandRetro[RETROband].minimumFreq and preset[i].presetIdx <= bandRetro[RETROband].maximumFreq) {
      int j = 0;
      while (j < 12) {
        if (tmpPos[j] <= (((preset[i].presetIdx) * currentRetroScale) - ((tftRusLength(preset[i].PresetName) * 8) + 60))) j = 12;
        j++;
      }
      if (j == 12) {
        for (int n = 0; n < 12; n++) tmpPos[n] = 0;
        currentRetroScale++;
        i = -1;
      } else {
        while (tmpPos[y] > (((preset[i].presetIdx) * currentRetroScale) - ((tftRusLength(preset[i].PresetName) * 8) + 60))) {
          y += random(1, 3);
          if (y > 11) y = random(3);
        }
        tmpPos[y] = (preset[i].presetIdx) * currentRetroScale;
        preset[i].presetPos = RetroStationPos[y];
      }
    }
  }
}

// Sets the text scale.
void tftRusSetSize(float siz) {

  tftRusSize = siz;
}

// Sets text and background colour.
void tftRusSetColor(uint16_t color, int32_t back) {

  tftRusColor = color;
  tftRusBack = back;
}

// Sets the text alignment.
void tftRusSetDatum(int datum) {

  tftRusDatum = datum;
}

// Sets the font style.
void tftRusSetStyle(int style) {

  tftRusStyle = style;
  tftRusWidth = 8 + (tftRusFont * 4) + (2 * !(tftRusStyle & 0x02)) + tftRusFont;
}

// Selects the font.
void tftRusSetFont(int font) {

  tftRusFont = font;
  tftRusWidth = 8 + (tftRusFont * 4) + (2 * !(tftRusStyle & 0x02)) + tftRusFont;
}

// Prints only a part of the text (used for scrolling).
void tftRusSetCut(int beg, int con) {

  tftRusBeginChar = beg;
  tftRusContChar = con;
}

// Prints text (Latin and Cyrillic) with the current tftRus settings.
void tftRusPrint(String text, int x, int y) {

  int curcount;
  int cd = 0;
  int tmpLen = tftRusLength(text);
  if (tmpLen > tftRusContChar and tftRusContChar) tmpLen = tftRusContChar;
  uint8_t ascii[tmpLen];
  int textLength = 0;

  for (int i = 0; i < text.length(); i++) {
    if (char(text[i]) >= 208) i++;
    if (textLength >= tftRusBeginChar and ((textLength - tftRusBeginChar) < tftRusContChar or !tftRusContChar)) ascii[textLength - tftRusBeginChar] = char(text[i]) - 32;
    textLength++;
  }
  textLength -= tftRusBeginChar;
  if (textLength > tftRusContChar and tftRusContChar) textLength = tftRusContChar;

  if (textLength and (tftRusColor >= 0 or tftRusBack >= 0)) {

    y -= (tftRusSize * (12 + (tftRusFont * 4)));
    if (tftRusDatum > 0) x -= tftRusSize * tftRusWidth * textLength;
    if (tftRusDatum == 0) x -= tftRusSize * tftRusWidth * textLength / 2;

    for (int i = 0; i < textLength; i++) {
      for (int xx = 0; xx < tftRusWidth; xx++) {
        if (tftRusStyle > 3) {
          cd = (2 + tftRusFont) * tftRusSize;
          curcount = tftRusCursiveLevel - 1;
        }
        for (int yb = 0; yb < 2; yb++ ) {

          unsigned short by;
          unsigned short byp;
          if (tftRusFont) {
            if (xx > 10) {
              by = 0x00;
            } else {
              by = Tahoma15x16[(ascii[i] * 22) + (xx * 2) + yb];
            }
            if ((tftRusStyle & 0x01) and xx > 0 and xx < 12) byp = Tahoma15x16[(ascii[i] * 22) + ((xx - 1) * 2) + yb];
          } else {
            if (xx > 6) {
              by = 0x00;
            } else {
              by = Tahoma10x12[(ascii[i] * 14) + (xx * 2) + yb];
            }
            if ((tftRusStyle & 0x01) and xx > 0 and xx < 8) byp = Tahoma10x12[(ascii[i] * 14) + ((xx - 1) * 2) + yb];
          }

          for (int yy = 0; yy < (8 - (yb * 4 * (1 - tftRusFont)) - (tftRusBottomCut * (yb * (2 + tftRusFont)))); yy++ ) {
            bool bi = (by >> yy) & 0x01;
            if ((tftRusStyle & 0x01) and xx > 0 and xx < (8 + (4 * tftRusFont))) bi = bi | ((byp >> yy) & 0x01);
            for (int sy = 0; sy < tftRusSize; sy++) {
              for (int sx = 0; sx < tftRusSize; sx++) {

                if (bi) {
                  if (tftRusColor >= 0) tft.drawPixel(x + (i * tftRusSize * tftRusWidth) + (xx * tftRusSize) + sx + cd, y + (yb * tftRusSize * 8) + (yy * tftRusSize) + sy, tftRusColor);
                } else {
                  if (tftRusBack >= 0) tft.drawPixel(x + (i * tftRusSize * tftRusWidth) + (xx * tftRusSize) + sx + cd, y + (yb * tftRusSize * 8) + (yy * tftRusSize) + sy, tftRusBack);
                }

              }
              if (tftRusStyle > 3) {
                if (curcount) {
                  curcount--;
                } else {
                  curcount = tftRusCursiveLevel - 1;
                  cd--;
                }
              }
            }
          }
        }
      }
    }
  }
}

// Number of characters.
int tftRusLength(String text) {

  int textsize = 0;
  for (int i = 0; i < text.length(); i++) if (char(text[i]) < 208) textsize++;
  return (int) textsize;
}

// Width in pixels.
int tftRusTextWidth(String text) {

  return (int) (tftRusLength(text) * tftRusWidth * tftRusSize) + (trunc(tftRusStyle / 4) * tftRusCursiveLevel * tftRusSize);
}

// Draws every button of a layer in the normal state.
void drawButtons(uint8_t lay) {

  for (int n = 0 ; n <= lastBut; n++) if (but[n].layout == lay) drawBut(n, B_NORMAL, "");
}

// Draws the button with this id on the given layer in a given state.
void drawButton(uint8_t lay, uint8_t num, uint8_t state) {

  int n = 0;
  bool flag = false;
  while (n <= lastBut && !flag) {
    if (but[n].layout == lay && but[n].num == num) {
      flag = true;
      drawBut(n, state, "");
    }
    n++;
  }
}

// Same as above, with a replacement label.
void drawButton(uint8_t lay, uint8_t num, uint8_t state, String altText) {

  int n = 0;
  bool flag = false;
  while (n <= lastBut && !flag) {
    if (but[n].layout == lay && but[n].num == num) {
      flag = true;
      drawBut(n, state, altText);
    }
    n++;
  }
}

// Waits until the finger is lifted (at most maxMs).
void waitTouchRelease(uint16_t maxMs) {

  uint16_t tx = 0, ty = 0;
  uint8_t up = 0;
  const uint32_t t0 = millis();
  while (millis() - t0 < maxMs) {
    if (tft.getTouch(&tx, &ty)) up = 0; else if (++up >= 2) break;
    delay(4);
  }
}

// Pause after a press: ends as soon as the finger is lifted (or a fixed delay when UI_FAST_RESPONSE is 0).
void uiPause(uint16_t ms) {

#if UI_FAST_RESPONSE
  delay(UI_MIN_PAUSE_MS);
  if (ms > UI_MIN_PAUSE_MS) waitTouchRelease(ms - UI_MIN_PAUSE_MS);
#else
  delay(ms);
#endif
}

// Switches between the three main pages (L_FIRST, L_THIRD, L_FORTH). Only the button area is repainted.
void DrawMenuPage(uint8_t page) {

#if FAST_PAGE_SWITCH
  FirstLayer  = (page == L_FIRST);
  SecondLayer = false;
  ThirdLayer  = (page == L_THIRD);
  ForthLayer  = (page == L_FORTH);
  if (page == L_FIRST) DrawButFila();
  else if (page == L_THIRD) DrawButThla();
  else {

    if (screenV) tft.fillRect(0, 160, 240, 160, TFT_BLACK);
    else { tft.fillRect(240, 0, 80, 240, TFT_BLACK); tft.fillRect(0, 160, 240, 80, TFT_BLACK); }
    drawButtons(L_FORTH);
  }
  DrawVolumeIndicator();
  VolumeIndicator(si4735.getVolume());
  DrawBatteryIndicator();
  elapsedBat = 0;
#else
  FirstLayer  = (page == L_FIRST);
  SecondLayer = false;
  ThirdLayer  = (page == L_THIRD);
  ForthLayer  = (page == L_FORTH);
  if (page == L_FIRST) DrawFila(); else if (page == L_THIRD) DrawThla(); else DrawForth();
#endif
}

// Returns the id of the button under the touch point (or -1) and flashes it as pressed.
int jamButton(uint8_t lay) {

  int res = -1;
  int n = 0;
  bool flag = false;
  while (n <= lastBut && !flag) {
    if (but[n].layout == lay) {
      if (screenV) {
        if (x >= (but[n].xPosV) && x < (but[n].xPosV + butHitW(n)) && y >= (but[n].yPosV) && y < (but[n].yPosV + But_Height)) flag = true;
      } else {
        if (x >= (but[n].xPosH) && x < (but[n].xPosH + butHitW(n)) && y >= (but[n].yPosH) && y < (but[n].yPosH + But_Height)) flag = true;
      }
      if (flag and but[n].Name[0] != 0 and !(but[n].Name[0] == ' ' and but[n].Name[1] == 0)) {
        res = but[n].num;
        if (!butBlock[n]) {
          drawBut(n, B_JAM, "");
          uiPause(200);
          Beep(1, 0);
          x = y = 0;
        }
      }
    }
    n++;
  }
  return res;
}


// Paints the face of a button: gradient, border, accent bar (NORMAL) or LED (SELECT).
void drawBtnFace(TFT_eSprite &s, int fx, int fw, uint8_t type, uint8_t state) {
  static const uint8_t inset[6] = { 4, 2, 1, 1, 0, 0 };
  const BtnStyle &st = btnStyle(type, state);
  const int fy = 2;
  const int fh = But_Height - 4;
  for (int row = 0; row < fh; row++) {
    int ins = 0;
    if (row < 6) ins = inset[row];
    else if (row >= fh - 6) ins = inset[fh - 1 - row];
    s.drawFastHLine(fx + ins, fy + row, fw - (2 * ins), btnLerp565(st.top, st.bottom, (row * 255) / (fh - 1)));
  }
  s.drawRoundRect(fx, fy, fw, fh, 6, st.border);
  if (state == B_NORMAL) {
    s.fillRoundRect(fx + 10, fy + fh - 4, fw - 20, 2, 1, st.accent);
  } else if (state == B_SELECT) {
    s.fillCircle(fx + fw - 9, fy + 9, 3, st.accent);
  }
}

// Draws one button of the table in a given state (alt = replacement label). "<" and ">" are drawn as arrows.
void drawBut(uint8_t id, uint8_t state, String alt) {
  const int side = navSide(but[id].Name);
  const int w = side ? NAV_HIT_W : But_Width;
  const int type = but[id].type;
  const int px = screenV ? but[id].xPosV : but[id].xPosH;
  const int py = screenV ? but[id].yPosV : but[id].yPosH;
  if (alt == "") alt = but[id].Name;
  if (alt == "") state = B_BLOCK;
  butBlock[id] = (state == B_BLOCK);

  spr.createSprite(w, But_Height);
  spr.fillScreen(COLOR_BACKGROUND);
  drawBtnFace(spr, 2, w - 4, type, state);

  const uint16_t fg = btnStyle(type, state).text;
  if (side == 0) {
    spr.setTextColor(fg);
    spr.setTextSize(2);
    spr.setTextDatum(MC_DATUM);
    spr.setTextPadding(0);
    spr.drawString(alt, w / 2, (But_Height / 2) - 1);
  } else {
    const int cx = w / 2;
    const int cy = But_Height / 2;
    // "<" points left; ">" points right.
    spr.fillTriangle(cx + (side * 6), cy, cx - (side * 4), cy - 8, cx - (side * 4), cy + 8, fg);
  }
  spr.pushSprite(px, py);
  spr.deleteSprite();

}

// Applies the screen rotation and touch calibration of the chosen orientation.
void screenRotate() {

  if (screenV) {
    tft.setRotation(0);
    tft.setTouch(calDataV);
  } else {
    tft.setRotation(1);
    tft.setTouch(calDataH);
  }
}

// Debug helper: prints a text on the screen.
void view(String text, int x, int y) {

  tftRusSetFont(T1012_T);
  tftRusSetSize(1);
  tftRusSetColor(TFT_WHITE, TFT_BLACK);
  tftRusSetDatum(BL_T);
  tftRusSetStyle(BOL_T);
  tftRusPrint(text, x, y);
}
