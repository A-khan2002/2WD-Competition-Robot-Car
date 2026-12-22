#ifndef WEB_UI_H
#define WEB_UI_H

#include <Arduino.h>

const char WEB_UI_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no">
<title>2WD Competition Robot</title>
<style>
  :root{--bg:#111827;--card:#1f2937;--accent:#f59e0b;--ok:#22c55e;--danger:#ef4444;--txt:#f9fafb;--muted:#9ca3af}
  *{box-sizing:border-box;user-select:none}
  body{margin:0;padding:12px;background:var(--bg);color:var(--txt);font-family:system-ui,-apple-system,Segoe UI,sans-serif;display:flex;justify-content:center}
  .app{width:100%;max-width:500px;display:flex;flex-direction:column;gap:10px}
  .card{background:var(--card);border-radius:14px;padding:12px}
  .hdr{display:flex;justify-content:space-between;align-items:center}
  h1{font-size:17px;margin:0}
  .badge{font-size:11px;font-weight:700;padding:4px 10px;border-radius:999px;background:#374151}
  .ok{color:var(--ok)}.err{color:var(--danger)}.warn{color:var(--accent)}
  .stats{display:grid;grid-template-columns:repeat(4,1fr);gap:6px;margin-top:8px;text-align:center}
  .stat{background:#111827;border-radius:8px;padding:6px}
  .stat small{display:block;color:var(--muted);font-size:10px}
  .stat b{font-size:13px}
  .modes{display:grid;grid-template-columns:repeat(3,1fr);gap:6px}
  button{border:none;border-radius:10px;background:#374151;color:var(--txt);font-weight:700;font-size:12px;padding:11px 6px;cursor:pointer;touch-action:none}
  button.sel{background:var(--accent);color:#111}
  .dpad{display:grid;grid-template-columns:repeat(3,1fr);gap:8px}
  .stop{background:#b91c1c}
  .estop{background:var(--danger);width:100%;padding:13px;font-size:14px;margin-top:8px}
  .logbox{background:#111827;border-radius:8px;padding:8px;font-family:monospace;font-size:11px;color:#cbd5e1;max-height:92px;overflow:auto}
  input[type=range]{width:100%;accent-color:var(--accent)}
  .lbl{display:flex;justify-content:space-between;font-size:12px;color:var(--muted);margin-top:6px}
</style>
</head>
<body>
<div class="app">
  <div class="card">
    <div class="hdr"><h1>2WD Competition Robot</h1><span id="conn" class="badge err">OFFLINE</span></div>
    <div class="stats">
      <div class="stat"><small>MODE</small><b id="modeVal">MANUAL</b></div>
      <div class="stat"><small>TIME</small><b id="secVal">0s</b></div>
      <div class="stat"><small>DIST</small><b id="distVal">--</b></div>
      <div class="stat"><small>VBAT</small><b id="vbatVal">N/A</b></div>
    </div>
    <div class="stats" style="grid-template-columns:repeat(3,1fr)">
      <div class="stat"><small>OBSTACLES</small><b id="obstVal">0</b></div>
      <div class="stat"><small>BALLOON HITS</small><b id="blnVal">0</b></div>
      <div class="stat"><small>E-STOPS</small><b id="esVal">0</b></div>
    </div>
  </div>

  <div class="card">
    <div class="modes">
      <button id="mManual" class="sel">MANUAL</button>
      <button id="mPractice">PRACTICE</button>
      <button id="mComp">COMP TIMED</button>
      <button id="mLine">LINE FOLLOW</button>
      <button id="mObst">OBSTACLE</button>
      <button id="mBalloon">BALLOON</button>
    </div>
  </div>

  <div class="card">
    <div class="dpad">
      <div></div><button id="btnFwd">▲ FWD</button><div></div>
      <button id="btnLeft">◀ LEFT</button><button id="btnStop" class="stop">STOP</button><button id="btnRight">RIGHT ▶</button>
      <div></div><button id="btnRev">▼ REV</button><div></div>
    </div>
    <div class="lbl"><span>Drive Speed</span><b id="spdLbl">65%</b></div>
    <input id="spd" type="range" min="15" max="90" value="65">
    <div class="lbl"><span>Steering Response</span><b id="strLbl">0.75</b></div>
    <input id="str" type="range" min="0.30" max="1.00" step="0.05" value="0.75">
    <button id="btnEstop" class="estop">EMERGENCY STOP</button>
    <button id="btnReset" style="width:100%;margin-top:6px">RESET / CLEAR E-STOP</button>
  </div>

  <div class="card">
    <div class="hdr" style="margin-bottom:6px"><small style="color:var(--muted)">EVENT LOG</small><button id="btnDump" style="padding:4px 8px;font-size:10px">SERIAL DUMP</button></div>
    <div id="logBox" class="logbox">Waiting for telemetry...</div>
  </div>
</div>
<script>
"use strict";
let ws = null, held = "STOP", hb = null;
function send(c) { if (ws && ws.readyState === WebSocket.OPEN) ws.send(c); }
function highlight(m) {
  const map = { MANUAL:"mManual", PRACTICE:"mPractice", COMPETITION:"mComp", LINE_FOLLOW:"mLine", OBSTACLE_COURSE:"mObst", BALLOON_CHALLENGE:"mBalloon" };
  Object.values(map).forEach(function (id) { document.getElementById(id).className = ""; });
  if (map[m]) document.getElementById(map[m]).className = "sel";
}
function connect() {
  const host = window.location.hostname || "192.168.4.1";
  try { ws = new WebSocket("ws://" + host + ":81/"); } catch (e) { setTimeout(connect, 1500); return; }
  ws.onopen = function () {
    const c = document.getElementById("conn"); c.textContent = "ONLINE"; c.className = "badge ok";
    send("SPEED:" + document.getElementById("spd").value);
    send("STEER:" + document.getElementById("str").value);
    if (hb) clearInterval(hb);
    hb = setInterval(function () { send(held !== "STOP" ? held : "PING"); }, 200);
  };
  ws.onclose = function () {
    const c = document.getElementById("conn"); c.textContent = "OFFLINE"; c.className = "badge err";
    held = "STOP"; if (hb) { clearInterval(hb); hb = null; } setTimeout(connect, 1500);
  };
  ws.onmessage = function (ev) {
    try {
      const d = JSON.parse(ev.data);
      document.getElementById("modeVal").textContent = d.mode;
      document.getElementById("secVal").textContent = d.sec + "s";
      document.getElementById("distVal").textContent = d.distCm > 0 ? (d.distCm.toFixed(0) + "cm") : "--";
      const vb = document.getElementById("vbatVal");
      vb.textContent = d.vbatEn ? (d.vbat.toFixed(2) + "V") : "N/A";
      vb.className = d.vbatLow ? "warn" : "";
      document.getElementById("obstVal").textContent = d.obst;
      document.getElementById("blnVal").textContent = d.bln;
      document.getElementById("esVal").textContent = d.estops;
      highlight(d.mode);
      if (Array.isArray(d.logs) && d.logs.length) {
        document.getElementById("logBox").textContent = d.logs.map(function (l) {
          return l.t + "ms [" + l.k + "] " + l.d;
        }).join("\n");
      }
    } catch (e) {}
  };
}
function bindHold(id, cmd) {
  const b = document.getElementById(id);
  b.addEventListener("pointerdown", function (e) { e.preventDefault(); held = cmd; send(cmd); });
  const up = function (e) { e.preventDefault(); if (held === cmd) { held = "STOP"; send("STOP"); } };
  b.addEventListener("pointerup", up); b.addEventListener("pointercancel", up); b.addEventListener("pointerleave", up);
}
bindHold("btnFwd", "FWD"); bindHold("btnRev", "REV"); bindHold("btnLeft", "LEFT"); bindHold("btnRight", "RIGHT");
document.getElementById("btnStop").addEventListener("click", function () { held = "STOP"; send("STOP"); });
document.getElementById("btnEstop").addEventListener("click", function () { held = "STOP"; send("ESTOP"); });
document.getElementById("btnReset").addEventListener("click", function () { held = "STOP"; send("RESET"); });
document.getElementById("btnDump").addEventListener("click", function () { send("LOGDUMP"); });
document.getElementById("mManual").addEventListener("click", function () { held = "STOP"; send("MODE:MANUAL"); });
document.getElementById("mPractice").addEventListener("click", function () { held = "STOP"; send("MODE:PRACTICE"); });
document.getElementById("mComp").addEventListener("click", function () { held = "STOP"; send("MODE:COMPETITION"); });
document.getElementById("mLine").addEventListener("click", function () { held = "STOP"; send("MODE:LINE"); });
document.getElementById("mObst").addEventListener("click", function () { held = "STOP"; send("MODE:OBSTACLE"); });
document.getElementById("mBalloon").addEventListener("click", function () { held = "STOP"; send("MODE:BALLOON"); });
document.getElementById("spd").addEventListener("input", function (e) { document.getElementById("spdLbl").textContent = e.target.value + "%"; send("SPEED:" + e.target.value); });
document.getElementById("str").addEventListener("input", function (e) { document.getElementById("strLbl").textContent = e.target.value; send("STEER:" + e.target.value); });
connect();
</script>
</body>
</html>
)rawliteral";

#endif // WEB_UI_H
