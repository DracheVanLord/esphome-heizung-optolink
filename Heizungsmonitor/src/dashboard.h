#pragma once
#include <pgmspace.h>
const char DASHBOARD[] PROGMEM = R"HTML(<!doctype html>
<html lang="de"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Heizungsmonitor</title>
<style>
*{box-sizing:border-box}body{margin:0;background:#10181d;color:#eaf4f3;font:16px system-ui,sans-serif}
main{max-width:1050px;margin:auto;padding:clamp(16px,4vw,48px)}header{display:flex;align-items:center;gap:14px;flex-wrap:wrap}
h1{font-size:clamp(26px,5vw,44px);margin:0}h2{font-size:19px;margin:0 0 14px}
.badge{background:#ffce77;color:#312000;border-radius:20px;padding:6px 12px;font-weight:800;font-size:12px;letter-spacing:.08em}
.muted,small{color:#adc2c5}.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(140px,1fr));gap:12px}
.card,section{background:#19272e;border:1px solid #32454d;border-radius:16px;padding:16px}
strong{display:block;font-size:25px;margin-top:7px}section{margin-top:16px}canvas{display:block;width:100%;height:240px}
.legend{display:flex;gap:16px;flex-wrap:wrap;margin:0 0 6px}.flow{color:#ffbd74}.ret{color:#6de3c3}.out{color:#9cbfff}
input,button,select{font:inherit;border:1px solid #65828a;border-radius:8px;padding:7px 10px}
select{max-width:100%;background:#10181d;color:#fff}input[type=checkbox]{width:auto}input{background:#10181d;color:#fff;width:8em}button{background:#6de3c3;color:#10181d;cursor:pointer}
form{display:flex;align-items:center;flex-wrap:wrap;gap:9px}
#chart-wrap{position:relative;margin-top:8px}#chart{touch-action:pan-y;cursor:crosshair}
#chart-guide{position:absolute;top:27px;bottom:26px;width:1px;background:#adc2c5;pointer-events:none}
#chart-tip{position:absolute;z-index:1;top:8px;max-width:min(270px,100%);background:#10181d;border:1px solid #65828a;border-radius:8px;padding:8px 10px;font-size:13px;pointer-events:none}
#chart-tip div+div{margin-top:4px}
#checks-summary{font-size:20px;margin:0 0 10px}
#checks-list{padding-left:20px;margin-bottom:0}#checks-list li{margin:8px 0}
.check-error{color:#ffaaa0}.check-warning{color:#ffce77}.check-ok{color:#6de3c3}.check-pending,.check-skipped{color:#adc2c5}
</style>
<main>
<header><h1>Heizungsmonitor</h1><span class="badge">LIVE · HARDWARE</span></header>
<p id="status" class="muted" role="status">Verbinde mit dem ESP32 …</p>
<section><h2>Starttest und Gerätestatus</h2>
<strong id="checks-summary" class="check-pending" role="alert">Starttest wird abgefragt …</strong>
<ul id="checks-list"></ul><p id="checks-updated" class="muted"></p>
</section>
<section><h2>Raumklima · Govee H5179</h2>
<p class="muted" id="room-status" role="status">Warte auf Bluetooth-Daten …</p>
<div class="grid">
<div class="card"><small>Raumtemperatur</small><strong id="room-temp">–</strong></div>
<div class="card"><small>Luftfeuchtigkeit</small><strong id="room-humidity">–</strong></div>
<div class="card"><small>Batterie</small><strong id="room-battery">–</strong></div>
</div></section>
<section><h2>Heizung und Fühler · Live</h2>
<p id="hardware-status" class="muted" role="status">Optolink und Temperaturfühler werden geprüft …</p>
<div class="grid">
<div class="card"><small>Vorlauf</small><strong id="flow">–</strong></div>
<div class="card"><small>Fühler 1 · GPIO4</small><strong id="returnTemp">–</strong></div>
<div class="card"><small>Fühler 2 · GPIO27</small><strong id="probe2">–</strong></div>
<div class="card"><small>Außen</small><strong id="outside">–</strong></div>
<div class="card"><small>Brennerfreigabe</small><strong id="burner">–</strong></div>
<div class="card"><small>Brennerstarts gesamt</small><strong id="starts">–</strong></div>
<div class="card"><small>Brennerstunden gesamt</small><strong id="runtime">–</strong></div>
<div class="card"><small>Öl geschätzt seit Erfassung</small><strong id="oil">–</strong></div>
</div></section>
<section><h2>Hardware-Datenpunkte</h2><div id="hardware-points" class="grid"></div>
<p id="sd-status" class="muted"></p>
<label for="export-date">CSV-Export · UTC-Tag</label>
<input type="date" id="export-date"><a id="export-link" style="color:#9cbfff;margin-left:12px">Herunterladen</a>
</section>
<section><h2>Verlauf und Vergleich</h2>
<label for="period-select">Zeitraum</label>
<select id="period-select">
<option value="900">Aktuell · 15 Minuten</option><option value="3600">Letzte Stunde</option>
<option value="86400" selected>Letzter Tag</option><option value="604800">Letzte Woche</option>
<option value="2592000">Letzter Monat · 30 Tage</option><option value="31536000">Letztes Jahr · 365 Tage</option>
</select>
<details id="series-picker"><summary>Kurven auswählen</summary><div id="series" class="legend"></div></details>
<div style="overflow-x:auto"><div id="chart-wrap">
<canvas id="chart" tabindex="0" aria-label="Messpunkt wählen per Maus, Tippen oder Pfeiltasten"></canvas>
<div id="chart-guide" hidden></div><div id="chart-tip" role="status" hidden></div>
</div></div>
<ul id="chart-legend"></ul>
<small id="chartHint"></small><p id="room-storage" class="muted"></p></section>
<section><details><summary>Demo-Archiv · SIMULATION</summary>
<p id="period" class="muted"></p>
<div id="points" class="grid"></div>
<p><a style="color:#9cbfff" href="/api/history" download="kw2-demo-48h.json">Demo-Verlauf als JSON herunterladen</a></p>
<small>Letzter simulierter Wert je Datenpunkt. Live-Werte stehen unter Hardware-Datenpunkte.</small>
</details></section>
<section><h2>Öl-Schätzung</h2><form id="settings">
<label for="rate">Durchsatz bei laufendem Brenner (l/h)</label>
<input id="rate" type="number" min="0.01" max="100" step="0.01" required value="2.50">
<button>Speichern</button></form>
<p id="saved" class="muted" role="status">Annahme 2,50 l/h. Die Einstellung gilt für diesen Browser.</p>
<small>Brennerlaufzeit in Stunden × Durchsatz. Ein geänderter Durchsatz berechnet die gesamte Brennerstunden gesamt neu.</small>
</section>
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
  el('oil').textContent = liveBurnerRuntime === null ? '–' : fmt(liveBurnerRuntime * rate, 3) + ' l';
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
const display = (value, unit) => {
  if (value === null) return unit === 'Nur Anzeige' ? 'Referenzparameter' : 'Noch kein Messwert';
  if (typeof value === 'boolean') return value ? 'Ein' : 'Aus';
  if (typeof value === 'number') {
    return value.toLocaleString('de-DE', {maximumFractionDigits: 3}) + (unit ? ' ' + unit : '');
  }
  return value;
};
const palette = ['#ffbd74','#6de3c3','#9cbfff','#f5a8dc','#f3e279','#c5b0ff','#8fe6f7','#ffa6a0'];
const series = [];
let roomRows = [];
let hardwareRows = [];
let hardwareFieldsAdded = false;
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
  const label = document.createElement('label');
  label.append(input, ' ' + name + (isDemo ? ' · Demo' : ''));
  el('series').append(label);
  series.push({key, name, unit, kind, isDemo, getPoints, input});
}
function draw() {
  if (!last) return;
  const selected = series.filter(item => item.input.checked);
  const liveEnd = selected.some(item => !item.isDemo) ? Math.floor(Date.now() / 1000) : null;
  const demoEnd = last.rows.at(-1)[0];
  const liveSelected = selected.some(item => !item.isDemo);
  const shiftDemo = liveSelected && liveEnd != null && selected.some(item => item.isDemo);
  const end = liveSelected && liveEnd != null ? Math.max(liveEnd, Math.floor(Date.now() / 1000)) : demoEnd;
  const start = end - Number(el('period-select').value);
  const traces = selected.map((item, index) => {
    const shift = item.isDemo && shiftDemo ? liveEnd - demoEnd : 0;
    const points = item.getPoints().map(([t, v]) => [t + shift, v]).filter(([t]) => t >= start && t <= end);
    return {...item, points, shift, color: palette[index % palette.length], index};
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
    draw();
  } catch {
    // Keep the last successfully downloaded history during a transient disconnect.
  } finally {
    setTimeout(refreshRoomHistory, 30000);
  }
}
async function updateStatus() {
  try {
    const response = await fetch('/api/status', {cache:'no-store'});
    if (!response.ok) throw new Error();
    const data = await response.json();
    el('status').textContent = 'ESP32 verbunden · WLAN ' + data.rssi + ' dBm · Laufzeit ' + duration(data.uptime);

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
      value.textContent = display(newest[index + 1], unit);
      if (name === 'WLAN-Signal') value.id = 'live-rssi';
      if (name === 'Laufzeit') value.id = 'live-uptime';
      card.append(label, value);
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
async function refreshHardware() {
  try {
    const [stateResponse, historyResponse] = await Promise.all([
      fetch('/api/hardware', {cache:'no-store', signal:AbortSignal.timeout(8000)}),
      fetch('/api/hardware/history', {cache:'no-store', signal:AbortSignal.timeout(8000)})
    ]);
    if (!stateResponse.ok || !historyResponse.ok) throw new Error();
    const state = await stateResponse.json();
    hardwareRows = (await historyResponse.json()).rows;
    const h = state.optolink;
    el('hardware-status').textContent = h.responses
      ? 'Optolink · ' + h.responses + ' gültige Antworten · ' + h.timeouts + ' Zeitüberschreitungen'
      : h.syncs ? 'Optolink-Synchronisierung erkannt · warte auf gültige Daten'
      : 'Warte auf Optolink · Lesekopf und eingeschaltete Regelung prüfen';
    el('sd-status').textContent = state.sd.ready
      ? 'microSD bereit · Tagesdateien in UTC · Schreibfehler ' + state.sd.errors
      : 'microSD nicht verfügbar · Karte, Versorgung und Verdrahtung prüfen. Nach Einsetzen ESP32 neu starten.';
    el('export-link').hidden = !state.sd.ready;
    const cards = el('hardware-points');
    cards.replaceChildren();
    for (const field of state.fields) {
      const card = document.createElement('div');
      card.className = 'card';
      const label = document.createElement('small');
      label.textContent = field.name + ' · ' + field.address;
      const value = document.createElement('strong');
      value.textContent = display(field.binary && field.value !== null ? Boolean(field.value) : field.value, field.unit);
      const age = document.createElement('small');
      age.textContent = field.devices != null ? field.devices + ' Sensor(en) erkannt'
        : field.age >= 0 ? 'Letzte gültige Antwort vor ' + duration(field.age) : 'Warte auf Messwert';
      card.append(label, value, age);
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
      el(id).textContent = display(field.value, field.unit);
    }
    const burner = byAddress('0x0842');
    el('burner').textContent = burner.value === null ? '–' : burner.value ? 'Ein' : 'Aus';
    const hours = hardwareRows.filter(row => row[1] === byAddress('0x08A7').id);
    liveBurnerRuntime = hours.length >= 2 && hours.at(-1)[2] >= hours[0][2] ? hours.at(-1)[2] - hours[0][2] : null;
    showOil();
    draw();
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
async function refreshRoom() {
  try {
    const response = await fetch('/api/room', {cache:'no-store', signal:AbortSignal.timeout(5000)});
    if (!response.ok) throw new Error();
    const room = await response.json();
    if (room.address) {
      el('room-temp').textContent = fmt(room.temperature, 1) + ' °C';
      el('room-humidity').textContent = fmt(room.humidity, 1) + ' %';
      el('room-battery').textContent = room.battery + ' %';
      el('room-status').textContent = (room.age > 300 ? 'Werte veraltet' : 'Live-Messwerte')
        + ' · letzter Empfang vor ' + duration(room.age) + ' · Bluetooth ' + room.rssi + ' dBm';
    } else {
      el('room-status').textContent = room.scanning ? 'Suche nach Govee H5179 …' : 'Bluetooth-Scan konnte nicht starten';
      for (const id of ['room-temp', 'room-humidity', 'room-battery']) el(id).textContent = '–';
    }
  } catch {
    el('room-status').textContent = 'ESP32 nicht erreichbar · angezeigte Werte können veraltet sein';
  } finally {
    setTimeout(refreshRoom, 10000);
  }
}
async function refreshDiagnostics() {
  const summary = el('checks-summary');
  try {
    const response = await fetch('/api/diagnostics', {cache:'no-store', signal:AbortSignal.timeout(5000)});
    if (!response.ok) throw new Error();
    const data = await response.json();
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
      row.textContent = labels[check.state] + ' · ' + check.name + ' — ' + check.message;
      list.append(row);
    }
    el('checks-updated').textContent = 'Zuletzt geprüft ' + new Date().toLocaleTimeString('de-DE');
  } catch {
    summary.textContent = 'Gerätestatus nicht erreichbar · Prüfung wiederholt sich automatisch';
    summary.className = 'check-error';
    el('checks-updated').textContent = 'Die angezeigten Prüfergebnisse können veraltet sein.';
  } finally {
    setTimeout(refreshDiagnostics, 2000);
  }
}
loadHistory();
refreshRoom();
refreshDiagnostics();

</script></html>)HTML";
