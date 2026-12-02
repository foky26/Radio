//  Button types: they select the colour family used by drawBut().
#define B_BLUE    	0   // regular function button
#define B_GREEN   	1   // navigation / back / OK
#define B_GOLD    	2   // retro screen

//  Layers (screens that own a group of buttons).
#define L_FIRST   	0   // main menu, page 1: TUNE
#define L_THIRD   	1   // main menu, page 2: TOOLS
#define L_HAM     	2
#define L_BAND    	3
#define L_FREQ    	4
#define L_BANDW_SSB	5
#define L_BANDW_AM 	6
#define L_BANDW_FM 	7
#define L_STEP_AM 	8
#define L_STEP_FM  	9
#define L_MODE    	10
#define L_SCAN    	11
#define L_RETRO   	12
#define L_MEMO    	13
#define L_SETUP   	14
#define L_CONFIRM   15
#define L_FORTH     16  // main menu, page 3: DECODERS

//  Button table. Columns: {id, layer, type, label, x vert, y vert, x hori, y hori}
//  - The id is what the sketch tests after jamButton(); it does NOT depend on the position,
//    so a button can be moved freely just by editing its coordinates.
//  - The three main pages share the same geometry, so every page looks the same:
//      vertical   : 3 columns x 4 rows below y=160
//      horizontal : 3x2 block below y=160 + a 6-slot column on the right edge
//  - The last slot of every main page holds two adjacent half-width page buttons:
//    "<" (id 12) goes to the previous page and ">" (id 11) goes to the next page.
But but[] PROGMEM = {
  // ---- Page 1 - TUNE: where to listen (BAND, HAM, FREQ), how (MODE, BANDW, STEP), signal chain (AGC, ATT, BFO, MUTE, VOL)
  {9,   L_FIRST,       B_BLUE,  "BAND",     0, 160,   0, 160},
  {0,   L_FIRST,       B_BLUE,  "HAM",     80, 160,  80, 160},
  {2,   L_FIRST,       B_BLUE,  "FREQ",   160, 160, 160, 160},
  {6,   L_FIRST,       B_BLUE,  "MODE",     0, 200,   0, 200},
  {7,   L_FIRST,       B_BLUE,  "BANDW",   80, 200,  80, 200},
  {8,   L_FIRST,       B_BLUE,  "STEP",   160, 200, 160, 200},
  {3,   L_FIRST,       B_BLUE,  "AGC",      0, 240, 240,  80},
  {10,  L_FIRST,       B_BLUE,  "ATT",     80, 240, 240, 120},
  {1,   L_FIRST,       B_BLUE,  "BFO",    160, 240, 240, 160},
  {4,   L_FIRST,       B_BLUE,  "MUTE",     0, 280, 240,   0},
  {5,   L_FIRST,       B_BLUE,  "VOL",     80, 280, 240,  40},
  {12,  L_FIRST,       B_GREEN, "<",      160, 280, 240, 200},
  {11,  L_FIRST,       B_GREEN, ">",      200, 280, 280, 200},

  // ---- Page 2 - TOOLS: seek / scan, stations and memories (MEMO, FM, RETRO), squelch, RDS, info, backlight, setup
  {1,   L_THIRD,       B_BLUE,  "<< DN",    0, 160,   0, 160},
  {0,   L_THIRD,       B_BLUE,  ">> UP",   80, 160,  80, 160},
  {9,   L_THIRD,       B_BLUE,  "SCAN",   160, 160, 160, 160},
  {5,   L_THIRD,       B_BLUE,  "MEMO",     0, 200,   0, 200},
  {4,   L_THIRD,       B_BLUE,  "FM",      80, 200,  80, 200},
  {10,  L_THIRD,       B_BLUE,  "RETRO",  160, 200, 160, 200},
  {8,   L_THIRD,       B_BLUE,  "SQLCH",    0, 240, 240,   0},
  {3,   L_THIRD,       B_BLUE,  "RDS",     80, 240, 240,  40},
  {2,   L_THIRD,       B_BLUE,  "INFO",   160, 240, 240,  80},
  {6,   L_THIRD,       B_BLUE,  "LIGHT",    0, 280, 240, 120},
  {7,   L_THIRD,       B_BLUE,  "SETUP",   80, 280, 240, 160},
  {12,  L_THIRD,       B_GREEN, "<",      160, 280, 240, 200},
  {11,  L_THIRD,       B_GREEN, ">",      200, 280, 280, 200},

  // ---- Page 3 - DECODERS: text modes on the first row (RTTY, CW), image modes on the second (SSTV, WEFAX)
  {0,   L_FORTH,       B_BLUE,  "RTTY",     0, 160,   0, 160},
  {9,   L_FORTH,       B_BLUE,  "CW",      80, 160,  80, 160},
  {1,   L_FORTH,       B_BLUE,  "SSTV",     0, 200,   0, 200},
  {8,   L_FORTH,       B_BLUE,  "WEFAX",   80, 200,  80, 200},
  // Inactive placeholders fill every unused button position on the DECODERS page.
  {10,  L_FORTH,       B_BLUE,  "WIFI",   160, 160, 240,   0},
  {10,  L_FORTH,       B_BLUE,  "",       160, 200, 240,  40},
  {10,  L_FORTH,       B_BLUE,  "",         0, 280, 160, 160},
  {10,  L_FORTH,       B_BLUE,  "",        80, 280, 160, 200},
  {10,  L_FORTH,       B_BLUE,  "",         0, 240, 240,  80},
  {10,  L_FORTH,       B_BLUE,  "",        80, 240, 240, 120},
  {10,  L_FORTH,       B_BLUE,  "",       160, 240, 240, 160},
  {12,  L_FORTH,       B_GREEN, "<",      160, 280, 240, 200},
  {11,  L_FORTH,       B_GREEN, ">",      200, 280, 280, 200},

  // ---- Amateur radio band selector
  {3,   L_HAM,         B_BLUE,  "800M",     0,  80,  40,  80},
  {4,   L_HAM,         B_BLUE,  "630M",     0, 120,  40, 120},
  {5,   L_HAM,         B_BLUE,  "160M",     0, 160,  40, 160},
  {8,   L_HAM,         B_BLUE,  "80M",      0, 200,  40, 200},
  {10,  L_HAM,         B_BLUE,  "60M",     80,  80, 120,  80},
  {12,  L_HAM,         B_BLUE,  "40M",     80, 120, 120, 120},
  {15,  L_HAM,         B_BLUE,  "30M",     80, 160, 120, 160},
  {18,  L_HAM,         B_BLUE,  "20M",     80, 200, 120, 200},
  {21,  L_HAM,         B_BLUE,  "16M",    160,  80, 200,  80},
  {23,  L_HAM,         B_BLUE,  "14M",    160, 120, 200, 120},
  {25,  L_HAM,         B_BLUE,  "12M",    160, 160, 200, 160},
  {28,  L_HAM,         B_BLUE,  "10M",    160, 200, 200, 200},

  // ---- Broadcast / shortwave band selector
  {0,   L_BAND,        B_GREEN, "FM",       0,  80,   0,  80},
  {1,   L_BAND,        B_GREEN, "LW",      80,  80,  80,  80},
  {2,   L_BAND,        B_GREEN, "MW",     160,  80, 160,  80},
  {6,   L_BAND,        B_BLUE,  "120M",     0, 120, 240,  80},
  {7,   L_BAND,        B_BLUE,  "90M",     80, 120,   0, 120},
  {9,   L_BAND,        B_BLUE,  "75M",    160, 120,  80, 120},
  {11,  L_BAND,        B_BLUE,  "49M",      0, 160, 160, 120},
  {13,  L_BAND,        B_BLUE,  "41M",     80, 160, 240, 120},
  {14,  L_BAND,        B_BLUE,  "31M",    160, 160,   0, 160},
  {16,  L_BAND,        B_BLUE,  "25M",      0, 200,  80, 160},
  {17,  L_BAND,        B_BLUE,  "22M",     80, 200, 160, 160},
  {19,  L_BAND,        B_BLUE,  "19M",    160, 200, 240, 160},
  {20,  L_BAND,        B_BLUE,  "17M",      0, 240,   0, 200},
  {22,  L_BAND,        B_BLUE,  "15M",     80, 240,  80, 200},
  {24,  L_BAND,        B_BLUE,  "13M",    160, 240, 160, 200},
  {26,  L_BAND,        B_BLUE,  "11M",      0, 280, 240, 200},
  {27,  L_BAND,        B_BLUE,  "CB",      80, 280, 240,   0},
  {29,  L_BAND,        B_BLUE,  "SW",     160, 280, 240,  40},

  // ---- Numeric keypad for direct frequency entry
  {0,   L_FREQ,        B_BLUE,  "1",        0, 160,   0, 120},
  {1,   L_FREQ,        B_BLUE,  "2",       80, 160,  80, 120},
  {2,   L_FREQ,        B_BLUE,  "3",      160, 160, 160, 120},
  {3,   L_FREQ,        B_BLUE,  "4",        0, 200,   0, 160},
  {4,   L_FREQ,        B_BLUE,  "5",       80, 200,  80, 160},
  {5,   L_FREQ,        B_BLUE,  "6",      160, 200, 160, 160},
  {6,   L_FREQ,        B_BLUE,  "7",        0, 240,   0, 200},
  {7,   L_FREQ,        B_BLUE,  "8",       80, 240,  80, 200},
  {8,   L_FREQ,        B_BLUE,  "9",      160, 240, 160, 200},
  {9,   L_FREQ,        B_BLUE,  ".",       80, 280, 240, 160},
  {10,  L_FREQ,        B_BLUE,  "0",        0, 280, 240, 200},
  {11,  L_FREQ,        B_GREEN, "OK",     160, 280, 240, 120},
  {12,  L_FREQ,        B_GREEN, "DEL",    160, 120, 240,  80},
  {13,  L_FREQ,        B_GREEN, "CLS",     80, 120, 240,  40},
  {14,  L_FREQ,        B_GREEN, "X",        0, 120, 240,   0},

  // ---- Bandwidth list - SSB
  {0,   L_BANDW_SSB,   B_BLUE,  "1.2",     20, 150, 220, 100},
  {1,   L_BANDW_SSB,   B_BLUE,  "2.2",    140, 150,  20, 150},
  {2,   L_BANDW_SSB,   B_BLUE,  "3.0",     20, 200, 120, 150},
  {3,   L_BANDW_SSB,   B_BLUE,  "4.0",    140, 200, 220, 150},
  {4,   L_BANDW_SSB,   B_BLUE,  "0.5",     20, 100,  20, 100},
  {5,   L_BANDW_SSB,   B_BLUE,  "1.0",    140, 100, 120, 100},

  // ---- Bandwidth list - AM
  {0,   L_BANDW_AM,    B_BLUE,  "6.0",     80, 250, 120, 200},
  {1,   L_BANDW_AM,    B_BLUE,  "4.0",    140, 200, 220, 150},
  {2,   L_BANDW_AM,    B_BLUE,  "3.0",     20, 200, 120, 150},
  {3,   L_BANDW_AM,    B_BLUE,  "2.0",     20, 150, 220, 100},
  {4,   L_BANDW_AM,    B_BLUE,  "1.0",     20, 100,  20, 100},
  {5,   L_BANDW_AM,    B_BLUE,  "1.8",    140, 100, 120, 100},
  {6,   L_BANDW_AM,    B_BLUE,  "2.5",    140, 150,  20, 150},

  // ---- Bandwidth list - FM
  {0,   L_BANDW_FM,    B_BLUE,  "AUTO",    80, 200, 120, 200},
  {1,   L_BANDW_FM,    B_BLUE,  "110",     20, 100,  60, 100},
  {2,   L_BANDW_FM,    B_BLUE,  "84",     140, 100, 180, 100},
  {3,   L_BANDW_FM,    B_BLUE,  "60",      20, 150,  60, 150},
  {4,   L_BANDW_FM,    B_BLUE,  "40",     140, 150, 180, 150},

  // ---- Tuning step - AM
  {1,   L_STEP_AM,     B_BLUE,  "1KHz",    20, 120,  60, 120},
  {5,   L_STEP_AM,     B_BLUE,  "5KHz",   140, 120, 180, 120},
  {9,   L_STEP_AM,     B_BLUE,  "9KHz",    20, 180,  60, 180},
  {10,  L_STEP_AM,     B_BLUE,  "10KHz",  140, 180, 180, 180},

  // ---- Tuning step - FM
  {10,  L_STEP_FM,     B_BLUE,  "100KHz",  20, 120,  60, 120},
  {1,   L_STEP_FM,     B_BLUE,  "10KHZ",  140, 120, 180, 120},

  // ---- Modulation selector
  {1,   L_MODE,        B_BLUE,  "LSB",     20, 120,  60, 120},
  {2,   L_MODE,        B_BLUE,  "USB",    140, 120, 180, 120},
  {3,   L_MODE,        B_BLUE,  "AM",      20, 180,  60, 180},
  {4,   L_MODE,        B_BLUE,  "CW",     140, 180, 180, 180},

  // ---- Band scanner
  {0,   L_SCAN,        B_BLUE,  "SCALE",    0, 280,   0, 200},
  {1,   L_SCAN,        B_BLUE,  "PAUSE",   80, 280,  80, 200},
  {2,   L_SCAN,        B_BLUE,  "STEP",     0, 240, 160, 200},
  {3,   L_SCAN,        B_GREEN, "BACK",   160, 280, 240, 200},
  {4,   L_SCAN,        B_BLUE,    "",        80, 240, 240, 120},
  {4,   L_SCAN,        B_BLUE,    "",       160, 240, 240, 160},

  // ---- Retro (analog dial) screen
  {0,   L_RETRO,       B_GOLD,  "CITY",     0, 240,   0, 200},
  {1,   L_RETRO,       B_GOLD,  "BAND",     0, 280,  80, 200},
  {2,   L_RETRO,       B_GOLD,  "VOL",     80, 280, 160, 200},
  {3,   L_RETRO,       B_GOLD,  "BACK",   160, 280, 240, 200},
  {4,   L_RETRO,       B_GOLD,  "",       80, 240, 240, 120},
  {4,   L_RETRO,       B_GOLD,  "",      160, 240, 240, 160},

  // ---- Memory editor
  {0,   L_MEMO,        B_BLUE,  "EDIT",     0, 280,   0, 200},
  {1,   L_MEMO,        B_BLUE,  "ADD",     80, 240,  80, 200},
  {2,   L_MEMO,        B_BLUE,  "DEL",     80, 280, 160, 200},
  {3,   L_MEMO,        B_GREEN, "BACK",   160, 280, 240, 200},
  {4,   L_MEMO,        B_BLUE,    "",         0, 240, 240, 120},
  {4,   L_MEMO,        B_BLUE,    "",       160, 240, 240, 160},

  // ---- Setup menu
  {0,   L_SETUP,       B_BLUE,  "PREV",     0, 240,   0, 200},
  {1,   L_SETUP,       B_BLUE,  "NEXT",     0, 280,  80, 200},
  {2,   L_SETUP,       B_BLUE,  "RESET",  160, 240, 160, 200},
  {3,   L_SETUP,       B_GREEN, "EXIT",   160, 280, 240, 200},
  {4,   L_SETUP,       B_BLUE,    "",        80, 240, 240, 120},
  {4,   L_SETUP,       B_BLUE,    "",        80, 280, 240, 160},

  // ---- Yes / No confirmation
  {1,   L_CONFIRM,     B_GREEN, "YES",     20, 100,  60, 100},
  {0,   L_CONFIRM,     B_BLUE,  "NO",     140, 100, 180, 100}
};
