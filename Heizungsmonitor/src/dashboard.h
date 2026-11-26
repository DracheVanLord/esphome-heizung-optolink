#pragma once
#include <pgmspace.h>
const char DASHBOARD[] PROGMEM = R"HTML(<!doctype html>
<html lang="de"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Heizungsmonitor</title>
<style>
:root{color-scheme:dark;--bg:#0c1419;--panel:#142128;--card:#1a2a32;--line:#2b404a;--text:#edf5f4;--muted:#a2b8bd;--mint:#84e4cb;--amber:#ffc688;--red:#ffada7}
*{box-sizing:border-box}body{margin:0;background:radial-gradient(ellipse at 85% 0,#17352f 0,transparent 45%),var(--bg);color:var(--text);font:15px/1.5 system-ui,-apple-system,Segoe UI,sans-serif}main{max-width:1240px;margin:auto;padding:32px 28px 48px}h1,h2,h3,p{margin:0}h1{font-size:clamp(30px,4vw,46px);letter-spacing:-.045em;line-height:1.12}h2{font-size:20px;letter-spacing:-.025em}h3{font-size:14px}a{color:var(--mint);text-underline-offset:4px}button,a,input,select,summary{ -webkit-tap-highlight-color:transparent}button:focus-visible,a:focus-visible,input:focus-visible,select:focus-visible,summary:focus-visible,canvas:focus-visible{outline:2px solid var(--mint);outline-offset:4px}
header{display:flex;justify-content:space-between;align-items:center;gap:24px;margin-bottom:24px}.eyebrow{color:var(--mint);font-size:10px;font-weight:800;letter-spacing:.2em;text-transform:uppercase;margin-bottom:9px}.brand{display:flex;align-items:center;gap:16px}.brand-mark{display:grid;place-items:center;width:52px;height:52px;flex-shrink:0;border-radius:16px;background:var(--mint);color:#132a28;font-size:29px;font-weight:300}.connection{text-align:right;font-size:12px}.connection p{max-width:360px;margin-top:8px;color:var(--muted)}.badge{display:inline-flex;align-items:center;gap:7px;border:1px solid #42685e;background:#203c34;color:var(--mint);border-radius:30px;padding:5px 10px;font-size:10px;letter-spacing:.07em;font-weight:800;white-space:nowrap}.badge::before{content:'';width:6px;height:6px;border-radius:50%;background:currentColor}.badge.demo{color:var(--amber);background:#382d22;border-color:#64503b}.badge.offline{color:var(--amber);border-color:#64503b;background:#382d22}.muted,small{color:var(--muted)}small{font-size:12px}section{background:var(--panel);border:1px solid var(--line);border-radius:22px;padding:24px;margin-top:18px;min-width:0}.section-head{display:flex;justify-content:space-between;align-items:center;gap:14px;flex-wrap:wrap;margin-bottom:18px}.section-head .eyebrow{margin-bottom:3px}.section-info{font-size:12px;color:var(--muted);margin:14px 0 0}.grid{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:12px}.room-grid{grid-template-columns:repeat(3,minmax(0,1fr))}.card{background:var(--card);border:1px solid #2d424b;border-radius:15px;padding:17px 18px;min-width:0}.card>small:first-child{display:block;min-height:36px;font-size:12px;font-weight:600;line-height:1.4;color:#bacbd0}.card strong{display:flex;align-items:baseline;gap:7px;white-space:nowrap;font-size:clamp(22px,2.5vw,32px);line-height:1.3;font-weight:650;letter-spacing:-.045em;margin:8px 0}.card strong.is-empty{color:#6e8993;font-weight:400}.card .unit{font-size:.48em;font-weight:500;letter-spacing:0;color:var(--muted);white-space:nowrap}.value-note{display:block;font-size:11px;min-height:16px;color:var(--muted)}.room-grid .card{background:linear-gradient(145deg,#213c3c,var(--card));border-color:#375650}.room-grid .card strong{font-size:clamp(30px,4vw,48px);color:var(--mint)}.room-grid .card>small:first-child{min-height:0}.flow{color:var(--amber)}.ret{color:var(--mint)}.out{color:#a4c3ff}
.health{padding:17px 22px;border-left:3px solid var(--mint)}.health summary{display:flex;align-items:center;justify-content:space-between;gap:16px;list-style:none}.health summary::-webkit-details-marker{display:none}.health summary::after{content:'Details +';color:var(--muted);white-space:nowrap;font-size:12px}.health details[open] summary::after{content:'Details −'}.health strong{font-size:14px;font-weight:600}.health h2{font-size:11px;text-transform:uppercase;letter-spacing:.13em;color:var(--muted);margin-bottom:5px}summary{cursor:pointer;font-weight:600}#checks-list{list-style:none;padding:0;margin:18px 0 0;display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:10px}#checks-list li{border:1px solid var(--line);border-radius:12px;padding:13px 15px;background:#111e25;font-size:12px}#checks-list li strong{display:block;font-size:12px;margin-bottom:5px}#checks-list li span{display:block;color:#b5c7cb;font-size:11px}#checks-updated{margin-top:12px;font-size:11px}.check-error{color:var(--red)}.check-warning{color:var(--amber)}.check-ok{color:var(--mint)}.check-pending,.check-skipped{color:var(--muted)}
input,button,select{font:inherit;border:1px solid #49636d;border-radius:10px;padding:10px 13px}input,select{background:#101c23;color:var(--text);max-width:100%}input{width:8em}input[type=date]{width:auto}button,.button-link{background:var(--mint);color:#102624;font-weight:750;cursor:pointer;display:inline-flex;align-items:center;justify-content:center;gap:8px;border:0;text-decoration:none;font-size:12px;min-height:40px}.button-link{border-radius:10px;padding:10px 15px}.button-link[hidden]{display:none}button:hover,.button-link:hover{filter:brightness(1.1)}button:disabled{cursor:wait;opacity:.5}form,.export-tools{display:flex;align-items:center;flex-wrap:wrap;gap:10px}label{font-size:12px;color:#c2d1d5}.period-control{display:flex;align-items:center;gap:10px}.period-control select{font-size:12px}.chart-panel{padding-bottom:18px}.chart-tools{border-top:1px solid var(--line);padding-top:17px}#series-picker>summary{font-size:12px;color:var(--mint);list-style:none;display:flex;align-items:center;gap:8px}#series-picker>summary::before{content:'+';font-size:19px;font-weight:400}#series-picker[open]>summary::before{content:'−'}#series-count{color:var(--muted);font-size:11px;font-weight:400;margin-left:auto}.series-group-title{font-size:10px;font-weight:750;letter-spacing:.1em;text-transform:uppercase;color:var(--muted);margin:18px 0 8px}.series-grid{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:8px}.series-option{display:flex;align-items:center;gap:9px;min-height:46px;padding:9px 11px;background:#101c23;border:1px solid var(--line);border-radius:10px;cursor:pointer;position:relative;color:#b7c8ce;line-height:1.3;font-size:11px}.series-option:has(input:checked){border-color:var(--series-color);background:#20343b;color:#fff}.series-option input{appearance:none;-webkit-appearance:none;width:16px;height:16px;padding:0;margin:0;flex-shrink:0;border:1px solid #5c7580;border-radius:5px;background:#0d171d;cursor:pointer}.series-option input:checked{background:var(--series-color);border-color:var(--series-color)}.series-option input:checked::after{content:'✓';display:block;text-align:center;font-size:12px;font-weight:900;line-height:14px;color:#102127}.series-option .series-name{overflow-wrap:anywhere}.series-option .series-unit{color:var(--muted);font-size:10px;margin-left:auto;white-space:nowrap}#chart-wrap{position:relative;margin-top:22px}canvas{display:block;width:100%;height:310px}#chart{touch-action:pan-y;cursor:crosshair}#chart-guide{position:absolute;top:27px;bottom:26px;width:1px;background:#b7d9d3;pointer-events:none}#chart-tip{position:absolute;z-index:1;top:8px;max-width:min(320px,100%);background:#0b161df2;box-shadow:0 12px 30px #0005;border:1px solid #567780;border-radius:12px;padding:12px 14px;font-size:12px;pointer-events:none}#chart-tip div+div{margin-top:7px}#chart-legend{list-style:none;padding:0;display:flex;gap:8px;flex-wrap:wrap;margin:18px 0 12px}#chart-legend li{font-size:11px;background:#101c23;border:1px solid var(--line);border-radius:20px;padding:6px 10px}#chart-legend li::before{content:'●';margin-right:6px}#chartHint{display:block;font-size:11px;line-height:1.6}#room-storage{margin-top:10px;font-size:11px}.empty-chart{display:grid;place-items:center;position:absolute;inset:27px 16px 26px 8px;text-align:center;pointer-events:none}.empty-chart[hidden]{display:none}.empty-chart b{display:block;font-size:16px;font-weight:500;margin-bottom:5px}.empty-chart p{color:var(--muted);font-size:12px;max-width:320px}
#hardware-points{margin-top:18px;grid-template-columns:repeat(3,minmax(0,1fr))}#hardware-points .card strong,#points .card strong{font-size:25px}.section-caption{color:var(--muted);font-size:12px;margin-top:5px}.bottom-grid{display:grid;grid-template-columns:1.25fr 1fr;gap:18px}.bottom-grid section{margin-top:18px}.storage-status{font-size:12px;color:var(--muted);margin:0 0 18px}.export-tools label{width:100%;font-size:11px}.danger-zone{margin-top:22px;padding-top:18px;border-top:1px solid var(--line)}.danger-zone p{font-size:11px;line-height:1.6;color:var(--muted);margin:7px 0 13px}.danger{background:#382529;color:#ffb6ae;border:1px solid #794c4e}.format-status{font-size:12px;margin-top:12px;min-height:18px}.format-status[data-state=error]{color:var(--red)}.format-status[data-state=success]{color:var(--mint)}#settings label{width:100%}#saved{font-size:12px;margin:14px 0 12px}footer{display:flex;justify-content:space-between;gap:16px;flex-wrap:wrap;color:#8099a3;font-size:11px;padding:24px 2px 0}.archive{border-style:dashed}.archive summary{font-size:13px;color:var(--amber)}.archive .grid{margin-top:15px}
@media(max-width:900px){.series-grid{grid-template-columns:repeat(3,minmax(0,1fr))}.grid{grid-template-columns:repeat(2,minmax(0,1fr))}.room-grid{grid-template-columns:repeat(3,minmax(0,1fr))}.bottom-grid{grid-template-columns:1fr}#hardware-points{grid-template-columns:repeat(2,minmax(0,1fr))}}
@media(max-width:580px){main{padding:22px 14px 30px}header{align-items:flex-start;flex-direction:column;gap:16px}.connection{text-align:left;width:100%;display:flex;align-items:center;gap:12px}.connection p{font-size:10px;margin:0}.brand-mark{width:44px;height:44px;border-radius:13px}.eyebrow{font-size:9px}section{padding:18px 14px;border-radius:17px}.section-head{gap:12px}h2{font-size:18px}.room-grid{grid-template-columns:1fr 1fr}.room-grid .card:first-child{grid-column:1/-1}.room-grid .card:first-child strong{font-size:52px}.room-grid .card strong{font-size:32px}.card{padding:14px 12px}.card strong{font-size:27px}.card>small:first-child{font-size:11px}.value-note{font-size:10px}.series-grid{grid-template-columns:repeat(2,minmax(0,1fr))}.series-option{font-size:10px;padding:9px 8px;gap:7px}.series-option .series-unit{display:none}#checks-list{grid-template-columns:1fr}.health{padding:14px}.health strong{font-size:12px}.health summary::after{font-size:10px}.period-control{width:100%;justify-content:space-between}.period-control select{flex:1;max-width:240px}canvas{height:270px}#hardware-points .card strong,#points .card strong{font-size:22px}#points{grid-template-columns:repeat(2,minmax(0,1fr))}}
@media(prefers-reduced-motion:no-preference){button,.button-link,.series-option{transition:background .18s,border-color .18s,filter .18s}}
</style>
<main>
<header><div class="brand"><div class="brand-mark" aria-hidden="true">♨</div><div><p class="eyebrow">ESP32 · Privat &amp; lokal</p><h1>Heizung im Blick</h1></div></div><div class="connection"><span class="badge offline" id="connection-badge">VERBINDE …</span><p id="status" role="status">Verbinde mit dem ESP32 …</p></div></header>
<section class="health"><details id="health-details"><summary><div><h2>Starttest &amp; Gerätestatus</h2><strong id="checks-summary" class="check-pending" role="alert">Starttest wird abgefragt …</strong></div></summary><ul id="checks-list"></ul><p id="checks-updated" class="muted"></p></details></section>
<section><div class="section-head"><div><p class="eyebrow">Dein Raum</p><h2>Raumklima</h2></div><span class="badge">GOVEE H5179 · LIVE</span></div><div class="grid room-grid">
<div class="card"><small>Raumtemperatur</small><strong id="room-temp" class="is-empty">—</strong></div>
<div class="card"><small>Luftfeuchtigkeit</small><strong id="room-humidity" class="is-empty">—</strong></div>
<div class="card"><small>Batteriestand</small><strong id="room-battery" class="is-empty">—</strong></div>
</div><p class="section-info" id="room-status" role="status">Warte auf Bluetooth-Daten …</p></section>
<section><div class="section-head"><div><p class="eyebrow">Anlage &amp; Fühler</p><h2>Heizung</h2></div><span class="badge">LIVE · HARDWARE</span></div><div class="grid">
<div class="card"><small>Vorlauftemperatur</small><strong class="flow" id="flow">—</strong></div>
<div class="card"><small>Fühler 1 · GPIO4</small><strong class="ret" id="returnTemp">—</strong></div>
<div class="card"><small>Fühler 2 · GPIO27</small><strong id="probe2">—</strong></div>
<div class="card"><small>Außentemperatur</small><strong class="out" id="outside">—</strong></div>
<div class="card"><small>Brennerfreigabe</small><strong id="burner">—</strong></div>
<div class="card"><small>Brennerstarts gesamt</small><strong id="starts">—</strong></div>
<div class="card"><small>Brennerstunden gesamt</small><strong id="runtime">—</strong></div>
<div class="card"><small>Öl geschätzt seit Erfassung</small><strong id="oil">—</strong></div>
</div><p id="hardware-status" class="section-info" role="status">Optolink und Temperaturfühler werden geprüft …</p></section>
<section class="chart-panel"><div class="section-head"><div><p class="eyebrow">Messwerte verstehen</p><h2>Verlauf &amp; Vergleich</h2></div><div class="period-control"><label for="period-select">Zeitraum</label><select id="period-select"><option value="900">Aktuell · 15 Minuten</option><option value="3600">Letzte Stunde</option><option value="86400" selected>Letzter Tag</option><option value="604800">Letzte Woche</option><option value="2592000">Letzter Monat · 30 Tage</option><option value="31536000">Letztes Jahr · 365 Tage</option></select></div></div>
<div class="chart-tools"><details id="series-picker"><summary>Kurven auswählen <span id="series-count"></span></summary><div id="series"><p class="series-group-title">Live · Raum &amp; Anlage</p><div id="series-live" class="series-grid"></div><p class="series-group-title">Demo-Archiv · Simulation</p><div id="series-demo" class="series-grid"></div></div></details></div>
<div style="overflow-x:auto"><div id="chart-wrap"><canvas id="chart" tabindex="0" aria-label="Messpunkt wählen per Maus, Tippen oder Pfeiltasten"></canvas><div id="chart-guide" hidden></div><div id="chart-tip" role="status" hidden></div><div id="chart-empty" class="empty-chart" hidden><div><b>Noch keine Kurve zu sehen</b><p>Wähle eine Kurve mit Messpunkten oder sieh dir das Demo-Archiv an.</p></div></div></div></div><ul id="chart-legend"></ul><small id="chartHint"></small><p id="room-storage" class="muted"></p></section>
<section><details id="hardware-details"><summary>Alle Hardware-Datenpunkte <span class="muted">· Optolink &amp; DS18B20</span></summary><p class="section-caption">Aktuelle Werte, Adressen und Empfangsstatus deiner Anlage.</p><div id="hardware-points" class="grid"></div></details></section>
<div class="bottom-grid"><section><div class="section-head"><div><p class="eyebrow">Deine Daten</p><h2>Speicher &amp; Export</h2></div></div><p id="sd-status" class="storage-status">SD-Status wird geprüft …</p><div class="export-tools"><label for="export-date">CSV herunterladen · UTC-Tag</label><input type="date" id="export-date"><a id="export-link" class="button-link" hidden>Herunterladen ↓</a></div><div class="danger-zone"><h3>SD-Karte neu einrichten</h3><p>Die Formatierung löscht alle Dateien auf der eingelegten Karte. Es folgen zwei Bestätigungen. Große SDXC-Karten werden mit FAT32 eingerichtet.</p><button type="button" id="format-sd" class="danger">SD-Karte formatieren …</button><p id="format-status" class="format-status" role="status" aria-live="polite"></p></div></section>
<section><div class="section-head"><div><p class="eyebrow">Konfiguration</p><h2>Öl-Schätzung</h2></div></div><form id="settings"><label for="rate">Durchsatz bei laufendem Brenner (l/h)</label><input id="rate" type="number" min="0.01" max="100" step="0.01" required value="2.50"><button>Speichern</button></form><p id="saved" class="muted" role="status">Annahme 2,50 l/h. Die Einstellung gilt für diesen Browser.</p><small>Aufgezeichnete Brennerlaufzeit × Durchsatz. Der Verbrauch ist eine Schätzung. Ein geänderter Durchsatz berechnet den erfassten Zeitraum neu.</small></section></div>
<section class="archive"><details><summary>Demo-Archiv ansehen · SIMULATION</summary><p id="period" class="section-info"></p><div id="points" class="grid"></div><p class="section-info"><a href="/api/history" download="kw2-demo-48h.json">Demo-Verlauf als JSON herunterladen ↓</a></p><small>Letzter simulierter Wert je Datenpunkt. Demo-Kurven sind im Diagramm gestrichelt.</small></details></section>
<footer><span>Heizungsmonitor · ESP32</span><span>Lokal im WLAN · Messwerte bleiben bei dir</span></footer>
</main>
<script>
'use strict';
const el = id => document.getElementById(id);
const fmt = (value, digits) => value.toLocaleString('de-DE', {
  minimumFractionDigits: digits, maximumFractionDigits: digits
});
const duration = seconds => [Math.floor(seconds / 3600), Math.floor(seconds / 60) % 60, seconds % 60]
  .map(value => String(value).padStart(2, '0')).join(':');
let rate = 2.5;
let last;
let liveBurnerRuntime = null;
try {
  const stored = Number(localStorage.getItem('heizungsmonitor.oilRate'));
  if (stored >= 0.01 && stored <= 100) rate = stored;
} catch {}
el('rate').value = rate;
function showOil() {
  setValue(el('oil'), liveBurnerRuntime === null ? null : Number((liveBurnerRuntime * rate).toFixed(3)), 'l');
}
el('settings').addEventListener('submit', event => {
  event.preventDefault();
  rate = el('rate').valueAsNumber;
  showOil();
  try {
    localStorage.setItem('heizungsmonitor.oilRate', String(rate));
    el('saved').textContent = 'In diesem Browser gespeichert.';
  } catch {
    el('saved').textContent = 'Für diese Sitzung übernommen. Browserspeicher ist nicht verfügbar.';
  }
});
const time = new Intl.DateTimeFormat('de-DE', {
  timeZone: 'Europe/Berlin', day: '2-digit', month: '2-digit',
  hour: '2-digit', minute: '2-digit'
});
const stamp = seconds => time.format(seconds * 1000);
function setValue(node, value, unit = '') {
  node.classList.toggle('is-empty', value == null);
  node.replaceChildren();
  if (value == null) node.textContent = '—';
  else {
    const number = document.createElement('span');
    number.textContent = typeof value === 'boolean' ? (value ? 'Ein' : 'Aus')
      : typeof value === 'number' ? value.toLocaleString('de-DE', {maximumFractionDigits: 3}) : value;
    node.append(number);
    if (unit && typeof value === 'number') {
      const label = document.createElement('span'); label.className = 'unit'; label.textContent = unit;
      node.append(label);
    }
  }
  let note = node.parentElement.querySelector('.value-note');
  if (!note) { note = document.createElement('small'); note.className = 'value-note'; node.after(note); }
  note.textContent = value == null ? 'Noch kein Messwert' : '';
}
const display = (value, unit) => {
  if (value === null) return unit === 'Nur Anzeige' ? 'Referenzparameter' : 'Noch kein Messwert';
  if (typeof value === 'boolean') return value ? 'Ein' : 'Aus';
  if (typeof value === 'number') {
    return value.toLocaleString('de-DE', {maximumFractionDigits: 3}) + (unit ? '\u00a0' + unit : '');
  }
  return value;
};
const palette = ['#ffbd74','#6de3c3','#9cbfff','#f5a8dc','#f3e279','#c5b0ff','#8fe6f7','#ffa6a0'];
const series = [];
let roomRows = [];
let hardwareRows = [];
let hardwareFieldsAdded = false;
let hardwareState = null;
let chartState;
let inspectedTime;
const preferencesKey = 'heizungsmonitor.chart.v1';
let preferences = {};
try { preferences = JSON.parse(localStorage.getItem(preferencesKey)) || {}; } catch {}
const periodSelect = el('period-select');
if (Array.from(periodSelect.options).some(option => option.value === preferences.period)) {
  periodSelect.value = preferences.period;
}
const picker = el('series-picker');
picker.open = preferences.open === true;
function saveChartPreferences() {
  try {
    localStorage.setItem(preferencesKey, JSON.stringify({
      period: periodSelect.value,
      open: picker.open,
      series: series.filter(item => item.input.checked).map(item => item.key)
    }));
  } catch {}
}
picker.addEventListener('toggle', () => { if (series.length) saveChartPreferences(); });
function addSeries(name, unit, kind, isDemo, getPoints, selected = false) {
  const input = document.createElement('input');
  input.type = 'checkbox';
  const key = (isDemo ? 'demo:' : 'live:') + name;
  input.checked = Array.isArray(preferences.series) ? preferences.series.includes(key) : selected;
  input.addEventListener('change', () => {
    saveChartPreferences();
    draw();
  });
  const color = palette[series.length % palette.length];
  const label = document.createElement('label');
  label.className = 'series-option';
  label.style.setProperty('--series-color', color);
  const title = document.createElement('span'); title.className = 'series-name'; title.textContent = name;
  const suffix = document.createElement('span'); suffix.className = 'series-unit'; suffix.textContent = unit;
  label.append(input, title, suffix);
  el(isDemo ? 'series-demo' : 'series-live').append(label);
  series.push({key, name, unit, kind, isDemo, getPoints, input, color});
}
function draw() {
  if (!last) return;
  const selected = series.filter(item => item.input.checked);
  el('series-count').textContent = selected.length + ' ausgewählt';
  const liveEnd = selected.some(item => !item.isDemo) ? Math.floor(Date.now() / 1000) : null;
  const demoEnd = last.rows.at(-1)[0];
  const liveSelected = selected.some(item => !item.isDemo);
  const shiftDemo = liveSelected && liveEnd != null && selected.some(item => item.isDemo);
  const end = liveSelected && liveEnd != null ? Math.max(liveEnd, Math.floor(Date.now() / 1000)) : demoEnd;
  const start = end - Number(el('period-select').value);
  const traces = selected.map((item, index) => {
    const shift = item.isDemo && shiftDemo ? liveEnd - demoEnd : 0;
    const points = item.getPoints().map(([t, v]) => [t + shift, v]).filter(([t]) => t >= start && t <= end);
    return {...item, points, shift, index};
  });
  const legend = el('chart-legend');
  legend.replaceChildren();
  for (const trace of traces) {
    const li = document.createElement('li');
    li.style.color = trace.color;
    let info = trace.name + (trace.isDemo ? ' · Demo' : ' · Live');
    if (!trace.points.length) info += ' · keine Daten';
    else if (trace.kind === 'numeric') {
      const average = trace.points.reduce((total, point) => total + point[1], 0) / trace.points.length;
      info += ' · Ø ' + fmt(average, 1) + (trace.unit ? ' ' + trace.unit : '');
    }
    li.textContent = info;
    legend.append(li);
  }
  const canvas = el('chart');
  const visible = traces.filter(trace => trace.points.length);
  el('chart-empty').hidden = visible.length > 0;
  const axes = new Map();
  for (const trace of visible) {
    const key = trace.kind === 'binary' ? 'Status' : trace.unit || 'Wert';
    if (!axes.has(key)) axes.set(key, {key, min: Infinity, max: -Infinity});
    const axis = axes.get(key);
    for (const [, value] of trace.points) {
      axis.min = Math.min(axis.min, value);
      axis.max = Math.max(axis.max, value);
    }
    trace.scale = axis;
  }
  const ctx = canvas.getContext('2d');
  ctx.font = '12px system-ui';
  let left = 8;
  for (const axis of axes.values()) {
    if (axis.key === 'Status') {
      Object.assign(axis, {min: 0, max: 1, labels: ['Aus', '', '', '', 'Ein']});
    } else {
      if (axis.key === '%') {
        Object.assign(axis, {min: 0, max: 100});
      } else {
        const span = Math.max(axis.max - axis.min, axis.key === 'Starts' ? 4 : 1);
        const magnitude = 10 ** Math.floor(Math.log10(span / 4));
        for (const factor of [1, 2, 2.5, 5, 10, 20]) {
          const step = Math.max(axis.key === 'Starts' ? 1 : 0, factor * magnitude);
          const min = Math.floor(axis.min / step) * step;
          if (min + 4 * step >= axis.max && (axis.key !== 'Starts' || Number.isInteger(step))) {
            Object.assign(axis, {min, max: min + 4 * step});
            break;
          }
        }
      }
      axis.labels = Array.from({length: 5}, (_, i) =>
        (axis.min + (axis.max - axis.min) * i / 4).toLocaleString('de-DE', {maximumFractionDigits: 3}));
    }
    axis.right = left + Math.ceil(Math.max(...[axis.key, ...axis.labels].map(text => ctx.measureText(text).width))) + 12;
    left = axis.right + 4;
  }
  el('chart-wrap').style.minWidth = axes.size ? (left + 180) + 'px' : '';
  const w = canvas.clientWidth, h = canvas.clientHeight;
  const dpr = window.devicePixelRatio || 1;
  canvas.width = Math.round(w * dpr);
  canvas.height = Math.round(h * dpr);
  ctx.scale(dpr, dpr);
  ctx.font = '12px system-ui';
  ctx.fillStyle = '#adc2c5';
  if (!visible.length) {
    chartState = undefined;
    hideInspection();
    el('chartHint').textContent = traces.length ? 'Für diesen Zeitraum liegen noch keine Werte vor.' : 'Wähle mindestens eine Kurve aus.';
    return;
  }
  const first = Math.min(...visible.map(trace => trace.points[0][0]));
  const chartStart = Math.min(first, end - 60);
  const bottom = h - 26;
  const top = 27, right = w - 16;
  const x = t => left + (t - chartStart) / (end - chartStart) * (right - left);
  ctx.strokeStyle = '#344951';
  ctx.textAlign = 'right';
  for (const axis of axes.values()) {
    ctx.fillText(axis.key, axis.right - 4, 12);
    ctx.beginPath();
    ctx.moveTo(axis.right, top);
    ctx.lineTo(axis.right, bottom);
    ctx.stroke();
  }
  for (let i = 0; i <= 4; i++) {
    const y = bottom - i / 4 * (bottom - top);
    ctx.beginPath();
    ctx.moveTo(left, y);
    ctx.lineTo(right, y);
    ctx.stroke();
    for (const axis of axes.values()) ctx.fillText(axis.labels[i], axis.right - 4, y + 4);
  }
  const tickCount = w > 650 ? 4 : 1;
  for (let i = 0; i <= tickCount; i++) {
    const t = chartStart + (end - chartStart) * i / tickCount;
    ctx.textAlign = i === 0 ? 'left' : i === tickCount ? 'right' : 'center';
    ctx.fillText(stamp(t), x(t), h - 4);
  }
  for (const trace of visible) {
    const {min, max} = trace.scale;
    const y = value => bottom - (value - min) / (max - min) * (bottom - top);
    ctx.strokeStyle = ctx.fillStyle = trace.color;
    ctx.lineWidth = 2;
    ctx.setLineDash(trace.isDemo ? [5, 4] : []);
    ctx.beginPath();
    trace.points.forEach(([t, value], i) => {
      const previous = trace.points[i - 1];
      if (!previous || t - previous[0] > (trace.isDemo ? 600 : 180)) {
        ctx.moveTo(x(t), y(value));
      } else {
        if (trace.kind === 'binary') ctx.lineTo(x(t), y(previous[1]));
        ctx.lineTo(x(t), y(value));
      }
    });
    ctx.stroke();
    ctx.setLineDash([]);
    for (let i = 0; i < trace.points.length; i++) {
      const [t, value] = trace.points[i];
      const maxGap = trace.isDemo ? 600 : 180;
      if ((!i || t - trace.points[i-1][0] > maxGap) &&
          (i === trace.points.length-1 || trace.points[i+1][0] - t > maxGap)) {
        ctx.beginPath();
        ctx.arc(x(t), y(value), 3, 0, Math.PI * 2);
        ctx.fill();
      }
    }
  }
  const notes = ['Berlin · ' + stamp(first) + ' bis ' + stamp(end)];
  if (first > start + 600) notes.push('Nur der verfügbare Teil des Zeitraums ist dargestellt');
  if (shiftDemo) notes.push('Demo-Zeitachse für den Vergleich an die aktuelle Uhrzeit angelegt');
  if (axes.size > 1) notes.push('Jede Einheit hat ihre eigene Höhenskala');
  notes.push('Gestrichelt: Demo · durchgezogen: live · Lücke: keine Messpunkte');
  el('chartHint').textContent = notes.join(' · ');
  chartState = {
    visible, x, w, left, right, chartStart, end,
    times: [...new Set(visible.flatMap(trace => trace.points.map(point => point[0])))].sort((a,b) => a-b)
  };
  if (inspectedTime != null) {
    if (inspectedTime >= chartStart && inspectedTime <= end) inspect(inspectedTime);
    else hideInspection();
  }
}
function nearestIndex(items, target, timeOf) {
  let low = 0, high = items.length - 1;
  while (low < high) {
    const mid = Math.floor((low + high) / 2);
    if (timeOf(items[mid]) < target) low = mid + 1;
    else high = mid;
  }
  if (low > 0 && target - timeOf(items[low - 1]) <= timeOf(items[low]) - target) return low - 1;
  return low;
}
function hideInspection() {
  inspectedTime = undefined;
  el('chart-guide').hidden = true;
  el('chart-tip').hidden = true;
}
function inspect(target) {
  if (!chartState) return;
  const {visible, x, w, times} = chartState;
  const time = times[nearestIndex(times, target, value => value)];
  inspectedTime = time;
  const marker = x(time);
  const guide = el('chart-guide'), tip = el('chart-tip');
  guide.hidden = false;
  guide.style.left = marker + 'px';
  const title = document.createElement('strong');
  title.style.cssText = 'font-size:inherit;margin:0 0 4px';
  title.textContent = stamp(time);
  tip.replaceChildren(title);
  for (const trace of visible) {
    const [t, value] = trace.points[nearestIndex(trace.points, time, point => point[0])];
    if (Math.abs(t - time) > (trace.isDemo ? 300 : 90)) continue;
    const row = document.createElement('div');
    row.style.color = trace.color;
    const shown = display(trace.kind === 'binary' ? Boolean(value) : value, trace.unit);
    const original = t - trace.shift;
    row.textContent = trace.name + (trace.isDemo ? ' · Demo' : '') + ' · ' + shown
      + (original !== time ? ' (' + stamp(original) + ')' : '');
    tip.append(row);
  }
  tip.hidden = false;
  tip.style.left = '0px';
  const width = tip.offsetWidth;
  tip.style.left = Math.max(0, Math.min(w - width, marker + 12 + width <= w ? marker + 12 : marker - width - 12)) + 'px';
}
function inspectPointer(event) {
  if (!chartState) return;
  const {left, right, chartStart, end} = chartState;
  const offset = event.clientX - el('chart').getBoundingClientRect().left;
  const fraction = Math.max(0, Math.min(1, (offset - left) / (right - left)));
  inspect(chartStart + fraction * (end - chartStart));
}
const plot = el('chart');
plot.addEventListener('pointermove', event => { if (event.pointerType === 'mouse' || event.pointerType === 'pen') inspectPointer(event); });
plot.addEventListener('pointerdown', inspectPointer);
plot.addEventListener('pointerleave', event => { if (event.pointerType !== 'touch') hideInspection(); });
plot.addEventListener('blur', hideInspection);
plot.addEventListener('keydown', event => {
  if (event.key === 'Escape') hideInspection();
  if (!chartState || !['ArrowLeft','ArrowRight'].includes(event.key)) return;
  event.preventDefault();
  const {times} = chartState;
  const index = inspectedTime == null ? times.length - 1
    : nearestIndex(times, inspectedTime, value => value) + (event.key === 'ArrowLeft' ? -1 : 1);
  inspect(times[Math.max(0, Math.min(times.length - 1, index))]);
});
async function refreshRoomHistory() {
  try {
    const response = await fetch('/api/room/history', {cache:'no-store', signal:AbortSignal.timeout(8000)});
    if (!response.ok) throw new Error();
    const data = await response.json();
    roomRows = data.rows.map(([t, temperature, humidity]) => [t, temperature / 100, humidity / 100]);
    el('room-storage').textContent = !data.storageReady ? 'Flash-Speicher nicht verfügbar. Neue Raumwerte bleiben im RAM.'
      : !data.clockReady ? 'Warte auf die Uhrzeit aus dem Netzwerk, bevor neue Raumwerte gespeichert werden.'
      : 'Raumverlauf im ESP32 gespeichert · etwa 24–48 Stunden bei minütlichen Messungen';
    const hardware = await fetch('/api/hardware/history', {cache:'no-store', signal:AbortSignal.timeout(8000)});
    if (hardware.ok) hardwareRows = (await hardware.json()).rows;
    draw();
  } catch {
    // Keep the last successfully downloaded history during a transient disconnect.
  } finally {
    setTimeout(refreshRoomHistory, 30000);
  }
}
function renderStatus(data) {
  el('status').textContent = 'ESP32 verbunden · WLAN ' + data.rssi + ' dBm · Laufzeit ' + duration(data.uptime);
}
async function updateStatus() {
  try {
    if (realtimeHealthy()) return;
    const response = await fetch('/api/status', {cache:'no-store', signal:AbortSignal.timeout(5000)});
    if (!response.ok) throw new Error();
    const data = await response.json();
    renderStatus(data);
  } catch {
    el('status').textContent = 'ESP32 gerade nicht erreichbar · angezeigte Werte können veraltet sein';

  } finally {
    setTimeout(updateStatus, 10000);
  }
}
async function loadHistory() {
  try {
    const response = await fetch('/api/history');
    if (!response.ok) throw new Error();
    last = await response.json();
    const newest = last.rows[last.rows.length - 1];
    el('period').textContent = stamp(last.rows[0][0]) + ' – ' + stamp(newest[0]) + ' · ' + last.rows.length + ' gespeicherte Demo-Zeitpunkte';
    last.fields.forEach(([name, address, unit], index) => {
      const card = document.createElement('div');
      card.className = 'card';
      const label = document.createElement('small');
      label.textContent = name + ' · ' + address;
      const value = document.createElement('strong');
      card.append(label, value);
      setValue(value, newest[index + 1], unit);
      if (name === 'WLAN-Signal') value.id = 'live-rssi';
      if (name === 'Laufzeit') value.id = 'live-uptime';
      el('points').append(card);
      const type = typeof newest[index + 1];
      if (type === 'boolean' || type === 'number') {
        addSeries(name, unit, type === 'boolean' ? 'binary' : unit === 'Starts' ? 'counter' : 'numeric', true,
          () => last.rows.filter(row => row[index + 1] != null).map(row => [row[0], Number(row[index + 1])]),
          false);
      }
    });
    addSeries('Raumtemperatur', '°C', 'numeric', false, () => roomRows.map(row => [row[0], row[1]]), true);
    addSeries('Raumluftfeuchtigkeit', '%', 'numeric', false, () => roomRows.map(row => [row[0], row[2]]));
    draw();
    refreshRoomHistory();
    updateStatus();
    refreshHardware();
  } catch {
    el('status').textContent = 'Archiv konnte nicht geladen werden. Seite erneut laden.';
  }
}
function renderHardware(state) {
    hardwareState = state;
    const h = state.optolink;
    el('hardware-status').textContent = h.responses
      ? 'Optolink · ' + h.responses + ' gültige Antworten · ' + h.timeouts + ' Zeitüberschreitungen'
      : h.syncs ? 'Optolink-Synchronisierung erkannt · warte auf gültige Daten'
      : 'Warte auf Optolink · Lesekopf und eingeschaltete Regelung prüfen';
    el('sd-status').textContent = state.sd.busy ? 'SD-Wartung läuft · Protokollierung pausiert' : state.sd.ready
      ? 'microSD bereit · Tagesdateien in UTC · Schreibfehler ' + state.sd.errors
      : 'microSD nicht verfügbar · Karte, Versorgung und Verdrahtung prüfen oder unten neu einrichten.';
    el('export-link').hidden = !state.sd.ready;
    const cards = el('hardware-points');
    cards.replaceChildren();
    for (const field of state.fields) {
      const card = document.createElement('div');
      card.className = 'card';
      const label = document.createElement('small');
      label.textContent = field.name + ' · ' + field.address;
      const value = document.createElement('strong');
      card.append(label, value);
      setValue(value, field.binary && field.value !== null ? Boolean(field.value) : field.value, field.unit);
      const age = document.createElement('small');
      age.textContent = field.devices != null ? field.devices + ' Sensor(en) erkannt'
        : field.age >= 0 ? 'Letzte gültige Antwort vor ' + duration(field.age) : 'Warte auf Messwert';
      card.append(age);
      cards.append(card);
      if (!hardwareFieldsAdded && field.address !== '0x00F8') {
        addSeries(field.name, field.unit, field.binary ? 'binary' : field.unit === 'Starts' ? 'counter' : 'numeric', false,
          () => hardwareRows.filter(row => row[1] === field.id).map(row => [row[0], row[2]]),
          field.address === '0x080C' || field.address === 'GPIO4');
      }
    }
    hardwareFieldsAdded = true;
    const byAddress = address => state.fields.find(field => field.address === address);
    for (const [id, address] of [['flow','0x080C'], ['outside','0x0800'],
        ['returnTemp','GPIO4'], ['probe2','GPIO27'], ['starts','0x088A'], ['runtime','0x08A7']]) {
      const field = byAddress(address);
      if (field) setValue(el(id), field.value, field.unit);
    }
    const burner = byAddress('0x0842');
    setValue(el('burner'), burner?.value == null ? null : Boolean(burner.value));
    const hours = hardwareRows.filter(row => row[1] === byAddress('0x08A7').id);
    liveBurnerRuntime = hours.length >= 2 && hours.at(-1)[2] >= hours[0][2] ? hours.at(-1)[2] - hours[0][2] : null;
    showOil();
    draw();
}
async function refreshHardware() {

  try {
    if (realtimeHealthy() && hardwareState) return;
    const [stateResponse, historyResponse] = await Promise.all([
      fetch('/api/hardware', {cache:'no-store', signal:AbortSignal.timeout(8000)}),
      fetch('/api/hardware/history', {cache:'no-store', signal:AbortSignal.timeout(8000)})
    ]);
    if (!stateResponse.ok || !historyResponse.ok) throw new Error();
    const state = await stateResponse.json();
    hardwareRows = (await historyResponse.json()).rows;
    renderHardware(state);
  } catch {
    el('hardware-status').textContent = 'Hardwarestatus gerade nicht abrufbar · angezeigte Werte können veraltet sein';
  } finally {
    setTimeout(refreshHardware, 10000);
  }
}
const exportDate = el('export-date');
exportDate.value = new Date().toISOString().slice(0,10);
function updateExportLink() {
  el('export-link').href = '/api/export?date=' + encodeURIComponent(exportDate.value);
}
exportDate.addEventListener('change', updateExportLink);
updateExportLink();
periodSelect.addEventListener('change', () => {
  saveChartPreferences();
  hideInspection();
  draw();
});
window.addEventListener('resize', () => { if (last) draw(); });
function renderRoom(room) {
    if (room.address) {
      setValue(el('room-temp'), Number(room.temperature.toFixed(1)), '°C');
      setValue(el('room-humidity'), Number(room.humidity.toFixed(1)), '%');
      setValue(el('room-battery'), room.battery, '%');
      el('room-status').textContent = (room.age > 300 ? 'Werte veraltet' : 'Live-Messwerte')
        + ' · letzter Empfang vor ' + duration(room.age) + ' · Bluetooth ' + room.rssi + ' dBm';
    } else {
      el('room-status').textContent = room.scanning ? 'Suche nach Govee H5179 …' : 'Bluetooth-Scan konnte nicht starten';
      for (const id of ['room-temp', 'room-humidity', 'room-battery']) setValue(el(id), null);
    }
}
async function refreshRoom() {
  try {
    if (realtimeHealthy()) return;
    const response = await fetch('/api/room', {cache:'no-store', signal:AbortSignal.timeout(5000)});
    if (!response.ok) throw new Error();
    const room = await response.json();
    renderRoom(room);
  } catch {
    el('room-status').textContent = 'ESP32 nicht erreichbar · angezeigte Werte können veraltet sein';
  } finally {
    setTimeout(refreshRoom, 10000);
  }
}
function renderDiagnostics(data) {
  const summary = el('checks-summary');
    const phase = data.startupComplete ? 'Gerätestatus' : 'Starttest';
    summary.textContent = data.errors ? phase + ' · ' + data.errors + ' Fehler'
      : data.warnings ? phase + ' · ' + data.warnings + ' Hinweise'
      : data.pending ? 'Starttest läuft · warte auf ' + data.pending + ' Prüfungen' : 'Alle erwarteten Komponenten bereit';
    summary.className = data.errors ? 'check-error' : data.warnings ? 'check-warning' : data.pending ? 'check-pending' : 'check-ok';
    const labels = {ok:'OK', error:'Fehler', warning:'Hinweis', pending:'Warte', skipped:'Abgewählt'};
    const list = el('checks-list');
    list.replaceChildren();
    for (const check of data.checks) {
      const row = document.createElement('li');
      row.className = 'check-' + check.state;
      const heading = document.createElement('strong'); heading.textContent = labels[check.state] + ' · ' + check.name;
      const message = document.createElement('span'); message.textContent = check.message;
      row.append(heading, message);
      list.append(row);
    }
    el('checks-updated').textContent = 'Zuletzt geprüft ' + new Date().toLocaleTimeString('de-DE');
}
async function refreshDiagnostics() {
  const summary = el('checks-summary');
  try {
    if (realtimeHealthy()) return;
    const response = await fetch('/api/diagnostics', {cache:'no-store', signal:AbortSignal.timeout(5000)});
    if (!response.ok) throw new Error();
    const data = await response.json();
    renderDiagnostics(data);
  } catch {
    summary.textContent = 'Gerätestatus nicht erreichbar · Prüfung wiederholt sich automatisch';
    summary.className = 'check-error';
    el('checks-updated').textContent = 'Die angezeigten Prüfergebnisse können veraltet sein.';
  } finally {
    setTimeout(refreshDiagnostics, 2000);
  }
}

for (const id of ['health-details', 'hardware-details']) {
  try { el(id).open = localStorage.getItem('heizungsmonitor.' + id) === 'true'; } catch {}
  el(id).addEventListener('toggle', () => { try { localStorage.setItem('heizungsmonitor.' + id, el(id).open); } catch {} });
}
let socket, socketRetry, socketDelay = 1000, lastPushAt = 0;
const realtimeHealthy = () => socket?.readyState === WebSocket.OPEN && Date.now() - lastPushAt < 12000;
function connectRealtime() {
  clearTimeout(socketRetry);
  try { socket = new WebSocket('ws://' + location.hostname + ':81/'); }
  catch { scheduleSocketRetry(); return; }
  socket.onmessage = event => {
    try {
      const packet = JSON.parse(event.data);
      lastPushAt = Date.now(); socketDelay = 1000;
      el('connection-badge').textContent = 'LIVE · WEBSOCKET';
      el('connection-badge').className = 'badge';
      if (packet.type === 'diagnostics') renderDiagnostics(packet.data);
      if (packet.type === 'live') {
        renderStatus(packet); renderRoom(packet.room);
        const point = packet.room.point;
        if (point?.[0] && (!roomRows.length || point[0] > roomRows.at(-1)[0])) {
          roomRows.push(point); roomRows = roomRows.slice(-2880);
        }
        const incoming = packet.hardware;
        for (const row of incoming.points || []) {
          if (!hardwareRows.some(saved => saved[0] === row[0] && saved[1] === row[1])) hardwareRows.push(row);
        }
        hardwareRows = hardwareRows.slice(-512);
        if (hardwareState) {
          const fields = hardwareState.fields.map(field => {
            const v = incoming.values.find(row => row[0] === field.id);
            return v ? {...field, value:v[1], age:v[2], ...(v[3] >= 0 ? {devices:v[3]} : {})} : field;
          });
          renderHardware({...incoming, fields});
        }
        draw();
      }
    } catch { /* Ignore a malformed frame. HTTP remains available. */ }
  };
  socket.onclose = () => { lastPushAt = 0; scheduleSocketRetry(); };
  socket.onerror = () => socket.close();
}
function scheduleSocketRetry() {
  el('connection-badge').textContent = 'HTTP · VERBINDE …';
  el('connection-badge').className = 'badge offline';
  clearTimeout(socketRetry);
  socketRetry = setTimeout(connectRealtime, socketDelay);
  socketDelay = Math.min(socketDelay * 2, 15000);
}
setInterval(() => {
  if (socket?.readyState === WebSocket.OPEN && lastPushAt && Date.now() - lastPushAt > 20000) socket.close();
}, 5000);
async function sdRequest(action, token) {
  const response = await fetch('/api/sd/' + action, {
    method:'POST', headers:{'X-Heizungsmonitor':'sd-format', 'Content-Type':'application/x-www-form-urlencoded'},
    body:new URLSearchParams(token ? {token} : {}), cache:'no-store', signal:AbortSignal.timeout(15000)
  });
  const data = await response.json();
  if (!response.ok) throw new Error(data.error || 'SD-Anfrage fehlgeschlagen.');
  return data;
}
// Kept separate from DOM handling so CI can test both cancellations and the
// exact two-confirmation path against the code used by this page.
async function runSdFormat(request, confirm) {
  const card = await request('prepare');
  const capacity = (card.bytes / 1e9).toLocaleString('de-DE', {maximumFractionDigits: 1}) + ' GB';
  if (!confirm('1 von 2 · SD-Karte formatieren?\n\nKarte ' + card.cardId + ' · ' + capacity + ' · Ziel ' + card.filesystem + '\nAlle Dateien und Aufzeichnungen auf dieser Karte werden gelöscht.')) return false;
  const second = await request('confirm', card.token);
  if (!confirm('2 von 2 · Endgültig alle Daten löschen?\n\nKarte ' + card.cardId + ' wird jetzt mit ' + card.filesystem + ' neu eingerichtet. Die bisherigen Dateien sind danach nicht mehr verfügbar.\n\nWährenddessen Strom und Karte nicht trennen.')) return false;
  await request('format', second.token);
  return true;
}
let sdDialogOpen = false;
el('format-sd').addEventListener('click', async () => {
  if (sdDialogOpen) return;
  sdDialogOpen = true; el('format-sd').disabled = true;
  const status = el('format-status'); status.dataset.state = 'pending'; status.textContent = 'Prüfe die eingelegte Karte …';
  try {
    const started = await runSdFormat(sdRequest, message => window.confirm(message));
    status.textContent = started ? 'Formatierung gestartet. Strom und Karte nicht trennen.' : 'Abgebrochen. Es wurde keine Formatierung gestartet.';
    if (started) await refreshSdStatus();
  } catch (error) {
    status.dataset.state = 'error'; status.textContent = error.message + ' Bei Verbindungsabbruch den SD-Status abwarten.';
  } finally { sdDialogOpen = false; }
  await refreshSdStatus(true);
});
let sdStatusTimer;
async function refreshSdStatus(preserveMessage = false) {
  clearTimeout(sdStatusTimer);
  try {
    const response = await fetch('/api/sd/status', {cache:'no-store', signal:AbortSignal.timeout(8000)});
    if (!response.ok) throw new Error();
    const state = await response.json();
    el('format-sd').disabled = state.busy || sdDialogOpen;
    if ((!sdDialogOpen && !preserveMessage && (state.state !== 'idle' || !el('format-status').textContent)) || state.busy) {
      el('format-status').dataset.state = state.state;
      el('format-status').textContent = state.message + (state.busy ? ' · ' + state.writtenSectors.toLocaleString('de-DE') + ' Sektoren geschrieben' : '');
    }
  } catch { if (!sdDialogOpen) el('format-sd').disabled = false; }
  finally { sdStatusTimer = setTimeout(refreshSdStatus, 2000); }
}
connectRealtime();
refreshSdStatus();

loadHistory();
refreshRoom();
refreshDiagnostics();

</script></html>)HTML";
