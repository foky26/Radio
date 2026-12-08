#pragma once
#include <Arduino.h>

// Página web recortada para control de la radio por WiFi/WebSocket.
// Elimina: Serial (Web Serial), configuración WiFi, consola serie y modo Demo.
// Conserva: controles de radio, RDS, bandas, receptor, DECODERS (RTTY/CW/SSTV).
const char INDEX_HTML[] PROGMEM = R"ATS25PAGE(
<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Control de radio ATS25 (WiFi)</title>
<style>
:root {
  color-scheme: dark;
  --bg: #070d16;
  --panel: #0d1927;
  --panel2: #12243a;
  --line: #1f3550;
  --text: #d7ecff;
  --dim: #6f8aa6;
  --cyan: #00bee6;
  --green: #00e68c;
  --amber: #ffc400;
  --red: #ff5d6c;
  --seg-off: #1a2230;
}
* { box-sizing: border-box; }
html, body { margin: 0; background: var(--bg); color: var(--text); font: 15px/1.45 system-ui, "Segoe UI", Roboto, sans-serif; }
button, input, select { font: inherit; color: inherit; }
button {
  background: var(--panel2); border: 1px solid var(--line); border-radius: 6px; padding: 7px 12px; cursor: pointer;
  min-height: 36px; transition: background .12s, border-color .12s;
}
button:hover:not(:disabled) { background: #183252; border-color: var(--cyan); }
button:focus-visible, input:focus-visible, select:focus-visible, summary:focus-visible { outline: 2px solid var(--cyan); outline-offset: 2px; }
button:disabled { opacity: .38; cursor: not-allowed; }
button.on { background: #0a4a62; border-color: var(--cyan); color: #fff; }
button.go { background: #0a5a3f; border-color: var(--green); }
button.stop { background: #5a1c26; border-color: var(--red); }
input[type=text], input[type=number], select {
  background: #08111c; border: 1px solid var(--line); border-radius: 6px; padding: 7px 10px; min-height: 36px;
}
.wrap { max-width: 1180px; margin: 0 auto; padding: 14px; }
header.top { display: flex; flex-wrap: wrap; gap: 10px; align-items: center; padding: 6px 0 14px; border-bottom: 1px solid var(--line); }
header.top h1 { font-size: 18px; margin: 0 auto 0 0; font-weight: 600; letter-spacing: .01em; }
.dot { width: 10px; height: 10px; border-radius: 50%; background: var(--red); display: inline-block; margin-right: 6px; }
.dot.ok { background: var(--green); }
.dot.wait { background: var(--amber); }
#connState { color: var(--dim); }
.grid { display: grid; grid-template-columns: minmax(0, 1.55fr) minmax(0, 1fr); gap: 18px; margin-top: 16px; }
@media (max-width: 900px) { .grid { grid-template-columns: 1fr; } }
section { border-top: 1px solid var(--line); padding: 14px 0 6px; }
section:first-child { border-top: 0; padding-top: 0; }
section.dial:first-child { border-top: 1px solid var(--line); padding-top: 16px; }
h2 { font-size: 14px; margin: 0 0 10px; color: var(--dim); font-weight: 600; }

section.dial { background: var(--panel); border: 1px solid var(--line); border-radius: 10px; padding: 16px 18px 14px; }
.dial-row { display: flex; align-items: flex-end; gap: 14px; flex-wrap: wrap; }
#segs { height: 74px; display: flex; gap: 6px; align-items: flex-end; }
#segs svg { height: 100%; width: auto; }
.unit { color: var(--amber); font-size: 20px; padding-bottom: 6px; }
.badges { display: flex; gap: 8px; margin-left: auto; align-items: center; flex-wrap: wrap; }
.badge { border: 1px solid var(--line); border-radius: 5px; padding: 3px 10px; background: #08111c; font-variant-numeric: tabular-nums; }
.badge.hi { border-color: var(--cyan); color: var(--cyan); }
.badge.st { border-color: var(--green); color: var(--green); }
.meter { margin-top: 14px; display: grid; grid-template-columns: 1fr auto; gap: 6px 16px; align-items: center; }
.bar { height: 14px; border-radius: 3px; background: #08111c; border: 1px solid var(--line); overflow: hidden; position: relative; }
.bar i { display: block; height: 100%; width: 0; background: linear-gradient(90deg, var(--cyan), var(--green) 70%, var(--amber)); transition: width .25s; }
.meter small { color: var(--dim); font-variant-numeric: tabular-nums; }
.tune { margin-top: 14px; display: flex; flex-wrap: wrap; gap: 8px; align-items: center; }
.tune input { width: 130px; }
.seek-row { display:flex; justify-content:flex-end; gap:8px; margin-top:8px; }
.seek-row button { min-width:118px; }
.rds-display { margin-top:12px; padding-top:10px; border-top:1px solid var(--line); }
.rds-display .rds-top { margin-top:0; }
.rds-display .rds-msg { min-height:2.4em; }
.note { margin-top: 10px; color: var(--amber); display: none; }
.note.show { display: block; }

.bands { display: flex; flex-wrap: wrap; gap: 6px; margin-bottom: 8px; }
.bands button { min-width: 54px; padding: 6px 8px; }
.row { display: flex; flex-wrap: wrap; gap: 6px; align-items: center; margin-bottom: 10px; }
.row label { color: var(--dim); min-width: 74px; }
.vol { display: flex; gap: 10px; align-items: center; margin-bottom: 10px; }
.vol input[type=range] { flex: 1; accent-color: var(--cyan); }
.vol output { width: 28px; text-align: right; font-variant-numeric: tabular-nums; }

.hint { color: var(--dim); font-size: 13px; }
.rds-top { display: flex; align-items: baseline; gap: 14px; margin: 4px 0 6px; }
.rds-ps { font: 600 22px/1.2 ui-monospace, "Cascadia Mono", Consolas, monospace; letter-spacing: .14em; color: var(--amber); }
.rds-time { color: var(--dim); font-variant-numeric: tabular-nums; }
.rds-msg { min-height: 2.9em; padding: 8px 10px; background: #08111c; border: 1px solid var(--line); border-radius: 6px; overflow-wrap: anywhere; }
.rds-msg.empty { color: var(--dim); }
.hist { margin: 8px 0 0; padding-left: 20px; max-height: 190px; overflow: auto; color: var(--dim); font-size: 13px; }
.hist li { margin-bottom: 4px; }
.hist b { color: var(--text); font-weight: 500; }
#term {
  background: #050a11; border: 1px solid var(--line); border-radius: 8px; padding: 10px; height: 230px; overflow: auto;
  font: 14px/1.4 ui-monospace, "Cascadia Mono", Consolas, monospace; white-space: pre-wrap; word-break: break-all; margin: 8px 0;
}
details { margin-top: 14px; border-top: 1px solid var(--line); padding-top: 10px; }
summary { cursor: pointer; color: var(--dim); }
.toast {
  position: fixed; left: 50%; bottom: 20px; transform: translateX(-50%); background: #3a1a22; border: 1px solid var(--red);
  border-radius: 8px; padding: 8px 16px; display: none; z-index: 9;
}
.toast.show { display: block; }
.sstv-canvas {
  width: 100%; max-width: 480px; aspect-ratio: 4 / 3; background: #000;
  border: 1px solid var(--line); border-radius: 6px; image-rendering: pixelated; display: block;
}
.sstv-info {
  margin-top: 6px; color: var(--dim);
  font: 13px/1.4 ui-monospace, "Cascadia Mono", Consolas, monospace;
  min-height: 1.4em;
}
.wefax-canvas {
  width: 100%; max-width: 640px; aspect-ratio: 320 / 196; height: auto;
  background: #000; border: 1px solid var(--line); border-radius: 6px;
  image-rendering: pixelated; display: block;
}
@media (prefers-reduced-motion: reduce) { * { transition: none !important; } }
</style>
</head>
<body>
<div class="wrap">
  <header class="top">
    <h1>Control de radio ATS25</h1>
    <span><span class="dot" id="dot"></span><span id="connState">Conectando…</span></span>
  </header>

  <div class="grid">
    <main>
      <section class="dial" aria-label="Sintonía">
        <div class="dial-row">
          <div id="segs" role="img" aria-label="Frecuencia"></div>
          <div class="unit" id="unit">kHz</div>
          <div class="badges">
            <span class="badge hi" id="bMode">--</span>
            <span class="badge" id="bBand">--</span>
            <span class="badge st" id="bStereo" hidden>STEREO</span>
          </div>
        </div>
        <div class="meter">
          <div class="bar" title="Intensidad de señal"><i id="rssiBar"></i></div>
          <small id="rssiTxt">RSSI -- dBµV · SNR -- dB</small>
        </div>
        <div class="tune">
          <button id="tm10" title="Bajar 10 pasos">«</button>
          <button id="tm1" title="Bajar un paso">‹</button>
          <button id="tp1" title="Subir un paso">›</button>
          <button id="tp10" title="Subir 10 pasos">»</button>
          <input type="text" id="freqIn" inputmode="decimal" placeholder="Ej.: 7074.25 · 98.5 MHz" aria-label="Frecuencia">
          <button id="btnGo">Ir</button>
          <span id="stepTxt" style="color:var(--dim)"></span>
        </div>
        <div class="seek-row">
          <button id="btnSearchDown" title="Buscar la siguiente emisora hacia abajo">SEARCH DOWN</button>
          <button id="btnSearchUp" title="Buscar la siguiente emisora hacia arriba">SEARCH UP</button>
        </div>
        <div class="note" id="busyNote">Hay un menú abierto en la radio: ciérralo para poder sintonizar desde aquí.</div>
      </section>

      <section class="rds-display" aria-label="Información RDS">
        <div class="rds-top"><span class="rds-ps" id="rdsPs">--------</span><span class="rds-time" id="rdsTime"></span></div>
        <div class="rds-msg empty" id="rdsMsg" aria-live="polite">Sin mensaje</div>
      </section>

      <section aria-label="Bandas">
        <h2>Bandas de radiodifusión</h2>
        <div class="bands" id="bandsBC"></div>
        <h2>Radioaficionados</h2>
        <div class="bands" id="bandsHAM"></div>
      </section>
    </main>

    <aside>
      <section aria-label="Receptor">
        <div class="vol">
          <button id="btnMute">Silencio</button>
          <input type="range" id="vol" min="0" max="63" value="0" aria-label="Volumen">
          <output id="volOut">0</output>
        </div>
        <div class="row"><label>Modo</label><span id="modes"></span></div>
        <div class="row"><label>Ancho banda</label><select id="bw"></select></div>
        <div class="row"><label>Paso</label><select id="step"></select></div>
        <div class="row"><label>AGC</label><button id="btnAgc">AGC</button></div>
      </section>

      <section aria-label="RDS">
        <h2>RDS (solo FM)</h2>
        <div class="row"><button id="btnRds">RDS</button><span id="rdsHint" class="hint"></span></div>
      </section>

      <section aria-label="Decodificadores">
        <h2>Decodificadores</h2>
        <details id="textDecoderPanel">
          <summary>DECODIFICADORES DE TEXTO · RTTY / CW</summary>
          <div class="row" style="margin-top:8px">
            <button id="decRtty">RTTY</button><button id="decCw">CW</button>
            <button id="textStop" class="stop">Parar</button><span id="textDecInfo" class="hint"></span>
          </div>
          <div class="row" id="rowCw" hidden>
            <label>Tono CW</label><button id="pm10">−10</button><input type="number" id="pitch" min="300" max="1500" step="10" style="width:90px"><button id="pp10">+10</button><button id="pSet">Aplicar</button>
          </div>
          <div class="row" id="rowRtty" hidden>
            <label>Tono bajo</label><button id="lm10">−10</button><input type="number" id="low" min="330" max="2900" step="10" style="width:90px"><button id="lp10">+10</button><button id="lSet">Aplicar</button>
          </div>
          <div id="termSection">
            <div id="term" aria-live="polite"></div>
            <div class="row"><button id="termClear">Borrar</button><button id="termSave">Guardar .txt</button></div>
          </div>
        </details>
        <details id="sstvPanel">
          <summary>DECODIFICADOR SSTV · IMAGEN</summary>
          <div class="row" style="margin-top:8px">
            <button id="decSstv">Iniciar SSTV</button><button id="sstvStop" class="stop">Parar</button><span id="sstvInfo" class="sstv-info"></span>
          </div>
          <div id="rowSstv" hidden>
            <canvas id="sstvCanvas" class="sstv-canvas" width="320" height="240"></canvas>
            <div class="row" style="margin-top:6px"><button id="sstvMode">AUTO</button><button id="sstvReset">RESET</button></div>
          </div>
        </details>
        <details id="wefaxPanel">
          <summary>DECODIFICADOR WEFAX · IMAGEN</summary>
          <div class="row" style="margin-top:8px">
            <button id="decWefax">Iniciar WeFax</button><button id="wefaxStop" class="stop">Parar</button><span id="wefaxInfo" class="sstv-info">WeFax · esperando imagen</span>
          </div>
          <div id="rowWefax" hidden>
            <canvas id="wefaxCanvas" class="wefax-canvas" width="320" height="196"></canvas>
            <div class="row" style="margin-top:6px">
              <button id="wfxAuto">AUTO</button><button id="wfxLpm">120 LPM</button><button id="wfxIoc">IOC 576</button><button id="wfxStart">START</button><button id="wfxClear">CLR</button>
            </div>
            <div class="hint">Durante la recepción, toca o arrastra sobre la imagen para ajustar la fase. Con la recepción parada, arrastra para desplazar horizontalmente la imagen (WRAP). El ajuste SL sigue realizándose con el rotary de la radio.</div>
          </div>
        </details>
      </section>
    </aside>
  </div>
</div>
<div class="toast" id="toast" role="alert"></div>

<script>
"use strict";

// ---------------------------------------------------------------- constants
const BANDS_BC  = ["FM","LW","MW","120M","90M","75M","49M","41M","31M","25M","22M","19M","17M","15M","13M","11M","CB","SW"];
const BANDS_HAM = ["800M","630M","160M","80M","60M","40M","30M","20M","16M","14M","12M","10M"];
const BW = {
  AM:  [[0,"6.0 kHz"],[1,"4.0 kHz"],[2,"3.0 kHz"],[3,"2.0 kHz"],[4,"1.0 kHz"],[5,"1.8 kHz"],[6,"2.5 kHz"]],
  FM:  [[0,"Auto"],[1,"110 kHz"],[2,"84 kHz"],[3,"60 kHz"],[4,"40 kHz"]],
  SSB: [[4,"0.5 kHz"],[5,"1.0 kHz"],[0,"1.2 kHz"],[1,"2.2 kHz"],[2,"3.0 kHz"],[3,"4.0 kHz"]]
};
const STEPS = {
  AM:  [[1,"1 kHz"],[5,"5 kHz"],[9,"9 kHz"],[10,"10 kHz"]],
  FM:  [[1,"10 kHz"],[10,"100 kHz"]],
  SSB: [[1000,"1 kHz"],[100,"100 Hz"],[10,"10 Hz"]]
};
const MODES = ["AM","LSB","USB","CW"];
const WS_PORT = 81;

// ---------------------------------------------------------------- state
let st = {};
let ws = null, connected = false, helloOk = false, rxBuf = "", lastRx = 0, silent = false;
const $ = id => document.getElementById(id);

// ---------------------------------------------------------------- SSTV: canvas 320x240
const sstvCanvas = $("sstvCanvas");
const sstvCtx = sstvCanvas.getContext("2d");
const sstvImgData = sstvCtx.createImageData(320, 240);
for (let i = 3; i < sstvImgData.data.length; i += 4) sstvImgData.data[i] = 255;
sstvCtx.putImageData(sstvImgData, 0, 0);

function sstvRenderLine(y, hex) {
  if (y < 0 || y >= 240 || hex.length < 1280) return;
  for (let i = 0; i < 320; i++) {
    const v  = parseInt(hex.substr(i * 4, 4), 16);
    const r5 = (v >> 11) & 0x1F;
    const g6 = (v >>  5) & 0x3F;
    const b5 =  v        & 0x1F;
    const idx = (y * 320 + i) * 4;
    sstvImgData.data[idx + 0] = (r5 << 3) | (r5 >> 2);
    sstvImgData.data[idx + 1] = (g6 << 2) | (g6 >> 4);
    sstvImgData.data[idx + 2] = (b5 << 3) | (b5 >> 2);
    sstvImgData.data[idx + 3] = 255;
  }
  // dirtyX/dirtyY son coordenadas DENTRO de sstvImgData, no del canvas.
  // dx/dy deben ser (0,0) para que la fila y se pegue en y (no en 2*y).
  sstvCtx.putImageData(sstvImgData, 0, 0, 0, y, 320, 1);
}

function sstvClear() {
  sstvImgData.data.fill(0);
  for (let i = 3; i < sstvImgData.data.length; i += 4) sstvImgData.data[i] = 255;
  sstvCtx.putImageData(sstvImgData, 0, 0);
}

// ---------------------------------------------------------------- WeFax: 8-bit grayscale canvas
const wefaxCanvas = $("wefaxCanvas");
const wefaxCtx = wefaxCanvas.getContext("2d");
let wefaxW = 320, wefaxH = 196;
let wefaxImgData = wefaxCtx.createImageData(wefaxW, wefaxH);
let wefaxTopRow = 0, wefaxMaxRow = -1, wefaxTargetTrim = 0;
let wefaxRowTrim = new Float32Array(wefaxH);
let wefaxRowRem = new Float32Array(wefaxH);
let wefaxRowHas = new Uint8Array(wefaxH);

function wefaxClear() {
  wefaxImgData.data.fill(0);
  for (let i = 3; i < wefaxImgData.data.length; i += 4) wefaxImgData.data[i] = 255;
  wefaxCtx.putImageData(wefaxImgData, 0, 0);
  wefaxTopRow = 0;
  wefaxMaxRow = -1;
  wefaxTargetTrim = 0;
  wefaxRowTrim.fill(0);
  wefaxRowRem.fill(0);
  wefaxRowHas.fill(0);
}
function wefaxEnsureCanvas(w, h) {
  if (w <= 0 || h <= 0 || w > 640 || h > 512) return;
  if (w === wefaxW && h === wefaxH) { wefaxClear(); return; }
  wefaxW = w; wefaxH = h;
  wefaxCanvas.width = w;
  wefaxCanvas.height = h;
  wefaxCanvas.style.aspectRatio = w + " / " + h;
  wefaxImgData = wefaxCtx.createImageData(w, h);
  wefaxRowTrim = new Float32Array(h);
  wefaxRowRem = new Float32Array(h);
  wefaxRowHas = new Uint8Array(h);
  wefaxClear();
}
function wefaxShiftRowBuf(y, dx) {
  if (dx === 0 || y < 0 || y >= wefaxH) return;
  const data = wefaxImgData.data;
  const base = y * wefaxW * 4;
  let sum = 0;
  for (let x = 0; x < wefaxW; x++) sum += data[base + x * 4];
  const fill = (sum / wefaxW) | 0;
  if (dx >= wefaxW || dx <= -wefaxW) {
    for (let x = 0; x < wefaxW; x++) {
      const i = base + x * 4;
      data[i] = data[i + 1] = data[i + 2] = fill;
      data[i + 3] = 255;
    }
    return;
  }
  const rowBytes = wefaxW * 4;
  if (dx > 0) {
    const off = dx * 4;
    data.copyWithin(base + off, base, base + rowBytes - off);
    for (let x = 0; x < dx; x++) {
      const i = base + x * 4;
      data[i] = data[i + 1] = data[i + 2] = fill;
      data[i + 3] = 255;
    }
  } else {
    const left = -dx;
    const off = left * 4;
    data.copyWithin(base, base + off, base + rowBytes);
    for (let x = wefaxW - left; x < wefaxW; x++) {
      const i = base + x * 4;
      data[i] = data[i + 1] = data[i + 2] = fill;
      data[i + 3] = 255;
    }
  }
}
function wefaxApplySlantToRow(y, targetTrim) {
  const ageRows = wefaxMaxRow - (wefaxTopRow + y);
  if (ageRows <= 0) {
    wefaxRowTrim[y] = targetTrim;
    return false;
  }
  const dPpm = targetTrim - wefaxRowTrim[y];
  wefaxRowTrim[y] = targetTrim;
  if (dPpm === 0) return false;
  wefaxRowRem[y] += 2.3 * dPpm * 1e-6 * ageRows * wefaxW / 0.4;
  const r = wefaxRowRem[y];
  const dx = r >= 0 ? Math.floor(r + 0.5) : Math.ceil(r - 0.5);
  if (dx !== 0) {
    wefaxShiftRowBuf(y, dx);
    wefaxRowRem[y] -= dx;
    return true;
  }
  return false;
}
function wefaxApplySlant(targetTrim, maxRow, topRow) {
  if (!Number.isFinite(targetTrim) || isNaN(maxRow) || isNaN(topRow)) return;
  wefaxTargetTrim = targetTrim;
  wefaxMaxRow = maxRow;
  wefaxTopRow = topRow;
  let minY = wefaxH, maxY = -1;
  for (let y = 0; y < wefaxH; y++) {
    if (!wefaxRowHas[y]) continue;
    if (wefaxApplySlantToRow(y, targetTrim)) {
      if (y < minY) minY = y;
      if (y > maxY) maxY = y;
    }
  }
  if (maxY >= minY) {
    wefaxCtx.putImageData(wefaxImgData, 0, 0, 0, minY, wefaxW, maxY - minY + 1);
  }
}
function wefaxWrapColumns(dx) {
  const shift = ((dx % wefaxW) + wefaxW) % wefaxW;
  if (shift === 0) return;
  const data = wefaxImgData.data;
  const tmp = new Uint8Array(wefaxW);
  for (let y = 0; y < wefaxH; y++) {
    const base = y * wefaxW * 4;
    for (let x = 0; x < wefaxW; x++) tmp[x] = data[base + x * 4];
    for (let x = 0; x < wefaxW; x++) {
      const i = base + ((x + shift) % wefaxW) * 4;
      data[i] = data[i + 1] = data[i + 2] = tmp[x];
      data[i + 3] = 255;
    }
    wefaxRowRem[y] = 0;
  }
  wefaxCtx.putImageData(wefaxImgData, 0, 0);
}
function wefaxRenderRow(y, hex, rowTrim) {
  if (!wefaxImgData || y < 0 || y >= wefaxH || hex.length < wefaxW * 2) return;
  const data = wefaxImgData.data;
  const base = y * wefaxW * 4;
  for (let x = 0; x < wefaxW; x++) {
    const v = parseInt(hex.substr(x * 2, 2), 16);
    const q = Number.isFinite(v) ? v : 0;
    const i = base + x * 4;
    data[i] = data[i + 1] = data[i + 2] = q;
    data[i + 3] = 255;
  }
  const tr = Number.isFinite(rowTrim) ? rowTrim : wefaxTargetTrim;
  wefaxRowHas[y] = 1;
  wefaxRowTrim[y] = tr;
  wefaxRowRem[y] = 0;
  if (wefaxTopRow + y > wefaxMaxRow) wefaxMaxRow = wefaxTopRow + y;
  if (tr !== wefaxTargetTrim) wefaxApplySlantToRow(y, wefaxTargetTrim);
  // Repaint only the affected row.
  wefaxCtx.putImageData(wefaxImgData, 0, 0, 0, y, wefaxW, 1);
}

// ---------------------------------------------------------------- seven-segment display
const SEG = {
  "0":"abcdef","1":"bc","2":"abdeg","3":"abcdg","4":"bcfg","5":"acdfg","6":"acdefg","7":"abc","8":"abcdefg","9":"abcdfg","-":"g"," ":""  
};
const SEG_POLY = {
  a:"7,3 33,3 29,8 11,8", b:"35,5 35,31 30,27 30,10", c:"35,37 35,63 30,58 30,41", d:"7,65 33,65 29,60 11,60",
  e:"5,37 5,63 10,58 10,41", f:"5,5 5,31 10,27 10,10", g:"8,34 32,34 28,30 12,30 28,38 12,38"
};
function digitSvg(ch, lit) {
  const on = SEG[ch] || "";
  let p = "";
  for (const k of "abcdefg") {
    const fill = lit ? (on.includes(k) ? "var(--amber)" : "var(--seg-off)") : "var(--seg-off)";
    p += `<polygon points="${SEG_POLY[k]}" fill="${fill}"/>`;
  }
  return `<svg viewBox="0 0 40 68" aria-hidden="true">${p}</svg>`;
}
function dotSvg(lit) {
  return `<svg viewBox="0 0 12 68" style="width:auto" aria-hidden="true"><circle cx="6" cy="62" r="4" fill="${lit ? "var(--amber)" : "var(--seg-off)"}"/></svg>`;
}
function renderFreq(text) {
  const chars = text.split("");
  while (chars.filter(c => c !== ".").length < 5) chars.unshift(" ");
  let html = "";
  for (const c of chars) html += c === "." ? dotSvg(true) : digitSvg(c, true);
  $("segs").innerHTML = html;
  $("segs").setAttribute("aria-label", "Frecuencia " + text);
}
function isSsb(m) { return m === "LSB" || m === "USB" || m === "CW"; }
function curHz(s) {
  const hz = Number(s.hz);
  return Number.isFinite(hz) && s.hz !== undefined ? hz : Number(s.f) * 1000;
}
function formatFreq(s) {
  const hz = curHz(s);
  if (s.m === "FM") return { text: (hz / 1e6).toFixed(2), unit: "MHz" };
  if (isSsb(s.m)) return { text: (hz / 1000).toFixed(2), unit: "kHz" };
  return { text: String(Math.round(hz / 1000)), unit: "kHz" };
}

// ---------------------------------------------------------------- protocol
function parseStatus(line) {
  const o = {};
  for (const tok of line.slice(3).trim().split(/\s+/)) {
    const i = tok.indexOf("=");
    if (i > 0) o[tok.slice(0, i)] = tok.slice(i + 1);
  }
  return o;
}
function unescapeText(t) {
  return t.replace(/\\(n|\\)/g, (m, c) => c === "n" ? "\n" : "\\");
}
function logLine(prefix, text) { /* no console in WiFi page */ }
function toast(msg) {
  const t = $("toast");
  t.textContent = msg;
  t.classList.add("show");
  clearTimeout(toast.t);
  toast.t = setTimeout(() => t.classList.remove("show"), 3200);
}

// ---------------------------------------------------------------- RDS
function rdsUpdate(kind, text) {
  if (kind === "N") { $("rdsPs").textContent = text || "--------"; }
  else if (kind === "T") { $("rdsTime").textContent = text; }
  else if (kind === "X") {
    $("rdsPs").textContent = "--------"; $("rdsTime").textContent = "";
    $("rdsMsg").textContent = "Sin mensaje"; $("rdsMsg").classList.add("empty");
  } else if (kind === "M") {
    $("rdsMsg").textContent = text || "Sin mensaje"; $("rdsMsg").classList.toggle("empty", !text);
  }
}
function handleLine(raw) {
  let line = raw.replace(/\r$/, "");
  const k = line.search(/@(SSTV |WEFAX |S |TXT |RDS |CLR|HELLO|OK|ERR|DEC|WIFI)/);
  if (k < 0) { if (line.trim()) logLine("· ", line.slice(0, 200)); return; }
  line = line.slice(k);
  lastRx = Date.now();
  if (!line.startsWith("@S ") && !line.startsWith("@SSTV") && !line.startsWith("@WEFAX") && !line.startsWith("@TXT") && !line.startsWith("@RDS")) logLine("< ", line);
  if (line.startsWith("@S ")) {
    st = parseStatus(line);
    if (connected && !helloOk) { helloOk = true; setConn("ok", "Conectado"); send("STREAM 1"); }
    render();
  } else if (line.startsWith("@SSTV ST ")) {
    const p = line.slice(9).split(" ");
    const stage = +p[0] || 0, mode = +p[1] || 0;
    const sLine = +p[2] || 0, sLines = +p[3] || 0;
    const freq  = +p[4] || 0, peak   = +p[5] || 0;
    const fin   = +p[6] || 0;
    const modeNames  = ["AUTO", "Martin M1", "Martin M2", "Scottie S1", "Scottie S2", "Robot 36"];
    const stageNames = ["Parado", "Buscando", "Cabecera", "Imagen"];
    let info = `Modo ${modeNames[mode] || "?"} · ${stageNames[stage] || "?"}`;
    if (stage === 3) info += ` · ${sLine}/${sLines}`;
    info += ` · ${freq} Hz · Nivel ${peak}`;
    if (fin) info += " · COMPLETA";
    $("sstvInfo").textContent = info;
    const preferNames = ["AUTO", "M1", "M2", "S1", "S2", "R36"];
    $("sstvMode").textContent = preferNames[+p[7] || 0] || "AUTO";
  } else if (line.startsWith("@SSTV LN ")) {
    const rest = line.slice(9);
    const sp = rest.indexOf(" ");
    if (sp > 0) {
      const y = parseInt(rest.slice(0, sp), 10);
      if (!isNaN(y)) sstvRenderLine(y, rest.slice(sp + 1));
    }
  } else if (line.startsWith("@SSTV CLR")) {
    sstvClear();
  } else if (line.startsWith("@WEFAX ST ")) {
    const p = line.slice(10).trim().split(/\s+/);
    const w = parseInt(p[0], 10) || 0;
    const h = parseInt(p[1], 10) || 0;
    if (w > 0 && h > 0) {
      wefaxEnsureCanvas(w, h);
      if (p.length >= 3) {
        const tr = parseFloat(p[2]);
        if (Number.isFinite(tr)) wefaxTargetTrim = tr;
      }
      if (p.length >= 4) {
        const top = parseInt(p[3], 10);
        if (!isNaN(top)) wefaxTopRow = top;
      }
      if (p.length >= 5) {
        const mx = parseInt(p[4], 10);
        if (!isNaN(mx)) wefaxMaxRow = mx;
      }
      $("wefaxInfo").textContent = `WeFax · ${w}×${h}`;
    }
  } else if (line.startsWith("@WEFAX CTL ")) {
    const p = line.slice(11).trim().split(/\s+/);
    const auto = p[0] === "1", lpm = Number(p[1]) || 120, ioc = Number(p[2]) || 576;
    const receiving = p[3] === "1", stopped = p[4] === "1", phasing = p[5] === "1";
    $("wfxAuto").textContent = auto ? "AUTO" : "MAN";
    $("wfxAuto").classList.toggle("on", auto);
    $("wfxLpm").textContent = lpm + " LPM";
    $("wfxIoc").textContent = "IOC " + ioc;
    $("wfxStart").textContent = receiving ? "STOP" : "START";
    $("wfxStart").classList.toggle("on", receiving);
    wefaxCanvas.dataset.stopped = stopped ? "1" : "0";
    wefaxCanvas.dataset.phase = phasing ? "1" : "0";
    $("wefaxInfo").textContent = `WeFax · ${auto ? "AUTO" : "MAN"} · ${lpm} LPM · IOC ${ioc}`;
  } else if (line.startsWith("@WEFAX SL ")) {
    const p = line.slice(10).trim().split(/\s+/);
    if (p.length >= 3) {
      wefaxApplySlant(parseFloat(p[0]), parseInt(p[1], 10), parseInt(p[2], 10));
    }
  } else if (line.startsWith("@WEFAX WR ")) {
    const dx = parseInt(line.slice(10).trim(), 10);
    if (!isNaN(dx) && dx !== 0) wefaxWrapColumns(dx);
  } else if (line.startsWith("@WEFAX LN ")) {
    const p = line.slice(10).trim().split(/\s+/);
    if (p.length >= 2) {
      const y = parseInt(p[0], 10);
      if (!isNaN(y)) {
        if (p.length >= 3) {
          wefaxRenderRow(y, p[2], parseFloat(p[1]));
        } else {
          wefaxRenderRow(y, p[1], wefaxTargetTrim);
        }
      }
    }
  } else if (line.startsWith("@WEFAX UP")) {
    // The receiver has scrolled its image by one line; keep the browser canvas aligned.
    const rowBytes = wefaxW * 4;
    wefaxImgData.data.copyWithin(0, rowBytes, rowBytes * wefaxH);
    wefaxImgData.data.fill(0, rowBytes * (wefaxH - 1));
    for (let i = rowBytes * (wefaxH - 1) + 3; i < wefaxImgData.data.length; i += 4)
      wefaxImgData.data[i] = 255;
    wefaxRowTrim.copyWithin(0, 1);
    wefaxRowRem.copyWithin(0, 1);
    wefaxRowHas.copyWithin(0, 1);
    wefaxRowTrim[wefaxH - 1] = wefaxTargetTrim;
    wefaxRowRem[wefaxH - 1] = 0;
    wefaxRowHas[wefaxH - 1] = 0;
    wefaxTopRow++;
    wefaxCtx.putImageData(wefaxImgData, 0, 0);
  } else if (line.startsWith("@WEFAX CLR")) {
    wefaxClear();
    $("wefaxInfo").textContent = "WeFax · imagen borrada";
  } else if (line.startsWith("@TXT ")) {
    // Protocol: @TXT <kind> <escaped text>; discard the RTTY/CW kind tag.
    const kind = line.charAt(5);
    if ((kind === "R" || kind === "C") && line.charAt(6) === " ")
      termAppend(unescapeText(line.slice(7)));
  } else if (line.startsWith("@RDS ")) {
    rdsUpdate(line[5], unescapeText(line.slice(7)));
  } else if (line.startsWith("@CLR")) {
    $("term").textContent = "";
  } else if (line.startsWith("@HELLO")) {
    helloOk = true;
    setConn("ok", "Conectado");
    send("STREAM 1");
    send("GET");
  } else if (line.startsWith("@ERR")) {
    const why = { busy: "La radio tiene un menú abierto.", range: "Valor fuera de rango.", "step n/a in SSB": "En SSB no hay paso de sintonía.",
      "FM band": "En FM no se puede cambiar de modo.", "decoder open": "Hay un decodificador abierto.",
      "SSTV closed": "El decodificador SSTV no está abierto.", "WeFax closed": "El decodificador WeFax no está abierto." };
    const r = line.slice(5).trim();
    toast(why[r] || ("La radio responde: " + r));
  }
}

// ---------------------------------------------------------------- WebSocket transport
function send(cmd) {
  if (ws && ws.readyState === WebSocket.OPEN) ws.send(cmd + "\n");
}
function setConn(kind, text) {
  $("dot").className = "dot" + (kind === "ok" ? " ok" : kind === "wait" ? " wait" : "");
  $("connState").textContent = text;
}
function wsConnect() {
  const url = `ws://${location.hostname || location.host.split(":")[0]}:${WS_PORT}/`;
  setConn("wait", "Conectando…");
  ws = new WebSocket(url);
  ws.onopen = () => {
    connected = true;
    setConn("wait", "Esperando a la radio…");
    send("HELLO");
    send("STREAM 1");
    send("GET");
  };
  ws.onmessage = (ev) => {
    rxBuf += ev.data;
    let i;
    while ((i = rxBuf.indexOf("\n")) >= 0) {
      handleLine(rxBuf.slice(0, i));
      rxBuf = rxBuf.slice(i + 1);
    }
    if (rxBuf.length > 4000) rxBuf = rxBuf.slice(-4000);
  };
  ws.onclose = () => {
    connected = false; helloOk = false; silent = false;
    setConn("off", "Desconectado. Reintentando…");
    setTimeout(wsConnect, 2500);
  };
  ws.onerror = () => { toast("Error WebSocket"); };
}

// ---------------------------------------------------------------- UI
function stepHz() {
  const sp = Number(st.sp);
  if (st.m === "FM") return sp === 10 ? 100000 : 10000;
  if (isSsb(st.m)) return sp || 100;
  return (sp || 5) * 1000;
}
function fmtStep(hz) { return hz >= 1000 ? (hz / 1000) + " kHz" : hz + " Hz"; }
function freqArg(khz) {
  return isSsb(st.m) ? khz.toFixed(2) : String(Math.round(khz));
}
function tune(steps) {
  if (st.f === undefined) return;
  const khz = (curHz(st) + steps * stepHz()) / 1000;
  send("FREQ " + freqArg(khz));
}
function goFreq() {
  let v = $("freqIn").value.trim().toLowerCase().replace(",", ".");
  if (!v) return;
  let unit = null;
  if (/(mhz|m)$/.test(v)) { unit = "M"; v = v.replace(/(mhz|m)$/, "").trim(); }
  else if (/(khz|k)$/.test(v)) { unit = "k"; v = v.replace(/(khz|k)$/, "").trim(); }
  const n = parseFloat(v);
  if (isNaN(n)) { toast("Frecuencia no válida"); return; }
  let khz;
  if (unit === "M") khz = n * 1000;
  else if (unit === "k") khz = n;
  else if (st.m === "FM" && n >= 64 && n <= 108) khz = n * 1000;
  else if (n < 100) khz = n * 1000;
  else khz = n;
  send("FREQ " + (Number.isInteger(khz) ? String(khz) : khz.toFixed(2)));
  $("freqIn").value = "";
}
function fillSelect(sel, list, current) {
  const key = list.map(x => x.join(":")).join("|");
  if (sel.dataset.key !== key) {
    sel.innerHTML = list.map(([v, t]) => `<option value="${v}">${t}</option>`).join("");
    sel.dataset.key = key;
  }
  if (document.activeElement !== sel) sel.value = String(current);
}
function render() {
  const has = st.f !== undefined;
  const busy = st.busy === "1";
  const inDec = Number(st.dec || 0) > 0;
  const lock = !has || busy || inDec;
  const fm = st.m === "FM";
  const ssb = st.m === "LSB" || st.m === "USB" || st.m === "CW";
  if (has) {
    const ff = formatFreq(st);
    renderFreq(ff.text);
    $("unit").textContent = ff.unit;
    $("bMode").textContent = st.m;
    $("bBand").textContent = "Banda " + st.b;
    $("bStereo").hidden = st.st !== "1";
    const rssi = Number(st.r), snr = Number(st.s);
    $("rssiBar").style.width = Math.max(0, Math.min(100, rssi / 60 * 100)) + "%";
    $("rssiTxt").textContent = `RSSI ${rssi} dBµV · SNR ${snr} dB`;
    $("stepTxt").textContent = "Paso: " + fmtStep(stepHz());
    if (document.activeElement !== $("vol")) { $("vol").value = st.v; }
    $("volOut").textContent = st.v;
    $("btnMute").classList.toggle("on", st.mu === "1");
    $("btnMute").textContent = st.mu === "1" ? "Silenciado" : "Silencio";
    $("btnAgc").classList.toggle("on", st.agc === "1");
    $("btnAgc").textContent = st.agc === "1" ? "AGC activo" : (st.agc === "2" ? "Atenuador manual" : "AGC apagado");
    const bwList = fm ? BW.FM : (st.m === "AM" ? BW.AM : BW.SSB);
    fillSelect($("bw"), bwList, st.bw);
    const stList = fm ? STEPS.FM : (ssb ? STEPS.SSB : STEPS.AM);
    fillSelect($("step"), stList, st.sp);
  } else {
    $("segs").innerHTML = ""; renderFreq("   -");
    $("bMode").textContent = "--"; $("bBand").textContent = "--"; $("rssiBar").style.width = "0";
    $("rssiTxt").textContent = "RSSI -- dBµV · SNR -- dB"; $("bStereo").hidden = true; $("stepTxt").textContent = "";
  }
  for (const id of ["tm10","tm1","tp1","tp10","btnGo","freqIn","bw","btnSearchDown","btnSearchUp"]) $(id).disabled = lock;
  $("step").disabled = lock;
  $("btnAgc").disabled = lock;
  $("btnRds").disabled = !has;
  $("btnRds").classList.toggle("on", has && st.rds === "1");
  $("btnRds").textContent = has && st.rds === "1" ? "RDS activo" : "RDS apagado";
  $("rdsHint").textContent = !has ? "" : (!fm ? "Solo funciona en FM"
    : (st.rds === "1" && st.rdsr !== "1" ? "Activado, pero la radio solo lo decodifica con «RDS always» (SETUP) o en el modo de memorias FM" : ""));
  $("btnMute").disabled = !has;
  $("vol").disabled = !has;
  document.querySelectorAll("#bandsBC button, #bandsHAM button").forEach(b => {
    b.disabled = lock; b.classList.toggle("on", has && b.textContent === st.b);
  });
  document.querySelectorAll("#modes button").forEach(b => {
    b.disabled = lock || fm; b.classList.toggle("on", has && b.textContent === st.m);
  });
  $("busyNote").classList.toggle("show", has && busy && !inDec);
  const d = Number(st.dec || 0);
  if (d === 1 || d === 2) $("textDecoderPanel").open = true;
  if (d === 3) $("sstvPanel").open = true;
  if (d === 4) $("wefaxPanel").open = true;
  $("decRtty").disabled = d > 0 && d !== 1;
  $("decCw").disabled = d > 0 && d !== 2;
  $("decSstv").disabled = d > 0 && d !== 3;
  $("decWefax").disabled = d > 0 && d !== 4;
  $("decRtty").classList.toggle("on", d === 1);
  $("decCw").classList.toggle("on", d === 2);
  $("decSstv").classList.toggle("on", d === 3);
  $("decWefax").classList.toggle("on", d === 4);
  $("textStop").disabled = !(d === 1 || d === 2);
  $("sstvStop").disabled = d !== 3;
  $("wefaxStop").disabled = d !== 4;
  $("rowCw").hidden = d !== 2;
  $("rowRtty").hidden = d !== 1;
  $("rowSstv").hidden = d !== 3;
  $("rowWefax").hidden = d !== 4;
  $("termSection").style.display = (d === 1 || d === 2) ? "" : "none";
  $("textDecInfo").textContent = d === 1 ? "RTTY" : d === 2 ? (st.wpm ? st.wpm + " WPM" : "CW") : "Cerrado";
  if (d === 2 && document.activeElement !== $("pitch")) $("pitch").value = st.pitch || "";
  if (d === 1 && document.activeElement !== $("low")) $("low").value = st.low || "";
}
function termAppend(t) {
  const el = $("term");
  const stick = el.scrollTop + el.clientHeight >= el.scrollHeight - 8;
  el.textContent += t;
  if (el.textContent.length > 30000) el.textContent = el.textContent.slice(-20000);
  if (stick) el.scrollTop = el.scrollHeight;
}
function build() {
  for (const [id, list] of [["bandsBC", BANDS_BC], ["bandsHAM", BANDS_HAM]]) {
    for (const b of list) {
      const el = document.createElement("button");
      el.textContent = b; el.onclick = () => send("BAND " + b);
      $(id).appendChild(el);
    }
  }
  for (const m of MODES) {
    const el = document.createElement("button");
    el.textContent = m; el.onclick = () => send("MODE " + m);
    $("modes").appendChild(el);
  }
  $("tm10").onclick = () => tune(-10); $("tm1").onclick = () => tune(-1);
  $("tp1").onclick = () => tune(1);    $("tp10").onclick = () => tune(10);
  $("btnGo").onclick = goFreq;
  $("btnSearchDown").onclick = () => send("SEARCH DOWN");
  $("btnSearchUp").onclick = () => send("SEARCH UP");
  $("freqIn").onkeydown = e => { if (e.key === "Enter") goFreq(); };
  $("btnMute").onclick = () => send("MUTE " + (st.mu === "1" ? 0 : 1));
  $("btnAgc").onclick = () => send("AGC " + (st.agc === "1" ? 0 : 1));
  $("btnRds").onclick = () => send("RDS " + (st.rds === "1" ? 0 : 1));
  let volTimer = null;
  $("vol").oninput = () => { $("volOut").textContent = $("vol").value; clearTimeout(volTimer); volTimer = setTimeout(() => send("VOL " + $("vol").value), 80); };
  $("bw").onchange = () => send("BW " + $("bw").value);
  $("step").onchange = () => send("STEP " + $("step").value);
  $("decRtty").onclick = () => send("DEC RTTY");
  $("decCw").onclick = () => send("DEC CW");
  $("decSstv").onclick = () => { sstvClear(); send("DEC SSTV"); };
  $("sstvStop").onclick = () => send("DEC OFF");
  $("decWefax").onclick = () => { wefaxClear(); $("wefaxInfo").textContent = "WeFax · esperando imagen"; send("DEC WEFAX"); };
  $("wefaxStop").onclick = () => send("DEC OFF");
  $("textStop").onclick = () => send("DEC OFF");
  $("sstvMode").onclick = () => send("SSTVMODE");
  $("sstvReset").onclick = () => { sstvClear(); send("SSTVRESET"); };
  $("wfxAuto").onclick = () => send("WFX AUTO");
  $("wfxLpm").onclick = () => send("WFX LPM");
  $("wfxIoc").onclick = () => send("WFX IOC");
  $("wfxStart").onclick = () => send("WFX START");
  $("wfxClear").onclick = () => { wefaxClear(); send("WFX CLR"); };
  $("pm10").onclick = () => { $("pitch").value = Math.max(300, Number($("pitch").value || 700) - 10); send("PITCH " + $("pitch").value); };
  $("pp10").onclick = () => { $("pitch").value = Math.min(1500, Number($("pitch").value || 700) + 10); send("PITCH " + $("pitch").value); };
  $("pSet").onclick = () => send("PITCH " + $("pitch").value);
  $("lm10").onclick = () => { $("low").value = Number($("low").value || 1275) - 10; send("RTTYLOW " + $("low").value); };
  $("lp10").onclick = () => { $("low").value = Number($("low").value || 1275) + 10; send("RTTYLOW " + $("low").value); };
  $("lSet").onclick = () => send("RTTYLOW " + $("low").value);
  $("termClear").onclick = () => { $("term").textContent = ""; };
  $("termSave").onclick = () => {
    const a = document.createElement("a");
    a.href = URL.createObjectURL(new Blob([$("term").textContent], { type: "text/plain" }));
    a.download = "decodificado-" + new Date().toISOString().replace(/[:.]/g, "-") + ".txt";
    a.click(); URL.revokeObjectURL(a.href);
  };

  // Mirror the TFT touch gestures on the WeFax canvas; SL remains on the physical rotary.
  let wfxPointerDown = false, wfxLastX = 0, wfxDragAccum = 0, wfxLastSend = 0;
  function wfxCanvasX(ev) {
    const r = wefaxCanvas.getBoundingClientRect();
    return Math.max(0, Math.min(319, Math.round((ev.clientX - r.left) * 320 / r.width)));
  }
  wefaxCanvas.addEventListener("pointerdown", ev => {
    if (Number(st.dec || 0) !== 4) return;
    wfxPointerDown = true; wfxLastX = wfxCanvasX(ev); wfxDragAccum = 0;
    wefaxCanvas.setPointerCapture(ev.pointerId);
    if (wefaxCanvas.dataset.stopped !== "1" &&
        (wefaxCanvas.dataset.phase === "1" || $("wfxStart").textContent === "STOP"))
      send("WFX PHASE " + wfxLastX);
  });
  wefaxCanvas.addEventListener("pointermove", ev => {
    if (!wfxPointerDown || Number(st.dec || 0) !== 4) return;
    const x = wfxCanvasX(ev), dx = x - wfxLastX; wfxLastX = x;
    if (wefaxCanvas.dataset.stopped === "1") {
      wfxDragAccum += dx;
      const now = Date.now();
      if (Math.abs(wfxDragAccum) >= 2 && now - wfxLastSend >= 80) {
        send("WFX WRAP " + wfxDragAccum); wfxDragAccum = 0; wfxLastSend = now;
      }
    } else if ((wefaxCanvas.dataset.phase === "1" || $("wfxStart").textContent === "STOP") && Math.abs(dx) >= 2) {
      send("WFX PHASE " + x);
    }
  });
  const wfxPointerEnd = () => {
    if (wfxPointerDown && wfxDragAccum && wefaxCanvas.dataset.stopped === "1") send("WFX WRAP " + wfxDragAccum);
    wfxPointerDown = false; wfxDragAccum = 0;
  };
  wefaxCanvas.addEventListener("pointerup", wfxPointerEnd);
  wefaxCanvas.addEventListener("pointercancel", wfxPointerEnd);
  render();
}

// Detector de "radio en silencio" (por ejemplo, decodificador abierto o menú interno).
setInterval(() => {
  if (!connected || !helloOk) { silent = false; return; }
  const quiet = Date.now() - lastRx > 3500;
  if (quiet && !silent) { silent = true; setConn("wait", "Sin datos de la radio"); }
  if (!quiet && silent) { silent = false; setConn("ok", "Conectado"); }
}, 1000);

build();
window.addEventListener("DOMContentLoaded", wsConnect);
</script>
</body>
</html>
)ATS25PAGE";
