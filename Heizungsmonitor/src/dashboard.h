#pragma once
#include <pgmspace.h>
const char DASHBOARD[] PROGMEM = R"HTML(<!doctype html>
<html lang="de"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Heizungsmonitor</title>
<script id="load-watchdog">
window.dashboardReady=false;
setTimeout(()=>{
  if(window.dashboardReady || window.dashboardLoading)return;
  const badge=document.getElementById('connection-badge'),status=document.getElementById('status');
  if(badge){badge.textContent='LADEFEHLER';badge.className='badge offline';}
  if(status){
    status.textContent='Die Seite konnte nicht vollständig gestartet werden. Bitte neu laden. ';
    const retry=document.createElement('button');retry.type='button';retry.textContent='Neu laden';
    retry.onclick=()=>location.reload();status.append(retry);
  }
},20000);
</script>
<style>
:root{color-scheme:dark;--bg:#0c1419;--panel:#142128;--card:#1a2a32;--line:#2b404a;--text:#edf5f4;--muted:#a2b8bd;--mint:#84e4cb;--amber:#ffc688;--red:#ffada7}
*{box-sizing:border-box}body{margin:0;background:radial-gradient(ellipse at 85% 0,#17352f 0,transparent 45%),var(--bg);color:var(--text);font:15px/1.5 system-ui,-apple-system,Segoe UI,sans-serif}main{max-width:1240px;margin:auto;padding:32px 28px 48px}h1,h2,h3,p{margin:0}h1{font-size:clamp(30px,4vw,46px);letter-spacing:-.045em;line-height:1.12}h2{font-size:20px;letter-spacing:-.025em}h3{font-size:14px}a{color:var(--mint);text-underline-offset:4px}button,a,input,select,summary{ -webkit-tap-highlight-color:transparent}button:focus-visible,a:focus-visible,input:focus-visible,select:focus-visible,summary:focus-visible,canvas:focus-visible{outline:2px solid var(--mint);outline-offset:4px}
header{display:flex;justify-content:space-between;align-items:center;gap:24px;margin-bottom:24px}.eyebrow{color:var(--mint);font-size:10px;font-weight:800;letter-spacing:.2em;text-transform:uppercase;margin-bottom:9px}.brand{display:flex;align-items:center;gap:16px}.brand-mark{display:grid;place-items:center;width:52px;height:52px;flex-shrink:0;border-radius:16px;background:var(--mint);color:#132a28;font-size:29px;font-weight:300}.connection{text-align:right;font-size:12px}.connection p{max-width:360px;margin-top:8px;color:var(--muted)}.badge{display:inline-flex;align-items:center;gap:7px;border:1px solid #42685e;background:#203c34;color:var(--mint);border-radius:30px;padding:5px 10px;font-size:10px;letter-spacing:.07em;font-weight:800;white-space:nowrap}.badge::before{content:'';width:6px;height:6px;border-radius:50%;background:currentColor}.badge.offline{color:var(--amber);border-color:#64503b;background:#382d22}.muted,small{color:var(--muted)}small{font-size:12px}section{background:var(--panel);border:1px solid var(--line);border-radius:22px;padding:24px;margin-top:18px;min-width:0}.section-head{display:flex;justify-content:space-between;align-items:center;gap:14px;flex-wrap:wrap;margin-bottom:18px}.section-head .eyebrow{margin-bottom:3px}.section-info{font-size:12px;color:var(--muted);margin:14px 0 0}.grid{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:12px}.room-grid{grid-template-columns:repeat(3,minmax(0,1fr))}.card{background:var(--card);border:1px solid #2d424b;border-radius:15px;padding:17px 18px;min-width:0}.card>small:first-child{display:block;min-height:36px;font-size:12px;font-weight:600;line-height:1.4;color:#bacbd0}.card strong{display:flex;align-items:baseline;gap:7px;white-space:nowrap;font-size:clamp(22px,2.5vw,32px);line-height:1.3;font-weight:650;letter-spacing:-.045em;margin:8px 0}.card strong.is-empty{color:#6e8993;font-weight:400}.card .unit{font-size:.48em;font-weight:500;letter-spacing:0;color:var(--muted);white-space:nowrap}.value-note{display:block;font-size:11px;min-height:16px;color:var(--muted)}.room-grid .card{background:linear-gradient(145deg,#213c3c,var(--card));border-color:#375650}.room-grid .card strong{font-size:clamp(30px,4vw,48px);color:var(--mint)}.room-grid .card>small:first-child{min-height:0}.flow{color:var(--amber)}.ret{color:var(--mint)}.out{color:#a4c3ff}
.health{padding:17px 22px;border-left:3px solid var(--mint)}.health summary{display:flex;align-items:center;justify-content:space-between;gap:16px;list-style:none}.health summary::-webkit-details-marker{display:none}.health summary::after{content:'Details +';color:var(--muted);white-space:nowrap;font-size:12px}.health details[open] summary::after{content:'Details −'}.health strong{font-size:14px;font-weight:600}.health h2{font-size:11px;text-transform:uppercase;letter-spacing:.13em;color:var(--muted);margin-bottom:5px}summary{cursor:pointer;font-weight:600}#checks-list{list-style:none;padding:0;margin:18px 0 0;display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:10px}#checks-list li{border:1px solid var(--line);border-radius:12px;padding:13px 15px;background:#111e25;font-size:12px}#checks-list li strong{display:block;font-size:12px;margin-bottom:5px}#checks-list li span{display:block;color:#b5c7cb;font-size:11px}#checks-updated{margin-top:12px;font-size:11px}.check-error{color:var(--red)}.check-warning{color:var(--amber)}.check-ok{color:var(--mint)}.check-pending,.check-skipped{color:var(--muted)}
input,button,select{font:inherit;border:1px solid #49636d;border-radius:10px;padding:10px 13px}input,select{background:#101c23;color:var(--text);max-width:100%}input{width:8em}input[type=date]{width:auto}button,.button-link{background:var(--mint);color:#102624;font-weight:750;cursor:pointer;display:inline-flex;align-items:center;justify-content:center;gap:8px;border:0;text-decoration:none;font-size:12px;min-height:40px}.button-link{border-radius:10px;padding:10px 15px}.button-link[hidden]{display:none}button:hover,.button-link:hover{filter:brightness(1.1)}button:disabled{cursor:wait;opacity:.5}form,.export-tools{display:flex;align-items:center;flex-wrap:wrap;gap:10px}label{font-size:12px;color:#c2d1d5}.period-control{display:flex;align-items:center;gap:10px}.period-control select{font-size:12px}.chart-panel{padding-bottom:18px}.chart-tools{border-top:1px solid var(--line);padding-top:17px}#series-picker>summary{font-size:12px;color:var(--mint);list-style:none;display:flex;align-items:center;gap:8px}#series-picker>summary::before{content:'+';font-size:19px;font-weight:400}#series-picker[open]>summary::before{content:'−'}#series-count{color:var(--muted);font-size:11px;font-weight:400;margin-left:auto}.series-group-title{font-size:10px;font-weight:750;letter-spacing:.1em;text-transform:uppercase;color:var(--muted);margin:18px 0 8px}.series-grid{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:8px}.series-option{display:flex;align-items:center;gap:9px;min-height:46px;padding:9px 11px;background:#101c23;border:1px solid var(--line);border-radius:10px;cursor:pointer;position:relative;color:#b7c8ce;line-height:1.3;font-size:11px}.series-option:has(input:checked){border-color:var(--series-color);background:#20343b;color:#fff}.series-option input{appearance:none;-webkit-appearance:none;width:16px;height:16px;padding:0;margin:0;flex-shrink:0;border:1px solid #5c7580;border-radius:5px;background:#0d171d;cursor:pointer}.series-option input:checked{background:var(--series-color);border-color:var(--series-color)}.series-option input:checked::after{content:'✓';display:block;text-align:center;font-size:12px;font-weight:900;line-height:14px;color:#102127}.series-option .series-name{overflow-wrap:anywhere}.series-option .series-unit{color:var(--muted);font-size:10px;margin-left:auto;white-space:nowrap}#chart-wrap{position:relative;margin-top:22px}canvas{display:block;width:100%;height:310px}#chart{touch-action:pan-y;cursor:crosshair}#chart-guide{position:absolute;top:27px;bottom:26px;width:1px;background:#b7d9d3;pointer-events:none}#chart-tip{position:absolute;z-index:1;top:8px;max-width:min(320px,100%);background:#0b161df2;box-shadow:0 12px 30px #0005;border:1px solid #567780;border-radius:12px;padding:12px 14px;font-size:12px;pointer-events:none}#chart-tip div+div{margin-top:7px}#chart-legend{list-style:none;padding:0;display:flex;gap:8px;flex-wrap:wrap;margin:18px 0 12px}#chart-legend li{font-size:11px;background:#101c23;border:1px solid var(--line);border-radius:20px;padding:6px 10px}#chart-legend li::before{content:'●';margin-right:6px}#chartHint{display:block;font-size:11px;line-height:1.6}#room-storage{margin-top:10px;font-size:11px}.empty-chart{display:grid;place-items:center;position:absolute;inset:27px 16px 26px 8px;text-align:center;pointer-events:none}.empty-chart[hidden]{display:none}.empty-chart b{display:block;font-size:16px;font-weight:500;margin-bottom:5px}.empty-chart p{color:var(--muted);font-size:12px;max-width:320px}
#hardware-points{margin-top:18px;grid-template-columns:repeat(3,minmax(0,1fr))}#hardware-points .card strong{font-size:25px}.section-caption{color:var(--muted);font-size:12px;margin-top:5px}.bottom-grid{display:grid;grid-template-columns:1.25fr 1fr;gap:18px}.bottom-grid section{margin-top:18px}.storage-status{font-size:12px;color:var(--muted);margin:0 0 18px}.export-tools label{width:100%;font-size:11px}.danger-zone{margin-top:22px;padding-top:18px;border-top:1px solid var(--line)}.danger-zone p{font-size:11px;line-height:1.6;color:var(--muted);margin:7px 0 13px}.danger{background:#382529;color:#ffb6ae;border:1px solid #794c4e}.format-status{font-size:12px;margin-top:12px;min-height:18px}.format-status[data-state=error]{color:var(--red)}.format-status[data-state=success]{color:var(--mint)}#settings label{width:100%}#saved{font-size:12px;margin:14px 0 12px}footer{display:flex;justify-content:space-between;gap:16px;flex-wrap:wrap;color:#8099a3;font-size:11px;padding:24px 2px 0}
@media(max-width:900px){.series-grid{grid-template-columns:repeat(3,minmax(0,1fr))}.grid{grid-template-columns:repeat(2,minmax(0,1fr))}.room-grid{grid-template-columns:repeat(3,minmax(0,1fr))}.bottom-grid{grid-template-columns:1fr}#hardware-points{grid-template-columns:repeat(2,minmax(0,1fr))}}
@media(max-width:580px){main{padding:22px 14px 30px}header{align-items:flex-start;flex-direction:column;gap:16px}.connection{text-align:left;width:100%;display:flex;align-items:center;gap:12px}.connection p{font-size:10px;margin:0}.brand-mark{width:44px;height:44px;border-radius:13px}.eyebrow{font-size:9px}section{padding:18px 14px;border-radius:17px}.section-head{gap:12px}h2{font-size:18px}.room-grid{grid-template-columns:1fr 1fr}.room-grid .card:first-child{grid-column:1/-1}.room-grid .card:first-child strong{font-size:52px}.room-grid .card strong{font-size:32px}.card{padding:14px 12px}.card strong{font-size:27px}.card>small:first-child{font-size:11px}.value-note{font-size:10px}.series-grid{grid-template-columns:repeat(2,minmax(0,1fr))}.series-option{font-size:10px;padding:9px 8px;gap:7px}.series-option .series-unit{display:none}#checks-list{grid-template-columns:1fr}.health{padding:14px}.health strong{font-size:12px}.health summary::after{font-size:10px}.period-control{width:100%;justify-content:space-between}.period-control select{flex:1;max-width:240px}canvas{height:270px}#hardware-points .card strong{font-size:22px}}
@media(prefers-reduced-motion:no-preference){button,.button-link,.series-option{transition:background .18s,border-color .18s,filter .18s}}
.sd-diagnostics{margin-top:20px;padding-top:18px;border-top:1px solid var(--line)}#probe-results{padding-left:18px;font-size:11px;color:var(--muted);line-height:1.7}#probe-results li{margin-top:6px}
details>summary{list-style:none;display:flex;align-items:center;gap:12px;padding:8px 0;font-size:16px}details>summary::-webkit-details-marker{display:none}details>summary::before,#series-picker>summary::before{content:'›';display:inline-block;font-size:24px;line-height:1;transform:rotate(0deg)}details[open]>summary::before,#series-picker[open]>summary::before{content:'›';transform:rotate(90deg)}details[open]>summary{margin-bottom:16px}.health summary::after{content:none!important}section:has(>details:not([open])){padding-block:14px}.section-head:empty{display:none}.category-count{margin-left:auto;color:var(--muted);font-size:12px}.code-tools{margin:14px 0;display:flex;gap:10px;flex-wrap:wrap}.code-tools input{width:min(100%,28em)}dialog{background:var(--panel);color:var(--text);border:1px solid var(--line);border-radius:18px;max-width:min(800px,94vw);max-height:85vh;overflow:auto}dialog::backdrop{background:#0009}td,th{text-align:left;padding:10px;border-bottom:1px solid var(--line)}td button{background:transparent;color:var(--mint);padding:0;min-height:24px}.series-category{margin-top:14px}.category-count{font-weight:400}.series-category summary{font-size:13px}
input[type=datetime-local]{width:19em;max-width:100%}[hidden]{display:none!important}.health summary{justify-content:flex-start}.health summary>div{flex:1}
.factory-difference td:nth-child(3){color:var(--mint);font-weight:700}.current-option{color:var(--mint);font-weight:700}.code-tools input[type=checkbox]{width:16px}progress{width:100%;accent-color:var(--mint)}#code-detail p{line-height:1.65}#code-body td{font-size:12px;vertical-align:top}#code-body td:nth-child(2){min-width:170px}
.control-dirty{border-color:var(--mint)}#control-fields input[type=number]{width:100%;margin-block:8px}#control-fields .code-tools{gap:8px}#control-panel input[type=checkbox]{width:16px}#control-panel button:disabled{cursor:not-allowed}
#control-fields .control-observed,#control-fields label{display:block;margin-top:8px}#control-fields label{white-space:nowrap}#control-fields .control-current{font-size:28px;min-height:40px;margin:8px 0}#control-fields .value-note{display:none}
#expert-panel input[type=checkbox]{width:16px}#expert-value{margin-top:8px}#expert-options{line-height:1.8}#expert-panel button:disabled{cursor:not-allowed}#expert-card{max-width:700px}

/* Shared layout contract: focus changes paint only, never dimensions. */
body{font-size:16px}main,section,.card,details,form,label,.code-tools>*{min-width:0}
section{overflow-wrap:anywhere}label,small,.section-info,.section-caption,.code-tools,.format-status{font-size:14px}
input,select,button{min-height:44px;max-width:100%;min-width:0}input[type=checkbox]{min-height:0;width:18px;height:18px;padding:0;flex:none;vertical-align:middle}
input:not([type=checkbox]),select{font-size:16px}input[type=password],input[type=text],input[type=search]{width:100%}
button{font-size:14px;white-space:normal;overflow-wrap:anywhere;flex-shrink:1}button:disabled{cursor:not-allowed}
input:focus,select:focus{outline:2px solid var(--mint);outline-offset:2px}input,select{scroll-margin:30px}
.form-stack,.form-stack label{display:grid;gap:12px}.form-stack{align-items:stretch}.form-stack label:has([type=checkbox]){display:flex;align-items:center}
.actions,.auth-actions{display:flex;gap:12px;flex-wrap:wrap;align-items:center}.auth-actions{justify-content:flex-end}.auth-actions span{font-size:14px}
header{flex-wrap:wrap}.auth-actions{flex-basis:100%}dialog{width:min(680px,calc(100vw - 24px));padding:24px;max-height:calc(100dvh - 32px)}
#control-fields{grid-template-columns:repeat(auto-fit,minmax(min(100%,260px),1fr));align-items:stretch}#control-fields label{white-space:normal;display:grid;gap:8px}#control-fields .control-current{font-size:28px;line-height:1.4;min-height:40px}#control-fields input[type=number]{margin:0;width:100%}.control-group{grid-column:1/-1;margin-top:16px;border-bottom:1px solid var(--line);padding-bottom:8px}
#expert-card{max-width:560px}#expert-card label{display:grid;gap:8px}#expert-card input{width:100%}#calibration>div{display:grid;gap:12px;margin-top:20px}#calibration label{display:grid;gap:8px}
.code-tools label{display:flex;align-items:center;gap:8px;flex-wrap:wrap}.code-tools input[type=search]{flex:1 1 240px}.code-tools select{flex:1 1 180px}
details>summary{flex-wrap:wrap;overflow-wrap:anywhere}details>summary::before{flex:none}.category-count{margin-left:0;flex:1 1 160px;text-align:right}#chart-tip{max-width:min(320px,100%);overflow-wrap:anywhere}
@media(max-width:580px){.auth-actions{justify-content:flex-start}.connection{flex-wrap:wrap}.grid:not(.room-grid),#hardware-points{grid-template-columns:1fr}.period-control{flex-wrap:wrap}dialog{padding:18px}.code-tools>*{max-width:100%}.category-count{text-align:left}section{padding:18px 14px}.card strong{white-space:normal}.card .unit{white-space:nowrap}}
.week-day{display:grid;grid-template-columns:110px minmax(0,1fr);gap:12px;padding:14px 0;border-bottom:1px solid var(--line)}.week-day button{background:var(--card);color:var(--text)}.day-track{position:relative;height:26px;background:repeating-linear-gradient(to right,#2b404a 0 1px,transparent 1px 25%);border:1px solid var(--line);border-radius:6px}.day-block{position:absolute;inset-block:3px;background:var(--plan-color);border-radius:3px}.day-scale{display:flex;justify-content:space-between;font-size:12px;color:var(--muted)}.day-times{font-size:14px;color:var(--muted)}.day-dirty{color:var(--amber)}#plan-week{--plan-color:var(--amber);margin-top:20px}#plan-editor{margin-top:20px;display:grid;gap:14px}.phase-row{display:flex;gap:12px;flex-wrap:wrap;align-items:end}.phase-row label{display:grid;gap:8px;flex:1 1 130px}.phase-row input{width:100%}@media(max-width:580px){.week-day{grid-template-columns:1fr}.week-day button{justify-self:start}}
.period-totals .daily-mean:not([hidden]){display:block;color:var(--mint);font-size:15px;line-height:1.5;font-weight:650;font-variant-numeric:tabular-nums;margin:8px 0 5px}
.period-totals .daily-mean.partial{color:var(--muted)}

.analysis{container-type:inline-size}
.analysis h3{margin:1.55rem 0 .75rem}.analysis h3 small,.analysis .an-sub{color:var(--muted);font-weight:400}
.an-cards{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(100%,165px),1fr));gap:10px}
.an-cards article{padding:14px;background:var(--card);border:1px solid var(--line);border-radius:14px;min-width:0}
.an-cards small,.an-cards b{display:block}.an-cards b{font-size:clamp(1.15rem,4cqw,1.55rem);letter-spacing:-.03em;color:var(--mint);margin:.45rem 0;overflow-wrap:anywhere}
.analysis small,.an-legend,.an-sub{font-size:.82rem;line-height:1.45}
.analysis details{margin-top:14px;padding:12px;border:1px solid var(--line);border-radius:12px}
.analysis details p{line-height:1.55;color:var(--muted)}
.an-row{display:grid;grid-template-columns:1.2fr 1fr 1.4fr;align-items:center;gap:12px;padding:10px 0;border-bottom:1px solid var(--line);font-size:.89rem;font-variant-numeric:tabular-nums}
.an-row progress{display:block;width:100%;height:7px;accent-color:var(--mint);margin-top:5px}
.an-row.warn progress{accent-color:var(--amber)}.an-row.warn b{color:var(--amber)}
.an-legend,#analyse-track .an-sub{display:flex;justify-content:space-between;gap:10px;flex-wrap:wrap}
.an-legend{justify-content:flex-start;margin-top:8px}.an-legend span:before{content:"";display:inline-block;width:10px;height:10px;border-radius:3px;margin-right:6px;background:var(--amber)}
.an-legend span:nth-child(2):before{background:#527889}.an-legend span:last-child:before{background:var(--bg);outline:1px solid var(--line)}
#analyse-track svg{width:100%;display:block;background:var(--bg);border-radius:6px;margin-bottom:6px}
#analyse-more{margin-top:10px}
@container(max-width:540px){.an-row{grid-template-columns:1fr 1fr;gap:5px}.an-row small{grid-column:1/-1}.analysis .section-head{flex-wrap:wrap}}

.tank-top{display:grid;grid-template-columns:minmax(230px,1fr) 2fr;gap:14px}
.tank-level{background:linear-gradient(120deg,#20363b,var(--card));border:1px solid var(--line);border-radius:16px;display:flex;align-items:center;gap:18px;padding:18px}
.tank-level strong{display:block;color:var(--mint);letter-spacing:-.04em;font-size:clamp(1.7rem,5cqw,2.4rem);line-height:1.35}
.tank-track{position:relative;flex:0 0 62px;height:130px;border-radius:22px;border:2px solid #79969b;overflow:hidden;background:var(--bg)}
.tank-track:after{content:"";position:absolute;inset:0 0 0 70%;background:repeating-linear-gradient(0deg,transparent 0 calc(10% - 1px),#92aaaf 0 10%)}
#tank-fill{position:absolute;bottom:0;width:100%;background:linear-gradient(#a7ecdb,#42a392);transition:height .3s}
#tank-limit{position:absolute;border-top:2px dashed var(--amber);width:100%}
.tank-form{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(100%,190px),1fr));gap:12px;align-items:end;margin:16px 0}
.tank-form label{display:grid;gap:6px;color:var(--muted);font-size:.87rem}
.tank-form [hidden]{display:none}.tank-form select,.tank-form input{width:100%;min-width:0}
#tank-warning,#tank-feedback{color:var(--amber)}
#tank-warning{border-left:3px solid var(--amber);padding-left:12px}
.tank-heading{margin-top:20px}.tank-heading h3{margin:0}
#fuel-compare{overflow:auto}#fuel-compare table{width:100%;font-size:.87rem;font-variant-numeric:tabular-nums;border-collapse:collapse}
#fuel-compare :is(th,td){padding:9px 5px;text-align:right;white-space:nowrap;border-bottom:1px solid var(--line)}
#fuel-compare :is(th,td):first-child{text-align:left}
#tank-tables{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(100%,345px),1fr));gap:22px}
#tank-tables table{width:100%;font-variant-numeric:tabular-nums;border-collapse:collapse;font-size:.88rem}
#tank-tables th,#tank-tables td{text-align:right;border-bottom:1px solid var(--line);padding:9px 3px}
#tank-tables :is(th,td):first-child{text-align:left}
#tank-tables th{color:var(--muted);font-weight:500}
#tank-entries{max-height:300px;overflow:auto}
#tank-entries button{justify-self:end}
@container(max-width:700px){.tank-top{grid-template-columns:1fr}}

:root{--bg:#0b1118;--panel:#111c26;--card:#182632;--line:#293b49;--muted:#a6bbc9;--mint:#78e3c2}
body{background:linear-gradient(165deg,#10262c,transparent 380px),var(--bg)}
main{max-width:1180px;padding-top:22px}
header{margin-bottom:20px;gap:14px;flex-wrap:wrap}
.brand-mark{height:44px;width:44px;border-radius:14px;font-size:26px}
.brand{gap:12px}h1{font-size:clamp(21px,3vw,30px);letter-spacing:-.04em}
.eyebrow{letter-spacing:.13em;margin-bottom:3px}
section,.analysis{background:var(--panel);border:1px solid var(--line);border-radius:18px;margin-top:14px;padding:20px;box-shadow:none}
.section-head{margin-bottom:16px;flex-wrap:wrap}h2{font-size:20px;letter-spacing:-.025em}
.card,.an-cards article{background:var(--card);border-radius:14px;border:1px solid #ffffff08;padding:15px;min-width:0}
.grid,.room-grid{gap:10px}.card strong{font-size:clamp(21px,2.4vw,30px);letter-spacing:-.035em;font-variant-numeric:tabular-nums}
.health{margin:12px 0;padding:10px 15px;border-radius:13px;border-left:3px solid var(--mint)}
.health h2{font-size:13px}.health summary>div{display:flex;align-items:baseline;gap:14px;flex-wrap:wrap}
.health summary{padding:0}.health summary strong{font-size:12px}
.view{min-width:0}.tabs{display:flex;gap:4px;align-items:center;flex-wrap:wrap;margin:15px 0 10px}
.tabs button{color:var(--muted);background:transparent;box-shadow:none;border:1px solid transparent;display:flex;align-items:center;justify-content:center;gap:8px;font-size:13px;line-height:1.3;font-weight:650;padding:9px 14px;min-height:40px;width:auto;border-radius:10px}
.tabs button:hover{color:var(--text);background:var(--card)}
.tabs button[aria-pressed=true]{color:var(--mint);background:#193836;border-color:#28524a}
.tabs button:focus-visible,summary:focus-visible{outline:2px solid var(--mint);outline-offset:2px}
.tabs.pages{position:sticky;top:6px;z-index:15;display:grid;grid-template-columns:repeat(5,minmax(0,1fr));border-radius:16px;background:#101b25;border:1px solid #334553;padding:5px;box-shadow:0 6px 20px #0003}
.pages button{font-size:14px;padding:12px 4px;min-width:0}.pages button[aria-pressed=true]{background:var(--mint);color:#08251f;border-color:transparent}
.pages svg{flex:none;width:19px;height:19px;fill:none;stroke:currentColor;stroke-width:1.7;stroke-linecap:round;stroke-linejoin:round}
.toolbox{display:grid;grid-template-columns:190px minmax(0,1fr);gap:18px}
.toolbox>div{min-width:0}.tabs.tools{flex-direction:column;align-items:stretch}
.tools button{justify-content:flex-start}.tool>details>summary,.direct>summary{pointer-events:none;cursor:default;font-size:17px;font-weight:700;flex-wrap:wrap}
.tool>details>summary:before,.direct>summary:before{display:none}
#view-vergleich .direct+.direct,#fuel-form{margin-top:20px;border-top:1px solid var(--line);padding-top:18px}
#view-data .export-tools{flex-wrap:wrap}#view-data .sd-diagnostics{margin-top:20px}
#view-history .period-totals{gap:10px}
@media(max-width:740px){
 main{padding:14px 10px 32px}header{display:grid;grid-template-columns:minmax(0,1fr) auto;gap:10px}
 .connection{grid-row:2;grid-column:1/-1;text-align:left;display:flex;align-items:center;flex-wrap:wrap;gap:8px}
 .connection p{margin:0}.auth-actions{max-width:132px;justify-content:flex-end;gap:5px}.auth-actions button{font-size:11px;padding:7px}
 .brand-mark{display:none}.brand h1{font-size:19px}.eyebrow{font-size:9px}
 .tabs.pages{gap:2px;padding:3px;top:3px;border-radius:13px;margin:10px 0}
 .pages button{flex-direction:column;gap:5px;font-size:clamp(10px,2.8vw,12px);padding:8px 0;letter-spacing:-.01em}
 .tabs:not(.pages) button{padding:8px 10px;font-size:12px}
 .toolbox{display:block}.tabs.tools{display:grid;grid-template-columns:repeat(2,minmax(0,1fr))}
 .health summary>div{gap:2px 9px}.health h2{display:none}.health summary:after{font-size:11px}
 section,.analysis{padding:14px 12px;border-radius:14px}
 .grid .card{padding:12px 10px}.card small{overflow-wrap:anywhere}.card strong{font-size:20px}
 .section-head{gap:10px}.tank-form label{min-width:0}#fuel-form button{white-space:normal}
}
body{background-repeat:no-repeat;min-height:100vh}
header .auth-actions{flex-basis:auto;gap:8px}header .auth-actions span{font-size:12px}
#view-werte .card>small:first-child{min-height:0}
#view-werte .card strong{margin:4px 0;white-space:nowrap;font-size:clamp(20px,2.2vw,28px)}
#view-werte .card{padding:12px 14px}
#view-werte .section-head{margin-bottom:10px}
#view-werte .section-info{margin-top:7px;font-size:12px}
#view-werte section{padding:16px}
#view-werte .eyebrow{display:none}
#view-werte .room-grid .card strong{font-size:clamp(20px,2.5vw,30px)}
#view-werte #oil-basis{line-height:1.35;display:block;margin-top:3px}
@media(min-width:950px){
 header{display:grid;grid-template-columns:1fr minmax(210px,340px) auto;margin-bottom:12px}
 header .auth-actions{max-width:310px}
 .tabs.live{margin:10px 0}
 .health{margin:10px 0}
}
@media(max-width:580px){
 #view-werte .grid{grid-template-columns:repeat(2,minmax(0,1fr))}
 #view-werte .card{padding:10px 8px}#view-werte section{padding:12px 9px}
 #view-werte .room-grid .card:first-child{grid-column:1/-1}
 #view-werte .grid .card strong{font-size:clamp(16px,4.6vw,22px)}
 #view-werte .grid .card small{font-size:11px}
 header .auth-actions{max-width:105px}header .auth-actions span{display:none}
 .health summary{font-size:11px}
}
#opt-cards{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(100%,310px),1fr));gap:14px;margin:18px 0}
.opt-card{--signal:var(--muted);background:var(--card);border-radius:14px;padding:17px;border-top:3px solid var(--signal);display:flex;flex-direction:column;gap:9px}
.opt-1{--signal:var(--mint)}.opt-2{--signal:var(--amber)}.opt-3{--signal:var(--red)}
.opt-card small{color:var(--signal);font-weight:750}.opt-card h3{margin:0;font-size:18px}
.opt-card p,#view-optimierung details p{font-size:14px;line-height:1.55;margin:0 0 6px}
.opt-card span{margin-top:auto;color:var(--muted);font-size:12px}
#view-optimierung details p{color:var(--muted);max-width:85ch}
.chip-card{display:flex;align-items:center;gap:12px 26px;flex-wrap:wrap;margin:12px 0}
.chip-card>div:last-child{flex:1 1 270px}.chip-card small{color:var(--muted)}
#chip-now{color:var(--mint);white-space:nowrap;font-variant-numeric:tabular-nums;margin:4px 0}
#chip-range{font-size:14px;font-weight:600}
</style>
<main>
<header><div class="brand"><div class="brand-mark" aria-hidden="true">♨</div><div><p class="eyebrow">Vitotronic · KW2</p><h1>Heizungsmonitor</h1></div></div><div class="connection"><span class="badge offline" id="connection-badge">VERBINDE …</span><p id="status" role="status">Verbinde mit dem ESP32 …</p></div><div class="auth-actions"><button type="button" id="auth-open">Anmelden</button><span id="auth-status" role="status">Nur lesen</span><button type="button" id="auth-change" hidden>Passwort ändern</button><button type="button" id="auth-logout" hidden>Abmelden</button></div></header><nav class="tabs pages" aria-label="Hauptmenü"><button type="button" data-tab="home" aria-controls="view-home" aria-pressed="true"><svg aria-hidden="true" viewBox="0 0 24 24"><path d="M3 3h7v7H3z M14 3h7v7h-7z M3 14h7v7H3z M14 14h7v7h-7z"/></svg>Übersicht</button><button type="button" data-tab="history" aria-controls="view-history" aria-pressed="false"><svg aria-hidden="true" viewBox="0 0 24 24"><path d="M3 3v18h18 M6 16l5-6 4 3 6-8"/></svg>Verlauf</button><button type="button" data-tab="tank" aria-controls="view-tank" aria-pressed="false"><svg aria-hidden="true" viewBox="0 0 24 24"><path d="M12 2C10 6 5 10 5 15a7 7 0 0 0 14 0c0-5-5-9-7-13Z M9 15q0 3 3 3"/></svg>Tank</button><button type="button" data-tab="data" aria-controls="view-data" aria-pressed="false"><svg aria-hidden="true" viewBox="0 0 24 24"><path d="M4 3h16v6H4z M4 9v12h16V9 M9 13h6"/></svg>Speicher</button><button type="button" data-tab="system" aria-controls="view-system" aria-pressed="false"><svg aria-hidden="true" viewBox="0 0 24 24"><path d="M3 6h5m4 0h9M3 18h10m4 0h4M10 4v4m5 8v4M3 12h12m4 0h2M17 10v4"/></svg>System</button></nav><div id="logging-alert" role="alert" hidden style="margin-top:16px;border:1px solid var(--red);border-radius:14px;padding:14px;color:var(--red);background:var(--panel)"></div><section class="health"><details id="health-details"><summary><div><h2>Starttest &amp; Gerätestatus</h2><strong id="checks-summary" class="check-pending" role="alert">Starttest wird abgefragt …</strong></div></summary><ul id="checks-list"></ul><p id="checks-updated" class="muted"></p></details></section><div id="view-home" class="view">
<nav class="tabs live" aria-label="Übersicht"><button type="button" data-tab="werte" aria-controls="view-werte" aria-pressed="true">Live-Werte</button><button type="button" data-tab="punkte" aria-controls="view-punkte" aria-pressed="false">Alle Messwerte</button></nav><div id="view-werte" class="view">
<section><div class="section-head"><div><p class="eyebrow">Anlage &amp; Fühler</p><h2>Heizung</h2></div><span class="badge">LIVE · HARDWARE</span></div><div class="grid">
<div class="card"><small>Vorlauftemperatur</small><strong class="flow" id="flow">—</strong></div>
<div class="card"><small>Warmwasser Zirkulationsrücklauf</small><strong class="ret" id="returnTemp">—</strong></div>
<div class="card"><small>Heizung Rücklauf</small><strong id="probe2">—</strong></div>
<div class="card"><small>Außentemperatur</small><strong class="out" id="outside">—</strong></div>
<div class="card"><small>Brennerfreigabe</small><strong id="burner">—</strong></div>
<div class="card"><small>Brennerstarts gesamt</small><strong id="starts">—</strong></div>
<div class="card"><small>Brennerstunden gesamt</small><strong id="runtime">—</strong></div>
<div class="card"><small>Öl geschätzt seit Erfassungsbeginn</small><strong id="oil">—</strong><small id="oil-basis" class="section-info">SD-Grundlage wird ermittelt …</small></div>
</div><p id="hardware-status" class="section-info" role="status">Optolink und Temperaturfühler werden geprüft …</p></section><section><div class="section-head"><div><p class="eyebrow">Dein Raum</p><h2>Raumklima</h2></div><span class="badge">GOVEE H5179 · LIVE</span></div><div class="grid room-grid">
<div class="card"><small>Raumtemperatur</small><strong id="room-temp" class="is-empty">—</strong></div>
<div class="card"><small>Luftfeuchtigkeit</small><strong id="room-humidity" class="is-empty">—</strong></div>
<div class="card"><small>Batteriestand</small><strong id="room-battery" class="is-empty">—</strong></div>
</div><p class="section-info" id="room-status" role="status">Warte auf Bluetooth-Daten …</p></section>
</div><div id="view-punkte" class="view" hidden>
<section class="tool"><details id="hardware-details"><summary>Alle Hardware-Datenpunkte <span class="muted">· Optolink &amp; DS18B20</span></summary><p class="section-caption">Aktuelle Werte, Adressen und Empfangsstatus deiner Anlage.</p><div id="hardware-points" class="grid"></div></details></section>
</div>
</div><div id="view-history" class="view" hidden>
<nav class="tabs plot" aria-label="Verlauf"><button type="button" data-tab="kurven" aria-controls="view-kurven" aria-pressed="true">Kurven</button><button type="button" data-tab="auswertung" aria-controls="view-auswertung" aria-pressed="false">Analyse</button><button type="button" data-tab="optimierung" aria-controls="view-optimierung" aria-pressed="false">Optimierung</button></nav><section class="chart-panel"><div class="section-head"><div><p class="eyebrow">Messwerte verstehen</p><h2>Verlauf &amp; Vergleich</h2></div><div class="period-control"><label for="period-select">Zeitraum</label><select id="period-select"><option value="900">15 Minuten</option><option value="1800">30 Minuten</option><option value="3600">1 Stunde</option><option value="7200">2 Stunden</option><option value="10800">3 Stunden</option><option value="21600">6 Stunden</option><option value="36000">10 Stunden</option><option value="43200">12 Stunden</option><option value="86400" selected>24 Stunden</option><option value="172800">48 Stunden</option><option value="259200">3 Tage</option><option value="604800">7 Tage</option><option value="1209600">14 Tage</option><option value="2592000">30 Tage</option><option value="7776000">90 Tage</option><option value="15552000">180 Tage</option><option value="31536000">365 Tage</option><option value="all">Gesamter verfügbarer Zeitraum</option><option value="custom">Benutzerdefiniert</option></select></div></div>
<div class="grid period-totals" style="grid-template-columns:repeat(auto-fit,minmax(180px,1fr))"><div class="card"><small>Brennerstarts im Zeitraum</small><strong id="period-starts">—</strong><div class="daily-mean" id="period-starts-daily" hidden></div><small id="period-starts-note"></small></div><div class="card"><small>Brennerstunden im Zeitraum</small><strong id="period-hours">—</strong><div class="daily-mean" id="period-hours-daily" hidden></div><small id="period-hours-note"></small></div><div class="card"><small>Ölverbrauch im Zeitraum · Regelung</small><strong id="period-oil">—</strong><div class="daily-mean" id="period-oil-daily" hidden></div><small id="period-oil-note"></small></div></div>
<div id="chart-custom" class="export-tools" hidden><label>Von (Berlin) <input type="datetime-local" id="chart-from"></label><label>Bis (Berlin) <input type="datetime-local" id="chart-until"></label><label>Doppelte Herbststunde <select id="chart-fold"><option value="earlier">Früheres Vorkommen</option><option value="later">Späteres Vorkommen</option></select></label><button id="chart-apply">Zeitraum anzeigen</button></div><div class="export-tools"><label for="archive-date">Einzelnen Tag anzeigen (Berlin)</label><input type="date" id="archive-date"><button type="button" id="archive-live" hidden>Zur Live-Ansicht</button></div><p id="chart-range" class="section-info" role="status"></p><p class="section-info" id="archive-status" role="status"></p><div id="view-kurven" class="view">
<p class="section-info">Gespeicherte Messwerte sind auch ohne Verbindung zur Heizung abrufbar. Wähle dafür einen aufgezeichneten Tag oder einen passenden Zeitraum.</p>
<div class="chart-tools"><details id="series-picker"><summary>Kurven auswählen <span id="series-count"></span></summary><div id="series"><div id="series-live"></div></div></details></div>
<div style="overflow-x:auto"><div id="chart-wrap"><canvas id="chart" tabindex="0" aria-label="Messpunkt wählen per Maus, Tippen oder Pfeiltasten"></canvas><div id="chart-guide" hidden></div><div id="chart-tip" role="status" hidden></div><div id="chart-empty" class="empty-chart" hidden><div><b>Noch keine Kurve zu sehen</b><p>Wähle eine Kurve aus. Sobald echte Messpunkte vorliegen, erscheinen sie hier.</p></div></div></div></div><ul id="chart-legend"></ul><small id="chartHint"></small><p id="room-storage" class="muted"></p>
</div></section><div id="view-auswertung" class="view" hidden>
<section id="analysis" class="analysis">
<div class="section-head"><div><p class="eyebrow">SD-Archiv · Auswertung im Browser</p><h2>Heizungsanalyse</h2></div><button type="button" id="analyse-run">Zeitraum analysieren</button></div>
<p class="section-info" id="analyse-note" role="status">Verwendet den Zeitraum aus „Verlauf &amp; Vergleich“, unabhängig von der Kurvenauswahl.</p>
<div id="analyse-result" hidden>
<div class="an-cards" id="analyse-cards"></div>
<h3>Brennertakte <small>· Freigabesignal</small></h3>
<div id="analyse-track"></div>
<div class="an-legend"><span>Freigabe an</span><span>Aus</span><span>Keine Daten</span></div>
<p class="section-info" id="analyse-cycles"></p>
<details><summary>Einzelne vollständige Phasen</summary><div id="analyse-list"></div><button type="button" id="analyse-more">Weitere Phasen</button></details>
<h3>Temperaturen &amp; Spreizung</h3><div class="an-cards" id="analyse-temps"></div>
<h3>Datenqualität</h3><div id="analyse-quality"></div>
<details><summary>Wie werden diese Werte berechnet?</summary>
<p>Starts, Betriebsstunden und Ölverbrauch stammen aus den Zählern der Regelung. Für Tageswerte rechnen wir vollständige Zeiträume auf 24 Stunden um. Bei Zählerabfall, unplausiblen Werten oder fehlender Randabdeckung bleiben die betroffenen Kennzahlen leer.</p>
<p>Die Freigabe ist kein Flammennachweis. Angezeigt werden die beobachteten Schaltzeitpunkte bei etwa 30 Sekunden Abtastabstand. Nur Phasen zwischen zwei Wechseln zählen für die Mittelwerte. Ein Abstand über zwei Minuten trennt die Aufzeichnung.</p>
<p>Temperaturen sind Mittel aller gespeicherten Messpunkte. Für die Spreizung vergleichen wir die Stundenmittel von Vorlauf 17B und Heizungsrücklauf (GPIO27) in gemeinsam erfassten Zeitfenstern. Das Ergebnis umfasst auch Pumpenstillstand.</p>
<p>Die Abdeckung schätzt die Messpunktzahl relativ zum vorgesehenen Intervall je Stunde, maximal 100 %. Sie umfasst auch fehlende Tage. Der größte Abstand bezieht die Ränder der Auswahl mit ein. Fehlende Messwerte werden nicht ergänzt.</p></details>
</div></section>
</div>
</div><div id="view-optimierung" class="view" hidden>
<section class="analysis">
<div class="section-head"><div><p class="eyebrow">Verlauf · Nur Auswertung</p><h2>Optimierung</h2></div><button id="opt-run" type="button">Empfehlungen berechnen</button></div>
<p id="opt-note" role="status" class="section-info">Oben den Zeitraum wählen. Für den Witterungsvergleich möglichst 30 Tage mit vollständigen Messwerten verwenden.</p>
<div id="opt-results" hidden><div id="opt-cards"></div></div>
<details><summary>So entstehen die Empfehlungen</summary>
<p>Die Ampel priorisiert Beobachtungen. Grün bedeutet unauffällig im gewählten Zeitraum, Gelb prüfen, Rot vorrangig prüfen, Grau zu wenig Daten. Verlässlichkeit beschreibt die Messbasis, keine sichere Ursache. Alle Grenzen sind Vergleichsregeln dieser Ansicht. Die Heizung wird nicht verändert.</p>
<p>Als kurz zählen vollständig beobachtete Brennerfreigaben unter 5 Minuten. Ab 25 % wird Gelb, ab 50 % Rot angezeigt. Bei der Ladepumpe zählen beobachtete Starts im Abstand unter einer Stunde. Zapfungen und Zirkulation können den Bedarf erklären.</p>
<p>Die Heizkurve wird zwischen 08 und 20 Uhr anhand von M2-Pumpenbetrieb, Raumsoll, Raumtemperatur und Vorlauf 17B verglichen. Die kältere und die mildere Hälfte sollen sich im Mittel um mindestens 3 K unterscheiden. Der Raumfühler muss für M2 repräsentativ sein. Das Zeitfenster 22 bis 06 Uhr vergleicht das erste und letzte Stundenmittel in Berliner Zeit. Es belegt keine aktive Nachtabsenkung.</p>
<p>Für jeden vollständigen UTC-Tag bilden wir den Mittelwert der stündlichen positiven Differenzen zu 16 °C. Frühe und späte Tage im gewählten Zeitraum werden bei mindestens 3 K Heizbedarf und höchstens 10 % Unterschied einmalig gepaart. Das reduziert den Wettereinfluss. Warmwasser, Sonne, Wind und Nutzung bleiben Einflussgrößen. Für die Schätzung gelten mindestens fünf Paare mit einem Mehrverbrauch von mindestens 10 % im Mittel und konsistenter Richtung bei mindestens 80 % der Paare. Nur die verglichenen späteren Tage werden summiert. Keine Hochrechnung aufs Jahr.</p>
</details></section></div>
<div id="view-tank" class="view" hidden>
<section class="analysis" id="tank-panel">
<div class="section-head"><div><p class="eyebrow">Ölvorrat · Schwimmeranzeige</p><h2>Tank &amp; Heizkosten</h2></div><button id="tank-refresh" type="button">Aktualisieren</button></div><nav class="tabs fuel" aria-label="Tankansicht"><button type="button" data-tab="vorrat" aria-controls="view-vorrat" aria-pressed="true">Prognose</button><button type="button" data-tab="buch" aria-controls="view-buch" aria-pressed="false">Tankbuch</button><button type="button" data-tab="vergleich" aria-controls="view-vergleich" aria-pressed="false">Vergleich</button></nav><div id="view-vorrat" class="view">
<div class="tank-top"><div class="tank-level"><div class="tank-track" aria-hidden="true"><div id="tank-fill"></div><i id="tank-limit"></i></div><div><small id="tank-caption">Nutzbarer Vorrat</small><strong id="tank-litres">—</strong><span id="tank-percent"></span></div></div>
<div class="an-cards" id="tank-stats"></div></div>
<p class="section-info" id="tank-note" role="status">Tankbuch wird von der SD-Karte geladen …</p>
<p id="tank-warning" role="alert" hidden></p><form class="tank-form" id="fuel-form">
<label>Berechnung für Tank &amp; Kosten<select id="fuel-source"><option value="meter">Ölzähler der Regelung</option><option value="hours">Brennerstunden × Durchsatz</option></select></label>
<label>Vergleichswert (l/h)<input type="number" id="fuel-rate" min="0.01" max="100" step="0.01" value="2.20" required></label>
<button id="fuel-save" disabled>Als Tankgrundlage speichern</button>
</form>
<p class="section-info" id="fuel-status" role="status"></p><p id="fuel-feedback" role="status"></p><div class="section-head tank-heading"><h3>Verbrauch &amp; Prognose</h3><button type="button" id="tank-season">Temperatur &amp; Saison einbeziehen</button></div><div id="tank-tables"></div><p class="section-info" id="tank-model"></p>
<details><summary>Grundlage der Schätzung</summary><p>Die Berechnung nutzt den ausgewählten Zähler und bei Brennerstunden den angegebenen Durchsatz. Sie ist keine automatische Füllstandsmessung. Abweichungen kannst du mit einer neuen Ablesung korrigieren. Ohne belastbare Zählerdaten bleibt die letzte Ablesung als solche sichtbar.</p>
<p>Heizkosten sind reine Ölkosten zum angezeigten Rechenpreis. Ohne eigenen Rechenpreis gilt der mengengewichtete Durchschnitt der Lieferungen mit bekanntem Gesamtpreis. Strom und Wartung sind nicht enthalten. Die Lieferkosten stehen separat im Tankbuch. Die Warnschwelle bezieht sich auf den nutzbaren Vorrat.</p>
<p>Die Standardprognose schreibt die letzten 30 oder 7 Tage fort. Bei kürzerer Historie werden mindestens 48 Stunden benötigt. Die Spanne vergleicht Verbrauchsszenarien und ist kein garantierter Liefertermin. Das optionale Saisonmodell verwendet ausschließlich vor Ort gemessene Temperaturen und Verbräuche.</p></details>
</div><div id="view-buch" class="view" hidden>
<details class="direct" id="tank-edit"><summary>Tankbuch · Ablesung, Lieferung und Einstellungen</summary>
<form id="tank-form" class="tank-form">
<label>Eintrag<select id="tank-kind"><option value="2">Schwimmer ablesen</option><option value="5">Bestand in Litern</option><option value="3">Lieferung</option><option value="1">Tankgröße &amp; Warnschwelle</option><option value="6">Rechenpreis ändern</option></select></label>
<label>Zeitpunkt · Berlin<input type="datetime-local" required id="tank-time"></label>
<label><span id="tank-a-label">Füllstand in %</span><input type="number" id="tank-a" step="0.01" min="0" max="100" required></label>
<label id="tank-b-wrap" hidden><span id="tank-b-label"></span><input type="number" id="tank-b"></label>
<label id="tank-c-wrap" hidden>Warnschwelle in %<input type="number" id="tank-c" step="0.01" min="0" max="100"></label>
<button id="tank-save" disabled>Auf SD speichern</button></form>
<p class="section-info" id="tank-help"></p><p id="tank-feedback" role="status"></p>
<div id="tank-entries"></div>
<p class="section-info">Ablesungen korrigieren den Bestand ab dem gewählten Zeitpunkt. Stornos bleiben in der Historie. Die Schwimmeranzeige bezieht sich auf das Nutzvolumen. 0 % entspricht 0 nutzbaren Litern. Der nicht nutzbare Rest hat keinen Rechenwert. Die Prozentumrechnung setzt eine lineare Volumenskala voraus.</p>
</details>
</div><div id="view-vergleich" class="view" hidden>
<details class="direct"><summary>Ölzähler und Brennerstunden vergleichen</summary><div id="fuel-compare"></div>
<p class="section-info">Die Differenz ist die Schätzung aus Laufzeit minus Ölzähler. Beide Werte können berechnet sein. Eine unabhängige Messung des Durchflusses liegt hier nicht vor.</p></details><details class="direct"><summary>Schwimmer mit Ölzähler vergleichen</summary>
<p>Grobe Ablesungen seit Zählerstand 0. Für den Vergleich beide Zeigerstände und alle Lieferungen im selben Zeitraum eintragen. Nur zum Rechnen, ohne Änderung am Tankbuch.</p>
<div class="tank-form"><label>Bei Zählerstart (%)<input type="number" id="tank-start-pct" value="30" min="0" max="100" step="0.1"></label>
<label>Zum Vergleich (%)<input type="number" id="tank-end-pct" value="23" min="0" max="100" step="0.1"></label>
<label>Nachgefüllt (l)<input type="number" id="tank-extra" value="0" min="0" step="0.1"></label>
<label>Ölzähler (l)<input type="number" id="tank-counter" placeholder="Stand eintragen" min="0" step="any"></label></div>
<p id="tank-check" role="status"></p><small id="tank-stamp"></small></details>
</div></section>
</div><div id="view-data" class="view" hidden>
<section><div class="section-head"><div><p class="eyebrow">Deine Daten</p><h2>Speicher &amp; Export</h2></div></div><p id="sd-status" class="storage-status">SD-Status wird geprüft …</p><div class="export-tools"><label for="export-date">CSV herunterladen · UTC-Tag</label><input type="date" id="export-date"><a id="export-link" class="button-link" hidden>Herunterladen ↓</a></div><span id="csv-progress" role="status"></span><details id="io-panel"><summary>SD-Leistung und Warteschlange</summary><p id="io-last"></p><p id="io-info"></p><button id="io-refresh" type="button">Aktualisieren</button></details>
<h3>Archiv exportieren</h3><div class="export-tools"><label>Format <select id="io-format"><option value="json">JSON mit Einstellungen</option><option value="csv">CSV Messwerte</option></select></label><label>Quelle <select id="io-source"><option value="">Alle</option><option>optolink</option><option>govee</option><option>ds18b20</option><option>calibration</option><option>calibration_event</option><option>system</option><option>monitor</option><option>control_sim</option><option>control_sim_before</option></select></label></div><div class="export-tools"><label for="json-period">Zeitraum</label><select id="json-period"><option value="1">Letzte 24 Stunden</option><option value="7">Letzte 7 Tage</option><option value="30">Letzte 30 Tage</option><option value="365">Letzte 365 Tage</option><option value="90">90 Tage</option><option value="180">180 Tage</option><option value="all">Gesamtes Archiv</option><option value="previous">Voriges Kalenderjahr (UTC)</option><option value="custom">Datum von/bis (UTC)</option></select><span id="json-dates" hidden><label>Von <input type="date" id="json-from"></label> <label>Bis einschließlich <input type="date" id="json-through"></label></span><button type="button" id="json-download">Export starten</button><button type="button" id="json-stop" hidden>Abbrechen</button></div><p id="json-status" class="section-info" role="status">Messwerte, Codierstände und beobachtete Einstellungsänderungen</p><div class="sd-diagnostics"><button type="button" id="probe-sd">SD-Karte prüfen</button><p id="probe-status" class="section-info" role="status">Prüft Kartenkennung und vorhandene Sektoren ohne Formatierung.</p><ul id="probe-results"></ul></div></section>
</div><div id="view-system" class="view" hidden>
<div class="toolbox"><nav class="tabs tools" aria-label="Einstellungen"><button type="button" data-tab="diagnose" aria-controls="view-diagnose" aria-pressed="true">Diagnose</button><button type="button" data-tab="update" aria-controls="view-update" aria-pressed="false">WLAN-Update</button><button type="button" data-tab="oel" aria-controls="view-oel" aria-pressed="false">Öl-Schätzung</button><button type="button" data-tab="zeiten" aria-controls="view-zeiten" aria-pressed="false">Zeitprogramme</button><button type="button" data-tab="steuerung" aria-controls="view-steuerung" aria-pressed="false">Steuerung</button><button type="button" data-tab="codes" aria-controls="view-codes" aria-pressed="false">Codierung 2</button><button type="button" data-tab="experte" aria-controls="view-experte" aria-pressed="false">Entwürfe</button><button type="button" data-tab="wartung" aria-controls="view-wartung" aria-pressed="false">Wartung</button></nav><div><div id="view-diagnose" class="view" hidden>
<section class="tool"><details id="service-panel"><summary>Systemdiagnose und Fühlerkalibrierung</summary>
<div class="card chip-card">
<div><small>ESP32 · Chiptemperatur</small><strong id="chip-now">—</strong><small id="chip-state">Warte auf Daten …</small></div>
<div><b id="chip-range">Minimum und Maximum seit Start</b><p class="section-info">Interner Richtwert · Messung alle 5 Sekunden. Die Chiptemperatur hängt auch von WLAN und Rechenlast ab und ist keine Raumtemperatur.</p></div>
</div>
<p id="system-health" class="section-info"></p><a id="boot-export" hidden>Messungen vor der Uhrzeitsynchronisation herunterladen</a><div id="system-writes"></div><div id="calibration"></div><p id="service-result" role="status"></p><ul id="system-events"></ul></details></section>
</div><div id="view-update" class="view" hidden>
<section class="tool"><details id="ota-panel"><summary>Firmware über WLAN aktualisieren</summary>
<p id="ota-state" class="section-info" role="status">Status beim Öffnen prüfen</p>
<p>Wähle die auf deinem Windows-PC signierte .hmota-Datei. Beim Neustart pausiert die Aufzeichnung kurz. Lass diese Seite geöffnet und den ESP am Strom.</p>
<div class="actions"><input id="ota-file" type="file" accept=".hmota" aria-label="Signierte Firmware"><button type="button" id="ota-install">Update installieren</button></div>
<progress id="ota-progress" style="width:100%;accent-color:var(--mint)" max="100" value="0" hidden></progress>
</details></section>
</div><div id="view-oel" class="view" hidden>
<section><div class="section-head"><div><p class="eyebrow">Konfiguration</p><h2>Öl-Schätzung</h2></div></div><form id="settings"><label for="rate">Durchsatz bei laufendem Brenner (l/h)</label><input id="rate" type="number" min="0.01" max="100" step="0.01" required value="2.20"><button>Speichern</button><button type="button" id="tank-rate">2,2 l/h eintragen</button></form><p id="saved" class="muted" role="status">Geschätzter Verbrauch aus Brennerlaufzeit und eingestelltem Durchsatz.</p><small>Aufgezeichnete Brennerlaufzeit × Durchsatz. Der Verbrauch ist eine Schätzung. Ein geänderter Durchsatz berechnet den erfassten Zeitraum neu.</small></section>
</div><div id="view-zeiten" class="view" hidden>
<section class="tool"><details id="schedule-panel"><summary>Zeitprogramme <span class="category-count">Gerätewerte & lokale Entwürfe</span></summary><p>Vier Zeitphasen je Tag, in 10-Minuten-Schritten. Zeiten gelten nach der Uhr der Vitotronic. Über Mitternacht laufende Phasen auf zwei Tage aufteilen.</p><div class="actions" role="tablist" aria-label="Zeitprogramme"><button id="plan-heating" type="button" role="tab" aria-selected="true">Heizung</button><button id="plan-water" type="button" role="tab" aria-selected="false">Warmwasser</button><button id="plan-circ" type="button" role="tab" aria-selected="false">Zirkulation</button></div><label id="plan-circuit-label">Heizkreis <select id="plan-circuit"><option value="1">M2</option></select></label><p id="plan-note" class="section-info"></p><div class="actions"><button id="plan-read" type="button">Wochenpläne neu auslesen</button><button id="plan-check" type="button">Entwürfe prüfen</button><button id="plan-discard" type="button">Änderungen verwerfen</button><button id="plan-apply" type="button" disabled title="Bestätigter Schreibtest an der Anlage fehlt">Änderungen übernehmen · gesperrt</button></div><p id="plan-status" role="status"></p><div id="plan-week"></div><div id="plan-editor" class="card" hidden></div></details></section>
</div><div id="view-steuerung" class="view" hidden>
<section class="tool"><details id="control-panel"><summary>Heizungssteuerung <span class="category-count">SIMULATION · Übertragung gesperrt</span></summary><p>Aktuelle Werte stammen aus der Regelung. Betriebsprogramm und tatsächlicher Brenner-/Pumpenstatus sind unterschiedliche Informationen. Entwürfe ändern keine Heizungseinstellung. Die Zuordnung der Heizkreise und Betriebsprogramm-Rohwerte muss vor Schreibtests bestätigt werden. Abschaltbetrieb bedeutet kein elektrisches Ausschalten. Schutzfunktionen bleiben Aufgabe der Vitotronic.</p><label><input type="checkbox" id="control-mode"> Simulationsmodus für die Eingabe aktivieren</label><div id="control-fields" class="grid"></div><p id="control-result" role="status"></p><button disabled type="button" title="Hardwaretests und ausdrückliche Freigabe fehlen">An Heizung übertragen · gesperrt</button></details></section>
</div><div id="view-codes" class="view" hidden>
<section class="tool"><details id="code-panel"><summary>Codierungsebene 2 <span id="code-device" class="category-count">KW2</span></summary>
<p class="section-caption">Ausgelesene Werte und gespeicherte Codierstände. Abweichungen zu Werkvorgaben sind Hinweise auf eine andere Einstellung und kein Fehler.</p><div class="code-tools"><input id="code-search" type="search" placeholder="Adresse oder Funktion suchen" aria-label="Codierungen durchsuchen"><select id="code-category" aria-label="Codierkategorie"><option value="">Alle Kategorien</option><option>Anlagenkonfiguration</option><option>Kessel und Brenner</option><option>Warmwasser</option><option>Zirkulation</option><option>Heizkreis und Mischer</option><option>Pumpen und Sparfunktionen</option><option>Kommunikation und Regelung</option><option>Sonstige</option></select><label><input id="code-diff" type="checkbox"> Nur Werkabweichungen</label></div><p id="code-counts" class="section-info"></p><progress id="code-progress" max="133" value="0" aria-label="Abfragefortschritt" hidden></progress><div class="export-tools"><label for="code-source">Codierstand anzeigen</label><select id="code-source"><option value="">Letzte Geräteabfrage</option></select></div>
<button id="code-read">Aktuelle Codierungen lesen</button> <button id="code-export">JSON herunterladen</button> <button id="code-save">Stand auf SD sichern</button>
<p id="code-state" role="status"></p><div style="overflow:auto"><table><thead><tr><th>Code / Adresse</th><th>Bedeutung</th><th>Werk · Anleitung¹</th><th>Referenz</th><th>Gelesen</th><th>Vergleich</th><th>Zeit</th></tr></thead><tbody id="code-body"></tbody></table></div>
<p class="section-info">¹ KW2-Serviceanleitung 9/2002. Abweichende Geräte-, Kessel- oder Zubehörvarianten können andere Vorgaben haben. „Unbekannt“ bedeutet nicht eindeutig belegt. Referenz: manuell dokumentierter Stand vom 26.11.2026. Zum Öffnen der Optionen eine Adresse anklicken.</p></details></section>
</div><div id="view-experte" class="view" hidden>
<section class="tool"><details id="expert-panel"><summary>Expertenmodus · Codierentwürfe <span class="category-count">SIMULATION · alle Schreibzugriffe gesperrt</span></summary><p>Nur die dokumentierte Codierung 73 ist für eine Entwurfsprüfung vorbereitet. Sicherheitsfunktionen, Anlagenbegrenzungen und unbekannte Codierungen bleiben gesperrt.</p><label><input type="checkbox" id="expert-mode"> Expertenprüfung für diese Sitzung aktivieren</label><div class="card" id="expert-card"><small>73 / 0x6773 · Zirkulationsintervalle</small><p id="expert-current"></p><label>Neuer Rohwert <input type="number" id="expert-value" min="0" max="7" step="1" placeholder="0 bis 7"></label><div class="code-tools"><button type="button" id="expert-preview" disabled>Expertenentwurf prüfen</button><button type="button" id="expert-discard">Verwerfen</button></div><ul id="expert-options"></ul></div><p id="expert-result" role="status"></p><button disabled type="button">Codierung übertragen · gesperrt</button></details></section>
</div><div id="view-wartung" class="view" hidden>
<section class="tool"><details id="maintenance-panel"><summary>Wartung</summary><div class="danger-zone"><h3>SD-Karte neu einrichten</h3><p>Die Formatierung löscht alle Dateien auf der eingelegten Karte. Es folgen zwei Bestätigungen. Große SDXC-Karten werden mit FAT32 eingerichtet.</p><p>Alle gespeicherten Messdaten auf der Karte werden gelöscht.</p><label>Zur Bestätigung FORMATIEREN eingeben <input id="format-word" autocomplete="off"></label><button type="button" id="format-sd" class="danger">SD-Karte formatieren …</button><p id="format-status" class="format-status" role="status" aria-live="polite"></p></div></details></section>
</div></div></div>
</div><footer><span>Heizungsmonitor · ESP32</span><span>Lokal im WLAN · Messwerte bleiben bei dir</span></footer></main><dialog id="code-dialog" aria-labelledby="code-detail-title"><button id="code-detail-close" type="button">Schließen</button><div id="code-detail"></div></dialog><dialog id="auth-dialog" aria-labelledby="auth-title"><form id="auth-form" class="form-stack"><h2 id="auth-title">Anmelden</h2><p id="auth-info">Administrationspasswort für Einstellungen. Messwerte bleiben ohne Anmeldung sichtbar.</p><label>Passwort<input id="auth-password" type="password" autocomplete="current-password" required maxlength="128"></label><label id="auth-next-label" hidden>Neues Passwort<input id="auth-next" type="password" autocomplete="new-password" minlength="12" maxlength="128"></label><label><input id="auth-show" type="checkbox"> Passwort anzeigen</label><p id="auth-message" role="status" aria-live="polite"></p><div class="actions"><button id="auth-submit" type="submit">Anmelden</button><button id="auth-close" type="button">Schließen</button><button id="auth-forgot" type="button">Passwort vergessen?</button></div></form></dialog>
<script>
'use strict';
// One HTTP transfer at a time, including the body. Concurrent startup/status
// requests otherwise reserve multiple TCP windows on this small shared radio.
let deviceHttpTail=Promise.resolve();
function deviceFetch(url,options={}){
  const task=deviceHttpTail.catch(()=>{}).then(async()=>{
    options.signal?.throwIfAborted();
    const response=await fetch(url,options);
    await response.clone().arrayBuffer();
    return response;
  });
  deviceHttpTail=task.then(()=>{},()=>{});
  return task;
}
const el = id => document.getElementById(id);
let authState={authenticated:false,configured:false},authChanging=false;
function authHeaders(){return {'X-CSRF-Token':authState.csrf||''};}
function renderAuth(){
 el('auth-open').hidden=authState.authenticated;el('auth-change').hidden=el('auth-logout').hidden=!authState.authenticated;
 el('auth-status').textContent=authState.authenticated?'Angemeldet · Einstellungen freigegeben':authState.configured?'Nur lesen · für Änderungen anmelden':'Nur lesen · Passwort noch nicht eingerichtet';
}
async function refreshAuth(){
 try{const r=await deviceFetch('/api/auth/status',{cache:'no-store',signal:AbortSignal.timeout(8000)});if(!r.ok)throw Error();authState=await r.json();renderAuth();}catch{}
}
function openAuth(change=false){
 authChanging=change;el('auth-title').textContent=change?'Passwort ändern':'Anmelden';el('auth-submit').textContent=change?'Passwort ändern':'Anmelden';
 el('auth-next-label').hidden=!change;el('auth-next').required=change;el('auth-password').value=el('auth-next').value='';el('auth-show').checked=false;el('auth-password').type=el('auth-next').type='password';
 el('auth-info').textContent='Einstellungen erfordern eine Anmeldung. Auf diesem ESP erfolgt die Übertragung per unverschlüsseltem HTTP: nur im vertrauenswürdigen Heimnetz verwenden.';
 el('auth-message').textContent=authState.configured?'':'Welches Passwort möchtest du verwenden? Verbinde den ESP einmal per USB und öffne Passwort-einrichten.cmd. Der lokale Dialog fragt es verdeckt ab.';
 if(!el('auth-dialog').open)el('auth-dialog').showModal();el('auth-password').focus();
}
el('auth-open').onclick=()=>openAuth();el('auth-change').onclick=()=>openAuth(true);el('auth-close').onclick=()=>el('auth-dialog').close();
el('auth-forgot').onclick=()=>{el('auth-message').textContent='ESP per USB mit Windows verbinden, Passwort-einrichten.cmd öffnen und „Passwort vergessen: ersetzen“ auswählen. Nur Passwort und Sitzungen werden zurückgesetzt. WLAN, Messdaten und Fühlerkalibrierungen bleiben erhalten.';};
el('auth-show').onchange=()=>{el('auth-password').type=el('auth-next').type=el('auth-show').checked?'text':'password';};
el('auth-dialog').addEventListener('close',()=>{el('auth-password').value=el('auth-next').value='';});
async function authPost(path,body={},extra={}){
 const r=await deviceFetch('/api/auth/'+path,{method:'POST',headers:{...authHeaders(),'X-Heizungsmonitor':'auth',...extra},body:new URLSearchParams(body),cache:'no-store',signal:AbortSignal.timeout(10000)});
 const d=await r.json();if(!r.ok)throw Object.assign(Error(d.error||'Anmeldung fehlgeschlagen.'),{status:r.status});return {status:r.status,data:d};
}
el('auth-form').onsubmit=async event=>{
 event.preventDefault();const button=el('auth-submit');button.disabled=true;
 try{
  el('auth-message').textContent='Passwort wird geprüft …';
  const start=await authPost(authChanging?'change':'login',{password:el('auth-password').value,next_password:authChanging?el('auth-next').value:''});
  el('auth-password').value=el('auth-next').value='';
  let result={status:202};const began=Date.now();
  while(result.status===202 && Date.now()-began<120000){
    await new Promise(resolve=>setTimeout(resolve,850));
    el('auth-message').textContent='Passwortprüfung · '+Math.round((Date.now()-began)/1000)+' s';
    try{result=await authPost('finish',{poll:'1'},{'X-Auth-Attempt':start.data.attempt});}
    catch(e){
      if(e.status && e.status!==404)throw e;
      el('auth-message').textContent='Verbindung unterbrochen · prüfe Sitzung …';
      try{
        const r=await deviceFetch('/api/auth/status',{cache:'no-store',signal:AbortSignal.timeout(5000)});
        const state=await r.json();
        if(state.authenticated&&state.csrf&&state.csrf!==authState.csrf){result={status:200,data:state};break;}
      }catch{}
      if(e.status===404)throw Error('Anmeldevorgang abgelaufen. Bitte erneut anmelden.');
    }
  }
  if(result.status!==200)throw Error('Passwortprüfung dauert zu lange. Bitte erneut versuchen.');
  authState={...authState,...result.data,configured:true};renderAuth();el('auth-dialog').close();
 }catch(e){el('auth-message').textContent=e.message;}finally{button.disabled=false;el('auth-password').value=el('auth-next').value='';}
};
el('auth-logout').onclick=async()=>{try{await authPost('logout');authState={authenticated:false,configured:true};renderAuth();}catch(e){el('auth-status').textContent=e.message;}};
refreshAuth();setInterval(refreshAuth,60000);
async function otaRequest(path,body,extra={}){
  const options={cache:'no-store',signal:AbortSignal.timeout(25000)};
  if(body!==undefined)Object.assign(options,{method:'POST',body,headers:{'X-Heizungsmonitor':'ota',...authHeaders(),...extra}});
  const r=await deviceFetch('/api/ota/'+path,options),data=await r.json();
  if(!r.ok)throw Object.assign(Error(data.error||'Update abgelehnt'),{status:r.status});
  return data;
}
const otaInfo=el('ota-state'),otaInstall=el('ota-install'),otaBar=el('ota-progress');
el('ota-panel').ontoggle=async event=>{
  if(!event.target.open||otaInstall.disabled)return;
  try{
    const s=await otaRequest('status');
    otaInfo.textContent='Version '+s.version+' · '+s.slot+' · '+(s.pending?'Startprüfung läuft':s.ready?'Bereit für signierte Updates':'USB-Einrichtung erforderlich');
  }catch{otaInfo.textContent='ESP aktuell nicht erreichbar';}
};
otaInstall.onclick=async()=>{
  if(otaInstall.disabled)return;
  if(!authState.authenticated){openAuth();return;}
  const file=el('ota-file').files[0];
  if(!file||file.size<65536+584||file.size>0x1e0000+584){otaInfo.textContent='Bitte eine passende .hmota-Datei auswählen.';return;}
  const header=await file.slice(0,584).text();
  if(!/^HMOTA01\n[a-f0-9]{576}$/.test(header)){otaInfo.textContent='Ungültiges Updatepaket.';return;}
  if(!confirm('Signierte Firmware installieren und den Heizungsmonitor neu starten?'))return;
  otaInstall.disabled=true;otaBar.hidden=false;otaBar.value=0;
  let started=false,finishing=false;
  try{
    const old=await otaRequest('status');
    if(!old.ready||old.pending)throw Error('Der Monitor ist noch nicht bereit.');
    const size=file.size-584,meta=new URLSearchParams({size,hash:header.slice(8,72),sig:header.slice(72)});
    otaInfo.textContent='Prüfe Signatur …';
    let {offset}=await otaRequest('start',meta);started=true;
    let stalls=0;
    while(offset<size){
      const end=Math.min(size,offset+45952);
      let next;
      try{
        next=(await otaRequest('data',file.slice(584+offset,584+end,'application/octet-stream'),{'X-OTA-Offset':String(offset)})).offset;
      }catch(e){
        if(e.status&&e.status!==409)throw e;
        otaInfo.textContent='Verbindung unterbrochen · prüfe Fortschritt …';
        await new Promise(resolve=>setTimeout(resolve,1500));
        next=(await otaRequest('start',meta)).offset;
      }
      if(!Number.isInteger(next)||next<offset||next>end||(next===offset&&++stalls>3))throw Error('Übertragung stockt. Bitte erneut starten.');
      if(next>offset)stalls=0;
      offset=next;otaBar.value=Math.floor(100*offset/size);
      otaInfo.textContent='Firmware übertragen · '+otaBar.value+' %';
    }
    finishing=true;
    try{await otaRequest('finish',new URLSearchParams({install:1}));}catch(e){if(e.status)throw e;}
    otaInfo.textContent='Neustart und Funktionsprüfung · bitte warten …';
    const until=Date.now()+180000;
    while(Date.now()<until){
      await new Promise(resolve=>setTimeout(resolve,3500));
      let state;try{state=await otaRequest('status');}catch{continue;}
      if(state.slot!==old.slot&&!state.pending){
        otaInfo.textContent='Version '+state.version+' gestartet · Seite wird neu geladen';
        setTimeout(()=>location.reload(),1500);return;
      }
    }
    throw Error('Neustart nicht bestätigt. Bitte aktive Version prüfen.');
  }catch(e){
    if(started&&!finishing)await otaRequest('cancel',new URLSearchParams({cancel:1})).catch(()=>{});
    otaInfo.textContent='Update · '+e.message;
    if(e.status===401)refreshAuth();
  }finally{otaInstall.disabled=false;}
};
function restoreDisclosure(details,id,initial=false){
 details.id ||= id;
 try{const v=localStorage.getItem('panel:'+details.id);details.open=v===null?initial:v==='true';}catch{details.open=initial;}
 details.addEventListener('toggle',()=>{try{localStorage.setItem('panel:'+details.id,String(details.open));}catch{};if(details.open)requestAnimationFrame(()=>{if(typeof draw==='function')draw();});});
}
document.querySelectorAll('details[id]').forEach(d=>{
 if(!d.matches('.tool>details,.direct,#health-details,#series-picker'))restoreDisclosure(d,d.id,false);
});
function initViews(root){
 const groups=Array.from(root.querySelectorAll('nav.tabs'));
 function select(group,key,save){
   const buttons=Array.from(group.querySelectorAll('button[data-tab]'));
   const selected=buttons.find(b=>b.dataset.tab===key)||buttons[0];
   for(const button of buttons){
     const active=button===selected;
     button.setAttribute('aria-pressed',String(active));
     root.getElementById(button.getAttribute('aria-controls')).hidden=!active;
   }
   if(save)try{localStorage.setItem('kw2.view.'+group.classList[1],selected.dataset.tab);}catch{}
 }
 for(const summary of root.querySelectorAll('.tool>details>summary,.direct>summary')){
   summary.tabIndex=-1;summary.addEventListener('click',e=>e.preventDefault());
 }
 function sync(){
   for(const details of root.querySelectorAll('.tool>details,.direct')){
     const visible=!details.closest('[hidden]');
     if(details.open!==visible)details.open=visible;
   }
   if(!root.getElementById('view-history').hidden&&!root.getElementById('view-kurven').hidden)requestAnimationFrame(()=>draw());
 }
 for(const group of groups){
   let last='';
   try{last=localStorage.getItem('kw2.view.'+group.classList[1]);}catch{}
   select(group,last,false);
   for(const button of group.querySelectorAll('button[data-tab]'))button.onclick=()=>{
     select(group,button.dataset.tab,true);sync();
     if(group.classList.contains('pages'))window.scrollTo(0,0);
   };
 }
 sync();
}

const fmt = (value, digits) => value.toLocaleString('de-DE', {
  minimumFractionDigits: digits, maximumFractionDigits: digits
});
const duration = seconds => [Math.floor(seconds / 3600), Math.floor(seconds / 60) % 60, seconds % 60]
  .map(value => String(value).padStart(2, '0')).join(':');
let rate = null;
let liveBurnerRuntime = null;
let oilHistory=null,liveRuntimeSample=null;
try {
  const stored = Number(localStorage.getItem('heizungsmonitor.oilRate'));
  if (stored >= 0.01 && stored <= 100) el('rate').value = stored;
} catch {}
function showOil() {
  if(oilHistory){
    let hours=oilHistory.value;
    if(liveRuntimeSample && liveRuntimeSample.at>=oilHistory.last && liveRuntimeSample.value>=oilHistory.lastValue){
      const delta=liveRuntimeSample.value-oilHistory.lastValue;
      if(delta<=(liveRuntimeSample.at-oilHistory.last)/3600+.05)hours+=delta;
    }
    liveBurnerRuntime=hours;
  }else liveBurnerRuntime=null;
  const readyRate=Number.isFinite(rate)&&rate>0;
  setValue(el('oil'), liveBurnerRuntime === null || !readyRate || oilHistory?.flags&1 ? null : Number((liveBurnerRuntime * rate).toFixed(3)), 'l');
  el('oil-basis').textContent=!readyRate?'Ein ausdrücklich auf dem ESP gespeicherter Öl-Durchsatz wird benötigt.':oilHistory?
    'Brennerstunden-Zunahme '+fmt(liveBurnerRuntime,3)+' h × '+fmt(rate,2)+' l/h · seit '+fullStamp(oilHistory.first)+
    (oilHistory.resets?' · Zählerabfälle getrennt':'')+(oilHistory.flags?' · auffällige Teilabschnitte, siehe Zeitraum':''):
    'Noch keine vollständig ausgewertete Brennerstunden-Grundlage von der SD-Karte.';
}
let rateEdited=false;
el('tank-rate').onclick=()=>{rateEdited=true;el('rate').value='2.20';el('saved').textContent='2,2 l/h aus dem Wartungsprotokoll eingetragen. Mit Speichern übernehmen.';};
el('rate').oninput=()=>{rateEdited=true;};
async function refreshOilRate(){try{
  const r=await deviceFetch('/api/oil-rate',{cache:'no-store',signal:AbortSignal.timeout(8000)});if(!r.ok)throw Error();const n=await r.json();
  if(Number.isInteger(n)&&n>0){rate=n/100;if(!rateEdited)el('rate').value=rate;}else rate=null;showOil();
}catch{}finally{setTimeout(refreshOilRate,60000);}}
refreshOilRate();
el('settings').addEventListener('submit',async event=>{
  event.preventDefault();rateEdited=true;
  const input=el('rate').valueAsNumber;
  try{
    await serviceRequest('oil-rate',{hundredths:Math.round(input*100)});
    rate=input;showOil();
    try{localStorage.setItem('heizungsmonitor.oilRate',String(rate));}catch{}
    el('saved').textContent='Auf dem ESP gespeichert · für das SD-Protokoll vorgemerkt.';
  }catch(e){el('saved').textContent='Speichern fehlgeschlagen · '+e.message;}
});
const time = new Intl.DateTimeFormat('de-DE', {
  timeZone: 'Europe/Berlin', day: '2-digit', month: '2-digit',
  hour: '2-digit', minute: '2-digit'
});
const stamp = seconds => time.format(seconds * 1000);
const fullStamp=seconds=>new Intl.DateTimeFormat('de-DE',{timeZone:'Europe/Berlin',year:'numeric',month:'2-digit',day:'2-digit',hour:'2-digit',minute:'2-digit',timeZoneName:'short'}).format(seconds*1000);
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
if (Array.isArray(preferences.series)) {
  const aliases = {
    'live:Fühler 1 · GPIO4':'live:Warmwasser Zirkulationsrücklauf',
    'live:Fühler 2 · GPIO27':'live:Heizung Rücklauf'
  };
  const live = preferences.series.filter(key => typeof key === 'string' && key.startsWith('live:'))
    .map(key => aliases[key] || key);
  preferences.series = preferences.series.length && !live.length ? undefined : live;
}
const periodSelect = el('period-select');
if (Array.from(periodSelect.options).some(option => option.value === preferences.period)) {
  periodSelect.value = preferences.period;
}
const picker = el('series-picker');
const archiveDate = el('archive-date');
archiveDate.value = preferences.archiveDate || '';
const archive = new Map();
const bootArchives=new Map(), clockAnchors=new Map();
let archivedRoomRows=null;
function decodeRoomBackup(buffer){
  if(buffer.byteLength%8)throw Error('Raumarchiv unvollständig');
  const view=new DataView(buffer),rows=[],limit=Date.now()/1000+120;
  for(let i=0;i<buffer.byteLength;i+=8){
    const t=view.getUint32(i,true);
    const temp=view.getInt16(i+4,true),humidity=view.getUint16(i+6,true);
    if(t>=1704067200&&t<=limit&&temp>=-5000&&temp<=8000&&humidity<=10000)rows.push([t,temp/100,humidity/100]);
  }
  return rows;
}
const daySeconds = 86400;
const utcDay = t => Math.floor(t/daySeconds)*daySeconds;
let archiveRequest, archiveTimer, lastWindow = '';
let allTimeStart=utcDay(Date.now()/1000), customWindow=null;
// Parse a Berlin wall clock independently of the browser/PC timezone.
function berlinWall(epoch){
 const f=berlinWall.formatter ||= new Intl.DateTimeFormat('sv-SE',{timeZone:'Europe/Berlin',year:'numeric',month:'2-digit',day:'2-digit',hour:'2-digit',minute:'2-digit',hourCycle:'h23'});
 return f.format(epoch*1000).replace(' ','T');
}
function berlinEpoch(text,fold='earlier'){
 if(!/^\d{4}-\d{2}-\d{2}T\d{2}:\d{2}$/.test(text))throw Error('Datum und Uhrzeit fehlen.');
 const wall=Date.parse(text+'Z')/1000;
 const candidates=[wall-7200,wall-3600].filter(t=>berlinWall(t)===text);
 if(!candidates.length)throw Error('Diese Berliner Uhrzeit existiert nicht (Datum oder Sommerzeitwechsel).');
 return fold==='later'?candidates.at(-1):candidates[0];
}
function parseChartRange(from,until,fold){
 const start=berlinEpoch(from,fold),end=berlinEpoch(until,fold);
 if(end<=start)throw Error('Das Ende muss nach dem Anfang liegen.');
 if(start<1704067200 || end>4102444800)throw Error('Zeitraum außerhalb 2024–2099.');
 return {start,end};
}
try{if(preferences.custom)customWindow=parseChartRange(...preferences.custom);}catch{}
el('chart-from').value=preferences.custom?.[0] || berlinWall(Date.now()/1000-86400);
el('chart-until').value=preferences.custom?.[1] || berlinWall(Date.now()/1000);
el('chart-fold').value=preferences.custom?.[2] || 'earlier';
el('chart-apply').onclick=()=>{try{customWindow=parseChartRange(el('chart-from').value,el('chart-until').value,el('chart-fold').value);archiveDate.value='';periodSelect.value='custom';scheduleArchive();saveChartPreferences();hideInspection();draw();}catch(e){el('chart-range').textContent=e.message;}};
function chartWindow(){
  if(archiveDate.value){
    return berlinDayWindow(archiveDate.value);
  }
  const end=Math.floor(Date.now()/1000);
  if(periodSelect.value==='custom')return customWindow || {start:end-86400,end};
  return {start:periodSelect.value==='all'?allTimeStart:end-Number(periodSelect.value),end};
}
function berlinDayWindow(date){
  const next=new Date(Date.parse(date+'T00:00:00Z')+daySeconds*1000).toISOString().slice(0,10);
  return {start:berlinEpoch(date+'T00:00'),end:berlinEpoch(next+'T00:00')-1};
}
function isStateKey(key){return ['0x0842','0x0883','0x0847','0x0845','0x0846','0x3906','0x3301'].includes(key);}
function archiveLine(day,line){
  const [iso,source,metric,raw]=line.split(',');
  let key;
  if(source==='optolink' && /^0x[0-9a-f]{4}$/i.test(metric))key='0x'+metric.slice(2).toUpperCase();
  else if(source==='ds18b20' && /^probe_gpio(4|27)$/.test(metric))key='GPIO'+metric.slice(10);
  else if(source==='govee' && ['room_temperature','room_humidity','room_battery'].includes(metric))key=metric;
  else return;
  if(!raw?.trim() || !iso.endsWith('Z'))return;
  const t=Date.parse(iso)/1000,v=Number(raw);
  if(!Number.isFinite(t) || !Number.isFinite(v))return;
  if(!day.series.has(key))day.series.set(key,new Map());
  const rows=day.series.get(key);
  if(!day.hourly){rows.set(t,v);return;}
  const hour=Math.floor(t/3600)*3600, bin=rows.get(hour);
  if(!bin)rows.set(hour,{sum:v,count:1,t,v,from:t,min:v,max:v,edges:[[t,v]]});
  else {bin.sum+=v;bin.count++;bin.min=Math.min(bin.min,v);bin.max=Math.max(bin.max,v);bin.from=Math.min(bin.from,t);if(t>=bin.t){if(isStateKey(key) && v!==bin.v)bin.edges.push([t,v]);bin.t=t;bin.v=v;}}
}
function chartPoints(item,start,end){
  const points=new Map();
  if(archivedRoomRows && (item.archiveKey==='room_temperature' || item.archiveKey==='room_humidity')){
    const col=item.archiveKey==='room_temperature'?1:2;
    for(const row of archivedRoomRows)if(row[0]>=start && row[0]<=end)points.set(row[0],[row[0],row[col]]);
  }
  for(const [t,v] of item.getPoints())if(t>=start && t<=end)points.set(t,[t,v]);
  for(const day of bootArchives.values()){
    for(const [t,v] of day.series.get(item.archiveKey) || [])if(t>=start && t<=end)points.set(t,[t,v]);
  }
  // Only discard live/Flash duplicates. Observed SD switching edges must not
  // be discarded by the overlap check against their own archive bucket.
  for(const [t] of points){
    const day=archive.get(utcDay(t));
    if(day?.hourly && [...(day.series.get(item.archiveKey)?.values()||[])].some(v=>t>=v.from&&t<=v.t))points.delete(t);
  }
  for(const [date,day] of archive){
    if(date>end || date+daySeconds<=start)continue;
    const values=day.series.get(item.archiveKey);
    if(!values)continue;
    for(const [time,value] of values){
      const t=day.hourly?value.t:time;
      if(t<start || t>end)continue;
      if(!day.hourly)points.set(t,[t,value]);
      else if(isStateKey(item.archiveKey)||['binary','state','counter'].includes(item.kind)){
        for(const [at,v] of value.edges)points.set(at,[at,v,1,!value.raw,{from:at,min:v,max:v}]);
        points.set(t,[t,value.v,value.count,!value.raw,{from:value.from,min:value.min,max:value.max,hasGap:value.hasGap}]);
      }
      else points.set(t,[t,item.kind==='numeric'?value.sum/value.count:value.v,value.count,true,{from:value.from,min:value.min,max:value.max,hasGap:value.hasGap}]);
    }
  }
  return [...points.values()].sort((a,b)=>a[0]-b[0]);
}
async function archiveFetch(url,controller,read){
  const timeout=setTimeout(()=>controller.abort(),30000);
  try {
    const res=await deviceFetch(url,{cache:'no-store',signal:controller.signal});
    if(!res.ok)throw Object.assign(Error(res.status===503?'SD-Karte nicht bereit':'Lesefehler ('+res.status+')'),{status:res.status});
    return await res[read]();
  } finally {clearTimeout(timeout);}
}
async function loadDatedBootFiles(start,end,controller){
  const files=await fileInventory(controller.signal);
  for(const [name,size] of files){
    const boot=/^boot-(\d+)\.csv$/.exec(name)?.[1];
    if(!boot || !files.has('clock-'+boot+'.json'))continue;
    if(!clockAnchors.has(boot)){
      const anchor=await archiveFetch('/api/sd/document?name=clock-'+boot+'.json',controller,'json');
      if(anchor.boot!==Number(boot) || !Number.isFinite(anchor.utc_epoch_s+anchor.uptime_s))continue;
      clockAnchors.set(boot,anchor);
    }
    const anchor=clockAnchors.get(boot),zero=anchor.utc_epoch_s-anchor.uptime_s;
    if(zero>end || anchor.utc_epoch_s<start){bootArchives.delete(boot);continue;}
    if(bootArchives.get(boot)?.size===size)continue;
    const day={size,series:new Map(),hourly:false};let tail='';
    for(let offset=0;offset<size;){
      const count=Math.min(8192,size-offset);
      const b=await archiveFetch('/api/export?boot='+boot+'&offset='+offset+'&bytes='+count,controller,'arrayBuffer');
      if(b.byteLength!==count)throw Error('Startdatei unvollständig');
      const lines=(tail+new TextDecoder().decode(b)).split('\n');tail=lines.pop();
      for(const l of lines){
        const comma=l.indexOf(','),uptime=l.slice(0,comma);
        if(comma>0 && /^\d+$/.test(uptime))archiveLine(day,utcIso(zero+Number(uptime))+l.slice(comma));
      }
      offset+=count;
    }
    bootArchives.set(boot,day);
  }
}
let rangeTotals=null,totalsLoading=true,totalsError='',oilStarted=false;
let inventoryDays=[],inventoryLoadedAt=0;
let inventoryVersions=new Map();
const metaCache=new Map();
const summaryCache=new Map();
async function showIo(){
  if(!el('io-panel').open)return;
  try{
    const m=await (await serviceRequest('io')).json(),rate=(b,u)=>u?Math.round(b*1000/u)+' kB/s':'offen';
    el('io-info').textContent=['Seit Neustart (Archiv und CSV)',m.hz/1e6+' MHz',m.opens+' Dateiöffnungen',m.readBytes+' B gelesen · '+rate(m.readBytes,m.readUs),m.written+' B protokolliert · '+rate(m.written,m.writeUs),'Zuletzt geschrieben in '+m.lastWriteUs/1000+' ms',m.sent+' B CSV gesendet',m.rows+' Indexzeilen gesendet','Index '+(m.building?'im Aufbau':m.ready?'bereit':'startet'),m.hits+' Treffer / '+m.misses+' Fehlsuchen',m.heap+' B frei (Minimum '+m.minHeap+')',m.downloads+' Downloads','Letztes Tagespaket '+m.packBytes+' B in '+m.packMs+' ms',m.queue+' Messungen und '+m.jobs+' Indexaufträge warten',m.errors+' I/O-Fehler',m.sdErrors+' SD-Fehler',m.dropped+' verworfene Messungen','Längste Erfassungspause '+m.gapMs+' ms'].join(' · ');
  }catch(e){el('io-info').textContent=e.message;}
}
el('io-panel').ontoggle=el('io-refresh').onclick=showIo;
let sdReadTail=Promise.resolve();
const selectionToken=()=>[periodSelect.value,archiveDate.value,customWindow?.start,customWindow?.end].join('/');
function readView(url,controller,type='json',cached=false){
  const task=sdReadTail.catch(()=>{}).then(async()=>{
    for(let attempt=0;;attempt++){
      controller.signal.throwIfAborted();
      const request=new AbortController(),stop=()=>request.abort(controller.signal.reason);
      controller.signal.addEventListener('abort',stop,{once:true});
      const timer=setTimeout(()=>request.abort(new DOMException('ESP antwortet zu langsam','TimeoutError')),12000);
      try{
        const response=await deviceFetch(url,{cache:cached?'force-cache':'no-store',signal:request.signal});
        if(!response.ok)throw Object.assign(Error((await response.text())||'SD-Lesefehler '+response.status),{status:response.status});
        return {data:await response[type](),status:response.status,headers:response.headers};
      }catch(e){
        controller.signal.throwIfAborted();
        if(attempt>=2||e.status||!(e instanceof TypeError||['SyntaxError','AbortError','TimeoutError'].includes(e.name)))throw e;
      }finally{clearTimeout(timer);controller.signal.removeEventListener('abort',stop);}
      await new Promise(resolve=>setTimeout(resolve,350));
    }
  });
  sdReadTail=task.then(()=>{},()=>{});return task;
}
async function archiveDaysList(controller){
  if(Date.now()-inventoryLoadedAt<60000)return inventoryDays;
  let response;do{response=await readView('/api/archive/days',controller);if(response.status===202)await new Promise(r=>setTimeout(r,500));}while(response.status===202);
  const dates=response.data.map(row=>row[0]).sort((a,b)=>a-b);
  controller.signal.throwIfAborted();inventoryVersions=new Map(response.data.map(([day,bytes,boot])=>[day,{bytes,boot}]));inventoryDays=dates;inventoryLoadedAt=Date.now();return dates;
}
async function readyDay(day,controller,notify=()=>{}){
  controller.signal.throwIfAborted();
  // Share the same version across totals and curves within one selection.
  const snapshots=controller.archiveSnapshots ||= new Map();
  if(snapshots.has(day))return snapshots.get(day);
  const cached=metaCache.get(day),known=inventoryVersions.get(day);
  if(day+2*daySeconds<=Date.now()/1000&&known&&cached?.bytes===known.bytes&&cached.bootHash===known.boot)return cached;
  const began=Date.now();
  let busyRetries=0;
  for(;;){
    let reply;
    try{reply=await readView('/api/archive/meta?day='+day,controller);}
    catch(error){
      controller.signal.throwIfAborted();
      if(error.status!==503||!error.message.includes('aufbereitet')||++busyRetries>2)throw error;
      reply={status:202,data:{}};
    }
    const {data,status}=reply;
    if(status!==202){if(day+2*daySeconds>Date.now()/1000)snapshots.set(day,data);metaCache.set(day,data);if(metaCache.size>1000)metaCache.delete(metaCache.keys().next().value);return data;}
    notify(data.bytes?'Historische Daten werden einmalig vorbereitet · '+Math.min(99,Math.floor(data.read/data.bytes*100))+' %':'Historische Daten werden vorbereitet …');
    if(Date.now()-began>180000)throw Error('Aufbereitung dauert zu lange; bitte später erneut versuchen.');
    await new Promise((resolve,reject)=>{
      const stop=()=>{clearTimeout(timer);reject(new DOMException('Abgebrochen','AbortError'));};
      const timer=setTimeout(()=>{controller.signal.removeEventListener('abort',stop);resolve();},data.bytes>262144||busyRetries?3000:1000);
      controller.signal.addEventListener('abort',stop,{once:true});
      if(controller.signal.aborted)stop();
    });
  }
}
function mergeCounter(a,b,runtime=false){
  if(!b?.count)return a;
  if(!a?.count)return {...b};
  let value=a.value+b.value,resets=a.resets+b.resets,flags=a.flags|b.flags;
  const delta=b.firstValue-a.lastValue;
  if(b.first<a.last)flags|=1;
  if(delta<0)resets++;
  else if(runtime&&delta>(b.first-a.last)/3600+.05)flags|=2;
  else value+=delta;
  return {count:a.count+b.count,first:a.first,firstValue:a.firstValue,last:b.last,lastValue:b.lastValue,value,resets,flags};
}
function combineCounterSummaries(days,start,end){
  const results={};
  for(const key of ['0x088A','0x08A7','0x7574']){
    let before=null,combined=null;
    for(const rows of days){
      const row=rows.find(r=>r[0]===key);if(!row)continue;
      const [at,v]=row[1],s=row[2];
      if(at&&at<=start&&(!before||at>before.first))before={count:1,first:at,firstValue:v,last:at,lastValue:v,value:0,resets:0,flags:0};
      if(s[0])combined=mergeCounter(combined,{count:s[0],first:s[1],firstValue:s[2],last:s[3],lastValue:s[4],value:s[5],resets:s[6],flags:s[7]},key==='0x08A7');
    }
    if(before&&combined&&before.first<combined.first)combined=mergeCounter(before,combined,key==='0x08A7');
    if(combined?.count>=2){const tolerance=key==='0x7574'?1830:90;
      combined.incomplete=combined.first>start+tolerance||start-combined.first>tolerance||end-combined.last>tolerance;
      results[key]=combined;
    }else results[key]=null;
  }
  return results;
}
async function daySummary(day,start,end,controller,notify){
  let from=Math.max(day,start),until=Math.min(day+daySeconds,end+1);
  if(until<=from){from=day+daySeconds;until=from+1;}
  for(let retry=0;;retry++){
    const meta=await readyDay(day,controller,notify);
    const key=[day,meta.bytes,meta.bootHash,meta.rows,from,until].join('/');
    if(summaryCache.has(key))return summaryCache.get(key);
    try{
      const response=await readView('/api/archive/summary?day='+day+'&from='+from+'&until='+until+'&version='+meta.bytes+'&boot='+meta.bootHash,controller);
      if(response.status===202){controller.archiveSnapshots?.delete(day);
        if(retry>=3)throw Error('Index wird aktualisiert');
        continue;}
      controller.signal.throwIfAborted();summaryCache.set(key,response.data);
      if(summaryCache.size>1000)summaryCache.delete(summaryCache.keys().next().value);
      return response.data;
    }catch(e){if(e.status===409&&retry<3){controller.archiveSnapshots?.delete(day);continue;}throw e;}
  }
}
async function periodSummary(days,start,end,controller,notify){
  const selected=days.filter(day=>day<=end&&day+daySeconds>start),results=new Map();
  // Boundary days first; curves never hold up the counter cards.
  const ordered=[...new Set([selected[0],selected.at(-1),...selected].filter(x=>x!=null))];
  for(const day of ordered)results.set(day,await daySummary(day,start,end,controller,notify));
  const first=selected[0],firstRows=results.get(first);
  if(firstRows?.some(r=>!r[1][0]&&(!r[2][0]||r[2][1]>start))){
    const previous=days.findLast(day=>day<(first??utcDay(start)));
    if(previous!=null)results.set(previous,await daySummary(previous,start,end,controller,notify));
  }
  return combineCounterSummaries([...results].sort((a,b)=>a[0]-b[0]).map(([,s])=>s),start,end);
}
function neededRows(meta,day,start,end){
  if(!meta.hours)return [0,meta.rows];
  const hours=meta.hours.filter((b,h)=>b[0]!==4294967295&&day+h*3600<=end&&day+(h+1)*3600>start);
  return hours.length?[Math.min(...hours.map(b=>b[0])),Math.max(...hours.map(b=>b[1]))]:[0,0];
}
async function loadViewDay(day,start,end,controller,notify){
  const meta=await readyDay(day,controller,notify),hourly=end-start>7*daySeconds;
  const keys=series.filter(s=>s.input.checked).map(s=>s.archiveKey),ids=meta.keys.map((name,i)=>keys.includes(name)?i:-1).filter(i=>i>=0);
  const from=Math.max(start,day),until=Math.min(end+1,day+daySeconds),viewKey=hourly?[from,until,ids.join(','),end-start>30*daySeconds].join('/'):'raw/'+ids.join(',');
  const [lo,hi]=neededRows(meta,day,start,end),old=archive.get(day);
  if(old?.version===meta.bytes&&old.bootHash===meta.bootHash&&old.rows===meta.rows&&old.hourly===hourly&&old.viewKey===viewKey&&
    (hourly||old.lo<=lo&&old.hi>=hi))return;
  const incremental=!hourly&&old&&!old.hourly&&old.viewKey===viewKey&&old.bootHash===meta.bootHash&&old.lo===lo&&old.hi===old.rows&&hi===meta.rows&&old.rows<meta.rows;
  const staged={series:incremental?new Map([...old.series].map(([k,rows])=>[k,new Map(rows)])):new Map(),hourly,version:meta.bytes,bootHash:meta.bootHash,rows:meta.rows,viewKey,lo,hi};
  if(!hourly){
    for(let cursor=incremental?old.hi:lo;cursor<hi;){
      const response=await readView('/api/archive/raw?day='+day+'&cursor='+cursor+'&limit='+(ids.length===1?32768:2048)+'&stop='+hi+'&keys='+ids.join(',')+'&version='+meta.bytes+'&boot='+meta.bootHash,controller,'arrayBuffer',true);
      if(response.status===202)throw Object.assign(Error('Index wird aktualisiert'),{status:409});
      const next=Number(response.headers.get('X-Next-Cursor')),buffer=response.data;
      if(!Number.isInteger(next)||next<=cursor||next>hi||buffer.byteLength%12||buffer.byteLength>(next-cursor)*12||(!ids.length&&buffer.byteLength!==(next-cursor)*12))throw Error('Leseindex unvollständig');
      const values=new DataView(buffer);
      for(let i=0;i<buffer.byteLength;i+=12){const t=values.getUint32(i,true),key=meta.keys[values.getUint16(i+8,true)];if(!key)throw Error('Unbekannter Indexschlüssel');
        if(!staged.series.has(key))staged.series.set(key,new Map());staged.series.get(key).set(t,values.getFloat32(i+4,true));}
      cursor=next;controller.signal.throwIfAborted();
    }
  }else if(ids.length){
    const {data,status}=await readView('/api/archive/bins?day='+day+'&from='+from+'&until='+until+'&keys='+ids.join(',')+'&coarse='+(end-start>30*daySeconds?1:0)+'&version='+meta.bytes+'&boot='+meta.bootHash,controller,'json',true);
    if(status===202)throw Object.assign(Error('Index wird aktualisiert'),{status:409});
    for(const [id,bucket,count,first,last,mean,min,max,firstValue,value,,,flags,maxGap,raw] of data){
      const key=meta.keys[id];if(!staged.series.has(key))staged.series.set(key,new Map());
      const gap=series.find(s=>s.archiveKey===key)?.maxGap||180;
      staged.series.get(key).set(bucket+':'+first+':'+last,{sum:mean*count,count,t:last,v:value,from:first,min,max,raw:Boolean(raw),hasGap:maxGap>gap,edges:[[first,firstValue],[last,value]]});
    }
  }
  controller.signal.throwIfAborted();return staged;
}
let oilHistoryController=null;
async function loadOilHistory(){
  const controller=new AbortController();
  oilHistoryController=controller;
  try{
    const days=await archiveDaysList(controller);
    if(days.length){const end=Math.floor(Date.now()/1000),results=await periodSummary(days,days[0],end,controller);
      oilHistory=results['0x08A7'];showOil();if(tankData&&!tankController&&Date.now()-tankLast>1800000)refreshTank(false);}
  }catch{el('oil-basis').textContent='SD-Grundlage noch nicht vollständig auswertbar · erneuter Versuch folgt.';}
  finally{if(oilHistoryController===controller)oilHistoryController=null;setTimeout(loadOilHistory,60000);}
}
let roomArchiveBusy=false,roomArchiveAttempt=0,roomArchiveController=null;
async function loadRoomArchive(){
  if(archivedRoomRows || roomArchiveBusy || Date.now()-roomArchiveAttempt<60000)return;
  roomArchiveBusy=true;roomArchiveAttempt=Date.now();
  const controller=new AbortController();roomArchiveController=controller;
  try{
    const {data}=await readView('/api/sd/room-backup',controller,'arrayBuffer');
    archivedRoomRows=decodeRoomBackup(data);draw();
  }catch{}finally{roomArchiveBusy=false;if(roomArchiveController===controller)roomArchiveController=null;}
}
async function loadArchive(){
  const ioStart=Date.now();
  let summaryDone=false,failed=false;
  const reason=e=>['TypeError','TimeoutError','AbortError'].includes(e.name)?'ESP nicht erreichbar':e.message;
  roomArchiveController?.abort();oilHistoryController?.abort();
  archiveRequest?.abort();const controller=new AbortController();archiveRequest=controller;
  const token=selectionToken(),state=el('archive-status');
  const notify=text=>{if(controller===archiveRequest)state.textContent=text;};
  try{
    const days=await archiveDaysList(controller);allTimeStart=Math.min(Date.now()/1000,...days,...(archivedRoomRows?.length?[archivedRoomRows[0][0]]:[]));
    const {start,end}=chartWindow();
    try{
      const totals=await periodSummary(days,start,end,controller,notify);
      if(controller!==archiveRequest)return;
      rangeTotals={token,start,end,values:totals};totalsError='';summaryDone=true;
    }catch(error){
      controller.signal.throwIfAborted();
      if(controller!==archiveRequest)return;
      totalsError=reason(error);
      if(['TypeError','TimeoutError','AbortError'].includes(error.name))throw error;
    }
    totalsLoading=false;renderPeriodTotals();
    notify(totalsError?'Zeitraum-Summen noch nicht verfügbar · Kurven werden geladen …':'Zeitraum-Summen bereit · Kurven werden geladen …');
    const selected=days.filter(day=>day<=end&&day+daySeconds>start);
    for(const key of archive.keys())if(!selected.includes(key))archive.delete(key);
    let loaded=0;
    for(const day of selected){
      let staged;
      for(let retry=0;;retry++){try{staged=await loadViewDay(day,start,end,controller,notify);break;}catch(e){if(e.status===409&&retry<3){controller.archiveSnapshots?.delete(day);continue;}throw e;}}
      if(controller!==archiveRequest)return;
      if(staged)archive.set(day,staged);
      notify('Kurven · '+(++loaded)+' von '+selected.length+' Tagesabschnitten geladen');if(loaded===1||loaded%16===0)draw();
    }
    if(controller!==archiveRequest)return;
    el('io-last').textContent='Letzte Verlaufsabfrage bis zum Zeichnen · '+(Date.now()-ioStart)+' ms';
    lastWindow=token;notify(selected.length?'SD-Verlauf geladen · '+(end-start>7*daySeconds?'gewichtete Mittelwerte, Min/Max und Zustandswechsel':'gespeicherte Messpunkte'):'Keine SD-Tagesdaten für diesen Zeitraum vorhanden.');draw();
  }catch(e){
    if(controller!==archiveRequest||controller.signal.aborted)return;
    failed=true;
    if(!summaryDone){totalsLoading=false;totalsError=reason(e);renderPeriodTotals();}
    notify('SD-Verlauf · '+reason(e)+' · erneuter Abruf in 5 s');
  }
  finally{
    if(controller===archiveRequest){
      archiveTimer=setTimeout(loadArchive,failed||totalsError?5000:60000);
      if(!failed){loadRoomArchive();if(!oilStarted){oilStarted=true;setTimeout(loadOilHistory,1000);}}
    }
  }
}
let analysisRequest=null;
function scheduleArchive(){
  resetAnalysis();
  clearTimeout(archiveTimer);archiveRequest?.abort();archiveRequest=null;lastWindow='';
  if(rangeTotals?.token!==selectionToken())rangeTotals=null;
  totalsLoading=true;totalsError='';renderPeriodTotals();
  for(const [day,value] of archive)if(value.hourly)archive.delete(day);
  periodSelect.disabled=Boolean(archiveDate.value);
  el('chart-custom').hidden=periodSelect.value!=='custom';el('archive-live').hidden=!archiveDate.value&&periodSelect.value!=='custom';
  archiveTimer=setTimeout(loadArchive,50);
}
archiveDate.addEventListener('change',()=>{scheduleArchive();saveChartPreferences();hideInspection();draw();});
el('archive-live').onclick=()=>{archiveDate.value='';if(periodSelect.value==='custom')periodSelect.value='86400';scheduleArchive();saveChartPreferences();draw();};
scheduleArchive();

picker.open = preferences.open === true;
function saveChartPreferences() {
  try {
    localStorage.setItem(preferencesKey, JSON.stringify({
      period: periodSelect.value, archiveDate: archiveDate.value,
      custom:customWindow?[el('chart-from').value,el('chart-until').value,el('chart-fold').value]:undefined,
      open: picker.open,
      series: series.filter(item => item.input.checked).map(item => item.key)
    }));
  } catch {}
}
picker.addEventListener('toggle', () => { if (series.length) saveChartPreferences(); });
const curveGroups=[
 ['Raumklima · Govee H5179',['room_temperature','room_humidity','room_battery']],
 ['Brenner und Heizkessel',['0x0802','0x5502','0x0842','0x088A','0x08A7','0x7574','0x0883','0x0847']],
 ['Heizkreis und Mischer',['0x080C','GPIO27','0x3906','0x3305','0x3304','0x3301','0x3302','0x3303','0x3308','0x3306','0x3307']],
 ['Warmwasser und Zirkulation',['0x0804','0x6300','GPIO4','0x0845','0x0846']],
 ['Außentemperatur',['0x0800','0x5527']]
];
function groupCurves(){
 const root=el('series-live');
 curveGroups.forEach(([name,keys],index)=>{
  const members=keys.map(k=>series.find(s=>s.archiveKey===k)).filter(Boolean);
  let group=el('curves-'+index);
  if(!members.length){group?.remove();return;}
  if(!group){
   group=document.createElement('details');group.className='series-category';
   const title=document.createElement('summary');title.textContent=name;
   const count=document.createElement('span');count.className='category-count';title.append(count);
   const grid=document.createElement('div');grid.className='series-grid';group.append(title,grid);root.append(group);
   restoreDisclosure(group,'curves-'+index,index===0);
  }
  root.append(group);
  group.querySelector('.category-count').textContent=members.filter(s=>s.input.checked).length+' / '+members.length+' ausgewählt';
  group.querySelector('.series-grid').append(...members.map(s=>s.input.closest('label')));
 });
}
function addSeries(name, unit, kind, archiveKey, getPoints, selected = false, intervalSeconds = 60) {
  const input = document.createElement('input');
  input.type = 'checkbox';
  const key = 'live:' + name;
  input.checked = Array.isArray(preferences.series) ? preferences.series.includes(key) : selected;
  input.addEventListener('change', () => {
    saveChartPreferences();
    groupCurves();scheduleArchive();draw();
  });
  const color = palette[[...archiveKey].reduce((v,c)=>(v*31+c.charCodeAt(0))>>>0,0)%palette.length];
  const label = document.createElement('label');
  label.className = 'series-option';
  label.style.setProperty('--series-color', color);
  const title = document.createElement('span'); title.className = 'series-name'; title.textContent = name;
  const suffix = document.createElement('span'); suffix.className = 'series-unit'; suffix.textContent = unit;
  label.append(input, title, suffix);
  el('series-live').append(label);
  series.push({key, name, unit, kind, archiveKey, getPoints, input, color, maxGap:Math.max(180,intervalSeconds*3+30),
    step:['binary','state','counter'].includes(kind) || ['0x5502','0x6300','0x3304','0x3305','0x3301','0x3306','0x3307'].includes(archiveKey)});
  groupCurves();
}
function counterPeriod(points,start,end,interval){
 const sorted=points.filter(p=>Number.isFinite(p[1]) && p[0]<=end).sort((a,b)=>a[0]-b[0]);
 let first=sorted.findLast(p=>p[0]<=start);
 if(!first)first=sorted.find(p=>p[0]>=start);
 if(!first)return null;
 const window=sorted.filter(p=>p[0]>=first[0]);
 if(window.length<2)return null;
 let total=0,resets=0;
 for(let i=1;i<window.length;i++){
   const delta=window[i][1]-window[i-1][1];
   if(delta>=0)total+=delta;else resets++;
 }
 const last=window.at(-1),tolerance=interval+30;
 return {value:Math.max(0,total),resets,first:first[0],last:last[0],
   incomplete:first[0]>start+tolerance || start-first[0]>tolerance || end-last[0]>tolerance};
}
function dailyCounter(result,range,singleDay,unit,digits){
 if(singleDay||!range||!(range.end-range.start>86400)||!result)return '';
 if(result.flags||result.resets||!Number.isFinite(result.value)||result.value<0)return '';
 const span=result.incomplete?result.last-result.first:range.end-range.start;
 if(!Number.isFinite(span)||span<86400)return '';
 const value=(result.value*86400/span).toLocaleString('de-DE',{maximumFractionDigits:Math.max(2,digits)});
 return 'Ø '+value+'\u00a0'+unit+' pro Tag'+(result.incomplete?' · Teilzeitraum':'');
}
function renderPeriodTotals(){
 for(const [address,id,unit,digits] of [['0x088A','period-starts','Starts',0],['0x08A7','period-hours','h',2],['0x7574','period-oil','l',3]]){
   const result=rangeTotals?.token===selectionToken()?rangeTotals.values[address]:null;
   setValue(el(id),result&&!(result.flags&1)?Number(result.value.toFixed(digits)):null,unit);
   const daily=el(id+'-daily');
   const mean=dailyCounter(result,rangeTotals,archiveDate.value,unit,digits);
   daily.hidden=!mean;daily.textContent=mean;
   daily.classList.toggle('partial',!!result?.incomplete);
   daily.title=result?.incomplete?'Je 24 Stunden zwischen erstem und letztem Zählerstand':'Je 24 Stunden im gewählten Zeitraum';
   el(id+'-note').textContent=result&&(totalsError||totalsLoading)?'Letzter Stand · '+stamp(result.last)+' · '+(totalsError||'Aktualisierung läuft'):
     totalsLoading?'Zeitraum-Summe wird ermittelt …':!result?(totalsError?totalsError+' · erneuter Abruf folgt':'Mindestens zwei gespeicherte Zählerstände nötig'):
     (result.flags&1?'Zeitliche Reihenfolge der Zählerstände prüfen · ':result.flags&2?'Unplausible Zunahme ausgelassen · ':result.resets?'Zählerabfall erkannt · positive Zunahmen · ':result.incomplete?'Teilzeitraum · ':'Zählerstände · ')+
     stamp(result.first)+' bis '+stamp(result.last);
 }
}
function displayResolution(span){
  if(span<=3600)return 60;
  if(span<=86400)return 300;
  if(span<=7*86400)return 1800;
  if(span<=30*86400)return 10800;
  return 86400;
}
function resolutionLabel(seconds){
  if(seconds<3600)return seconds/60+(seconds===60?' Minute':' Minuten');
  if(seconds<86400)return seconds/3600+(seconds===3600?' Stunde':' Stunden');
  return seconds/86400+(seconds===86400?' Tag':' Tage');
}
function displayBucket(t,width){
  if(width!==86400)return Math.floor(t/width)*width;
  // The year view groups complete Berlin calendar dates, including DST days.
  const formatter=displayBucket.formatter ||= new Intl.DateTimeFormat('en-GB',{
    timeZone:'Europe/Berlin',year:'numeric',month:'2-digit',day:'2-digit',hour:'2-digit',hourCycle:'h23'
  });
  const parts=Object.fromEntries(formatter.formatToParts(t*1000).map(p=>[p.type,p.value]));
  const utc=Date.UTC(Number(parts.year),Number(parts.month)-1,Number(parts.day))/1000;
  const offsetHour=Number(formatter.formatToParts(utc*1000).find(p=>p.type==='hour').value);
  return utc-offsetHour*3600;
}
function displayDate(t){
  const formatter=displayDate.formatter ||= new Intl.DateTimeFormat('de-DE',{
    timeZone:'Europe/Berlin',year:'numeric',month:'2-digit',day:'2-digit'
  });
  return formatter.format(t*1000);
}
function displayTrace(item,raw,resolution){
  let cut=0;
  if(item.archiveKey==='0x7574'){
    for(let i=1;i<raw.length;i++)if(raw[i][1]<raw[i-1][1])cut=i;
  }
  const source=raw.slice(cut),points=[];
  let segment=0,previous,group;
  for(const p of source){
    const sourceWidth=p[3]===true?3600:0;
    const width=(item.kind==='binary' || item.kind==='state')?1:Math.max(resolution,sourceWidth);
    const gap=item.maxGap;
    const counterDrop=previous && item.kind==='counter' && p[1]<previous[1];
    const interrupted=previous && ((p[3]?(p[4]?.from??p[0]):p[0])-previous[0]>gap || counterDrop);
    const bucket=displayBucket(p[0],width);
    const count=p[2] || 1;
    if(!group || group.bucket!==bucket || group.segment!==segment){
      if(previous && (counterDrop || (interrupted && p[0]-previous[0]>Math.max(gap,width*1.5))))segment++;
      group={bucket,segment,from:sourceWidth?(p[4]?.from ?? Math.floor(p[0]/3600)*3600):p[0],to:p[0],
        sum:0,count:0,value:p[1],width,hasGap:false,min:Infinity,max:-Infinity};
      points.push([p[0],p[1],count,width,group]);
    } else if(interrupted)group.hasGap=true;
    if(p[4]?.hasGap)group.hasGap=true;
    group.min=Math.min(group.min,p[4]?.min ?? p[1]);group.max=Math.max(group.max,p[4]?.max ?? p[1]);
    group.sum+=p[1]*count;group.count+=count;group.value=p[1];group.to=p[0];
    const view=points.at(-1);
    view[0]=p[0];view[1]=item.kind==='numeric'?group.sum/group.count:group.value;view[2]=group.count;
    previous=p;
  }
  return {...item,points,resetAt:cut?raw[cut][0]:null,omitted:cut};
}
function draw() {
  renderPeriodTotals();
  if(el('view-history')?.hidden||el('view-kurven')?.hidden)return;
  if(el('chart-range')){const w=chartWindow();el('chart-range').textContent='Berlin · '+(typeof fullStamp==='function'?fullStamp(w.start):stamp(w.start))+' bis '+(typeof fullStamp==='function'?fullStamp(w.end):stamp(w.end))+(periodSelect.value==='custom'?' · fester Ausschnitt':'');}
  const selected = series.filter(item => item.input.checked);
  el('series-count').textContent = selected.length + ' ausgewählt';
  const {start,end} = chartWindow();
  const resolution=displayResolution(end-start);
  const traces = selected.map((item, index) => {
    return {...displayTrace(item,chartPoints(item,start,end),resolution),index};
  });
  const legend = el('chart-legend');
  legend.replaceChildren();
  for (const trace of traces) {
    const li = document.createElement('li');
    li.style.color = trace.color;
    let info = trace.name;
    if (!trace.points.length) info += ' · keine Daten';
    else if (trace.kind === 'numeric') {
      const total = trace.points.reduce((n,p) => n+(p[2] || 1),0);
      const average = trace.points.reduce((sum,p) => sum+p[1]*(p[2] || 1),0)/total;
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
    for (const [, value,,,detail] of trace.points) {
      axis.min = Math.min(axis.min, value,detail.min ?? value);
      axis.max = Math.max(axis.max, value,detail.max ?? value);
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
        if(axis.min===axis.max){
          const margin=axis.key==='Starts'?2:Math.max(1,Math.abs(axis.min)*0.02);
          axis.min-=margin;axis.max+=margin;
        }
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
  const chartStart = start;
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
    ctx.fillText(end-start>60*86400?displayDate(t):stamp(t), x(t), h - 4);
  }
  for (const trace of visible) {
    const {min, max} = trace.scale;
    const y = value => bottom - (value - min) / (max - min) * (bottom - top);
    ctx.strokeStyle = ctx.fillStyle = trace.color;
    ctx.lineWidth = 2;
    ctx.setLineDash([]);
    if(trace.kind==='numeric'){ctx.globalAlpha=.35;ctx.lineWidth=1;for(const [t,,,,d] of trace.points){if(d.min<d.max){ctx.beginPath();ctx.moveTo(x(t),y(d.min));ctx.lineTo(x(t),y(d.max));ctx.stroke();}}ctx.globalAlpha=1;ctx.lineWidth=2;}
    ctx.beginPath();
    trace.points.forEach(([t, value], i) => {
      const previous = trace.points[i - 1];
      if (!previous || trace.points[i][4].segment!==previous[4].segment) {
        ctx.moveTo(x(t), y(value));
      } else {
        if (trace.step) ctx.lineTo(x(t), y(previous[1]));
        ctx.lineTo(x(t), y(value));
      }
    });
    ctx.stroke();
    ctx.setLineDash([]);
    for (let i = 0; i < trace.points.length; i++) {
      const [t, value] = trace.points[i];
      const segment=trace.points[i][4].segment;
      if ((!i || segment!==trace.points[i-1][4].segment) &&
          (i === trace.points.length-1 || segment!==trace.points[i+1][4].segment)) {
        ctx.beginPath();
        ctx.arc(x(t), y(value), 3, 0, Math.PI * 2);
        ctx.fill();
      }
    }
  }
  const notes = ['Berlin · ' + stamp(start) + ' bis ' + stamp(end)];
  if (first > start + 600) notes.push('Erste verfügbare Messung '+stamp(first)+' · der gewählte Zeitraum bleibt vollständig auf der Achse');
  if (axes.size > 1) notes.push('Jede Einheit hat ihre eigene Höhenskala');
  notes.push('Darstellung in Fenstern von '+resolutionLabel(resolution)+' · Temperaturen als Mittelwert mit Min/Max-Spanne, Zustandswechsel bleiben erhalten, Zähler als letzter Stand');
  const oil=traces.find(t=>t.archiveKey==='0x7574' && t.resetAt);
  if(oil)notes.push('Ölkurve ab Zählerabfall am '+stamp(oil.resetAt)+' · frühere Stände im JSON-Export');
  notes.push('Linien verbinden Messpunkte innerhalb ihres Abfrageintervalls. Längere Ausfälle bleiben als Lücke sichtbar');
  el('chartHint').textContent = notes.join(' · ');
  chartState = {
    visible, x, w, left, right, chartStart, end,resolution,
    times: [...new Set(visible.flatMap(trace => trace.points.map(point =>
      Math.min(end,displayBucket(point[0],resolution)+resolution/2))))].sort((a,b) => a-b)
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
  title.textContent = chartState.resolution===86400?displayDate(time):stamp(time);
  tip.replaceChildren(title);
  for (const trace of visible) {
    const [t,value,count,width,detail] = trace.points[nearestIndex(trace.points,time,point=>point[0])];
    const row = document.createElement('div');
    row.style.color = trace.color;
    const shown = display(trace.kind === 'binary' ? Boolean(value) : value, trace.unit);
    const averaged=trace.kind==='numeric' && (count>1 || width>60);
    row.textContent=trace.name+(averaged?' · Ø ('+resolutionLabel(width)+')':'')+' · '+shown;
    const when=document.createElement('small');
    when.style.cssText='display:block;color:var(--muted);margin-top:3px';
    when.textContent=averaged?count+(count===1?' Messung · ':' Messungen · ')+stamp(detail.from)+' bis '+stamp(detail.to):
      (trace.step && count>1?'Letzter Stand · ':'Messung · ')+stamp(detail.to);
    if(trace.kind==='numeric' && detail.min<detail.max)when.textContent+=' · Min '+display(detail.min,trace.unit)+' / Max '+display(detail.max,trace.unit);
    if(detail.hasGap)when.textContent+=' · Datenlücke im Fenster';
    row.append(when);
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
    const response = await deviceFetch('/api/room/history'+(hardwareState?.sd?.ready===false?'':'?recent=1'), {cache:'no-store', signal:AbortSignal.timeout(8000)});
    if (!response.ok) throw new Error();
    const data = await response.json();
    roomRows = data.rows.filter(([t])=>t<=Date.now()/1000+120).map(([t, temperature, humidity]) => [t, temperature / 100, humidity / 100]);
    el('room-storage').textContent = !data.storageReady ? 'Flash-Speicher nicht verfügbar. Neue Raumwerte bleiben im RAM.'
      : !data.clockReady ? 'Warte auf die Uhrzeit aus dem Netzwerk, bevor neue Raumwerte gespeichert werden.'
      : 'Raumverlauf im ESP32 gespeichert · etwa 24–48 Stunden bei minütlichen Messungen';
    const hardware = await deviceFetch('/api/hardware/history', {cache:'no-store', signal:AbortSignal.timeout(8000)});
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
    const response = await deviceFetch('/api/status', {cache:'no-store', signal:AbortSignal.timeout(5000)});
    if (!response.ok) throw new Error();
    const data = await response.json();
    renderStatus(data);
  } catch {
    el('status').textContent = 'ESP32 gerade nicht erreichbar · angezeigte Werte können veraltet sein';

  } finally {
    setTimeout(updateStatus, 10000);
  }
}
const hardwareCatalog=/*BUILD:heating-catalog*/[];
function registerHardwareSeries(fields){
  for(const field of fields){
    if(field.address==='0x00F8' || /^0x(?:23..|2906)$/i.test(field.address))continue;
    const getPoints=()=>hardwareRows.filter(row=>row[1]===field.id).map(row=>[row[0],row[2]]);
    const existing=series.find(s=>s.archiveKey===field.address);
    if(existing){existing.getPoints=getPoints;continue;}
    addSeries(field.name,field.unit,field.binary?'binary':field.address==='0x3301'?'state':['0x088A','0x08A7','0x7574'].includes(field.address)?'counter':'numeric',field.address,
      getPoints,['0x0802','0x080C','GPIO4'].includes(field.address),field.interval||60);
  }
}
function startLiveData() {
  addSeries('Raumtemperatur', '°C', 'numeric', 'room_temperature', () => roomRows.map(row => [row[0], row[1]]), true);
  addSeries('Govee-Batteriestand','%','numeric','room_battery',()=>[]);
  addSeries('Raumluftfeuchtigkeit', '%', 'numeric', 'room_humidity', () => roomRows.map(row => [row[0], row[2]]));
  registerHardwareSeries(hardwareCatalog);
  draw();
  refreshRoomHistory();
  updateStatus();
  refreshHardware();
}
function renderHardware(state) {
    const previousSelection=series.filter(s=>s.input.checked).map(s=>s.archiveKey).join('/');
    hardwareState = state;
    registerHardwareSeries(state.fields);
    groupCurves();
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
      if(field.address==='0x00F8' && Number.isInteger(field.value))value.textContent='0x'+field.value.toString(16).toUpperCase().padStart(4,'0');
      const age = document.createElement('small');
      age.textContent = field.devices != null ? field.devices + ' Sensor(en) erkannt'
        : field.age >= 0 ? 'Letzte gültige Antwort vor ' + duration(field.age) : field.state==='communication_error' ? 'Kommunikationsfehler · erneute Abfrage folgt' : 'Noch nicht abgefragt';
      if(field.value==null && field.age>=0)age.textContent="Veraltet · letzte Messung vor "+duration(field.age);
      card.append(age);
      cards.append(card);
    }
    hardwareFieldsAdded = true;
    const byAddress = address => state.fields.find(field => field.address === address);
    for (const [id, address] of [['flow','0x080C'], ['outside','0x0800'],
        ['returnTemp','GPIO4'], ['probe2','GPIO27'], ['starts','0x088A'], ['runtime','0x08A7']]) {
      const field = byAddress(address);
      el(id).closest('.card').hidden = !field && h.profile_known;
      if (field) {setValue(el(id), field.value, field.unit);if(field.value==null)el(id).parentElement.querySelector('.value-note').textContent=field.state==='communication_error'?'Kommunikationsfehler':'Noch nicht abgefragt';}
    }
    const burner = byAddress('0x0842');
    el('burner').closest('.card').hidden=!burner && h.profile_known;
    setValue(el('burner'), burner?.value == null ? null : Boolean(burner.value));
    const runtime=byAddress('0x08A7');
    liveRuntimeSample=runtime?.value!=null&&runtime.age>=0?{value:runtime.value,at:Math.floor(Date.now()/1000)-runtime.age}:null;
    showOil();
    if(previousSelection!==series.filter(s=>s.input.checked).map(s=>s.archiveKey).join('/'))scheduleArchive();
    draw();
}
async function refreshHardware() {

  try {
    // Refresh metadata too: a profile may be identified after WebSocket startup.
    const [stateResponse, historyResponse] = await Promise.all([
      deviceFetch('/api/hardware', {cache:'no-store', signal:AbortSignal.timeout(8000)}),
      deviceFetch('/api/hardware/history', {cache:'no-store', signal:AbortSignal.timeout(8000)})
    ]);
    if (!stateResponse.ok || !historyResponse.ok) throw new Error();
    const state = await stateResponse.json();
    hardwareRows = (await historyResponse.json()).rows;
    renderHardware(state);
  } catch {
    el('hardware-status').textContent = 'Hardwarestatus gerade nicht abrufbar · angezeigte Werte können veraltet sein';
  } finally {
    setTimeout(refreshHardware, 30000);
  }
}
function unpackDay(data,date){
  const b=new Uint8Array(data),end=b.length-8;
  if(end<=0)throw Error('Paket zu kurz');
  const footer=new DataView(data,end),size=footer.getUint32(0,true);
  if(!size||size>16777216)throw Error('Dateigröße ungültig');
  const out=new Uint8Array(size),dict=[],stamp=new TextEncoder().encode(date+'T00:00:00Z');
  let i=0,pos=0,t=0;
  const fail=()=>{throw Error('Archivpaket beschädigt');};
  function pair(at,n){stamp[at]=48+Math.floor(n/10);stamp[at+1]=48+n%10;}
  while(i<end){
    const tag=b[i++];
    if(tag===255){
      const n=b[i++]+1;if(i+n>end)fail();
      out.set(b.subarray(i,i+n),pos);pos+=n;i+=n;continue;
    }
    let id=tag&63;const d=b[i++];
    if(tag>240||(tag<128&&id>=40))fail();
    if(d===255){t=b[i]|(b[i+1]<<8)|(b[i+2]<<16);i+=3;}else t+=d;
    if(t>=86400)fail();
    if(tag===240){
      id=40+b[i++];const n=b[i++];
      if(id>151||n>64||i+n>end)fail();
      dict[id]=b.subarray(i,i+n);i+=n;
    }else if(tag>=128)id=40+tag-128;
    else if(tag&64){
      const old=dict[id]||new Uint8Array(0),a=b[i++],z=b[i++],n=b[i++];
      if(a+z>old.length||a+z+n>64||i+n>end)fail();
      const tail=new Uint8Array(a+n+z);
      tail.set(old.subarray(0,a));tail.set(b.subarray(i,i+n),a);
      tail.set(old.subarray(old.length-z),a+n);dict[id]=tail;i+=n;
    }
    if(!dict[id])fail();
    pair(11,Math.floor(t/3600));pair(14,Math.floor(t/60)%60);pair(17,t%60);
    out.set(stamp,pos);pos+=20;out.set(dict[id],pos);pos+=dict[id].length;
  }
  if(i!==end||pos!==size)fail();
  const crc=new Uint32Array(256);
  for(let j=0;j<256;j++){let v=j;for(let k=0;k<8;k++)v=(v>>>1)^((v&1)?0xedb88320:0);crc[j]=v;}
  let check=0xffffffff;
  for(let j=0;j<size;j++)check=(check>>>8)^crc[(check^out[j])&255];
  if((~check>>>0)!==footer.getUint32(4,true))fail();
  return out;
}
async function requestPackedDay(date,signal,progress,cachedOnly=false){
  let retries=0;
  for(let n=0;n<100;n++){
    signal.throwIfAborted();
    let res;
    try{
      res=await deviceFetch('/api/export?date='+date+'&packed=1'+(cachedOnly?'&cached=1':''),{cache:'no-store',signal});
      if(res.status===200)return unpackDay(await res.arrayBuffer(),date);
      if(res.status===503)throw Error('SD belegt');
    }catch(error){
      if(signal.aborted||cachedOnly||retries++>=3)throw error;
      await new Promise(resolve=>setTimeout(resolve,500*retries));continue;
    }
    if(cachedOnly)throw Error('Kein Tagespaket');
    if(res.status!==202)throw Error('Originalabruf erforderlich');
    progress((await res.json()).percent);
    await new Promise(resolve=>setTimeout(resolve,750));
  }
  throw Error('Zeitlimit');
}
const exportDate = el('export-date');
el('export-link').onclick=async event=>{
  const date=exportDate.value;
  if(event.ctrlKey||event.metaKey||event.shiftKey||!date||date>=new Date().toISOString().slice(0,10))return;
  event.preventDefault();
  const link=el('export-link'),status=el('csv-progress'),original=link.href;
  if(link.getAttribute('aria-busy')==='true')return;
  link.setAttribute('aria-busy','true');status.textContent='Tagesdatei wird geladen …';
  const save=url=>{const a=document.createElement('a');a.href=url;a.download='heizung-'+date+'.csv';a.click();};
  try{
    const bytes=await requestPackedDay(date,AbortSignal.timeout(90000),p=>status.textContent='Einmalige Vorbereitung · '+p+' %');
    const url=URL.createObjectURL(new Blob([bytes],{type:'text/csv'}));
    save(url);setTimeout(()=>URL.revokeObjectURL(url),60000);
    status.textContent='CSV geprüft · '+bytes.length.toLocaleString('de-DE')+' Bytes';
  }catch(e){status.textContent='Direkter CSV-Download vom ESP gestartet';save(original);}
  finally{link.removeAttribute('aria-busy');}
};
exportDate.value = new Date().toISOString().slice(0,10);
function updateExportLink() {
  el('export-link').href = '/api/export?date=' + encodeURIComponent(exportDate.value);
}
exportDate.addEventListener('change', updateExportLink);
updateExportLink();
periodSelect.addEventListener('change', () => {
  if(periodSelect.value==='custom' && !customWindow){try{customWindow=parseChartRange(el('chart-from').value,el('chart-until').value,el('chart-fold').value);}catch{}}
  scheduleArchive();
  saveChartPreferences();
  hideInspection();
  draw();
});
window.addEventListener('resize', draw);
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
    const response = await deviceFetch('/api/room', {cache:'no-store', signal:AbortSignal.timeout(5000)});
    if (!response.ok) throw new Error();
    const room = await response.json();
    renderRoom(room);
  } catch {
    el('room-status').textContent = 'ESP32 nicht erreichbar · angezeigte Werte können veraltet sein';
  } finally {
    setTimeout(refreshRoom, 10000);
  }
}
let lastDiagnosis=0;
function renderDiagnostics(data) {
  const alerts=data.checks.filter(c=>c.state==='error'&&['SD-Aufzeichnung','Govee-Verlauf im internen Flash'].includes(c.name));
  const banner=el('logging-alert');
  banner.textContent=alerts.map(c=>c.name+' · '+c.message).join(' ');
  banner.hidden=!alerts.length;
  lastDiagnosis=Date.now();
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
    if (realtimeHealthy() && Date.now()-lastDiagnosis<10000) return;
    const previous=lastDiagnosis;
    const response = await deviceFetch('/api/diagnostics', {cache:'no-store', signal:AbortSignal.timeout(5000)});
    if (!response.ok) throw new Error();
    const data = await response.json();
    if(previous===lastDiagnosis)renderDiagnostics(data);
  } catch {
    if(Date.now()-lastDiagnosis<10000)return;
    summary.textContent = 'Gerätestatus nicht erreichbar · Prüfung wiederholt sich automatisch';
    summary.className = 'check-error';
    el('checks-updated').textContent = 'Die angezeigten Prüfergebnisse können veraltet sein.';
  } finally {
    setTimeout(refreshDiagnostics, 2000);
  }
}

for (const id of ['health-details']) {
  try { el(id).open = localStorage.getItem('heizungsmonitor.' + id) === 'true'; } catch {}
  el(id).addEventListener('toggle', () => { try { localStorage.setItem('heizungsmonitor.' + id, el(id).open); } catch {} });
}
let socket, socketRetry, socketDelay = 1000, lastPushAt = 0;
const realtimeHealthy = () => socket?.readyState === WebSocket.OPEN && Date.now() - lastPushAt < 12000;
function connectRealtime() {
  clearTimeout(socketRetry);
  try { socket = new WebSocket('ws://' + location.hostname + ':81/'); }
  catch { scheduleSocketRetry(); return; }
  const opened=Date.now(),current=socket;
  setTimeout(()=>{if(socket===current && lastPushAt<opened && current.readyState<2)current.close();},20000);
  socket.onmessage = event => {
    try {
      const packet = JSON.parse(event.data);
      lastPushAt = Date.now(); socketDelay = 1000;
      el('connection-badge').textContent = 'LIVE · WEBSOCKET';
      el('connection-badge').className = 'badge';
      if (packet.type === 'diagnostics') renderDiagnostics(packet.data);
      if (packet.type === 'live') {
        renderChip(packet.chipTempC);
        renderStatus(packet); renderRoom(packet.room);
        const point = packet.room.point;
        if (point?.[0] && point[0]<=Date.now()/1000+120 && (!roomRows.length || point[0] > roomRows.at(-1)[0])) {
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
  const response = await deviceFetch('/api/sd/' + action, {
    method:'POST', headers:{...authHeaders(),'X-Heizungsmonitor':'sd-format', 'Content-Type':'application/x-www-form-urlencoded'},
    body:new URLSearchParams({...token?{token}:{},confirmation:el("format-word").value}), cache:'no-store', signal:AbortSignal.timeout(15000)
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
  if(el('format-word').value!=='FORMATIEREN'){el('format-status').textContent='Bitte FORMATIEREN eingeben.';return;}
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
let sdProbeTimer;
async function refreshSdProbe() {
  clearTimeout(sdProbeTimer);
  let again = 15000;
  try {
    const response = await deviceFetch('/api/sd/diagnose', {cache:'no-store', signal:AbortSignal.timeout(8000)});
    if (!response.ok) throw new Error();
    const data = await response.json();
    el('probe-sd').disabled = data.busy;
    el('probe-status').textContent = data.message;
    if (data.state === 'running') again = 1000;
    const list = el('probe-results'); list.replaceChildren();
    for (const test of data.results) {
      const row = document.createElement('li');
      const clock = (test.hz / 1e6).toLocaleString('de-DE') + ' MHz Datentakt';
      row.textContent = clock + ' · ' + test.stage + (test.readable
        ? ' · ' + (test.bytes / 1e9).toLocaleString('de-DE', {maximumFractionDigits:1}) + ' GB · ' + test.filesystem
        : ' · ' + test.errorName + ' (' + test.error + ') · Antwort ' + test.response);
      row.className = test.readable ? 'check-ok' : 'check-error';
      list.append(row);
    }
  } catch { el('probe-status').textContent = 'Kartentest gerade nicht abrufbar.'; }
  finally { sdProbeTimer = setTimeout(refreshSdProbe, again); }
}
el('probe-sd').addEventListener('click', async () => {
  el('probe-sd').disabled = true;
  try { await sdRequest('diagnose'); await refreshSdProbe(); }
  catch (error) { el('probe-status').textContent = error.message; el('probe-sd').disabled = false; }
});
let sdStatusTimer;
let sdWasBusy = false;
async function refreshSdStatus(preserveMessage = false) {
  clearTimeout(sdStatusTimer);
  try {
    const response = await deviceFetch('/api/sd/status', {cache:'no-store', signal:AbortSignal.timeout(8000)});
    if (!response.ok) throw new Error();
    const state = await response.json();
    el('format-sd').disabled = state.busy || sdDialogOpen;
    const completed = sdWasBusy && !state.busy;
    sdWasBusy = state.busy;
    if ((!sdDialogOpen && !preserveMessage && (completed || state.state !== 'idle' || !el('format-status').textContent)) || state.busy) {
      el('format-status').dataset.state = state.state;
      el('format-status').textContent = state.message + (state.state === 'running' ? ' · ' + state.writtenSectors.toLocaleString('de-DE') + ' Sektoren geschrieben' : '');
    }
  } catch { if (!sdDialogOpen) el('format-sd').disabled = false; }
  finally { sdStatusTimer = setTimeout(refreshSdStatus, 2000); }
}
connectRealtime();
refreshSdStatus();
refreshSdProbe();

startLiveData();
refreshRoom();
refreshDiagnostics();


const catalog=[["A0","0x27A0","Fernbedienung · A1","0",null],["A2","0x27A2","Vorrang der Speicherladung · A1","2",null],["A3","0x27A3","Frostschutzgrenze · A1","2",null],["A4","0x27A4","KeineFrostschutzfunktionA1M1 · A1","0",null],["A5","0x27A5","Sparschaltung nach Außentemperatur · A1","5",null],["A6","0x27A6","Erweiterte Sparschaltung · A1","36",null],["A7","0x27A7","Mischersparfunktion · A1","0",null],["A9","0x27A9","Pumpenstillstand bei Absenkung · A1","0",null],["B0","0x27B0","RaumaufschaltungA1M1 · A1","0",null],["B2","0x27B2","RaumeinflussA1M1 · A1","8",null],["B5","0x27B5","RaumSommerspar_GWGA1M1 · A1","0",null],["B6","0x27B6","SchnellkorrekturA1M1 · A1","0",null],["B7","0x27B7","EinschaltoptimierungA1M1 · A1","0",null],["B8","0x27B8","AufheizgradientA1M1 · A1","10",null],["B9","0x27B9","LernenEinschaltA1M1 · A1","0",null],["C0","0x27C0","AusschaltoptimierungA1M1 · A1","0",null],["C1","0x27C1","AbsenkzeitA1M1 · A1",null,null],["C2","0x27C2","LernenAusschaltA1M1 · A1","0",null],["C5","0x27C5","Mindestvorlauftemperatur · A1","20",null],["C8","0x27C8","BegrenzungRaumeinflussA1M1 · A1","31",null],["D5","0x27D5","WirkungExtBA_UmschaltungA1M1 · A1","0",null],["E1","0x27E1","OffsetRT_SolltemperaturA1M1 · A1","1",null],["E2","0x27E2","RT_KorrekturFernbedienungA1M1 · A1","50",null],["E5","0x27E5","Erkennung drehzahlgeregelter Pumpe · A1","0",null],["E6","0x27E6","DPumpeMaxDrehzahlA1M1 · A1","100",null],["E7","0x27E7","DPumpeMinDrehzahlA1M1 · A1","20",null],["E8","0x27E8","DPumpeDrehzahlNebenbetriebA1M1 · A1","0",null],["E9","0x27E9","DPumpeMinDrehzahlReduziertA1M1 · A1","20",null],["F2","0x27F2","Dauer des Partybetriebs · A1","0",null],["F8","0x27F8","StartModTRSollredA1 · A1","-5",null],["F9","0x27F9","EndeModTRSollredA1 · A1","-14",null],["FA","0x27FA","UeberhoehungVTSollA1 · A1","20",null],["FB","0x27FB","DauerUeberhoehungVTSollA1 · A1",null,null],["A0","0x37A0","Fernbedienung · M2","0","0"],["A2","0x37A2","Vorrang der Speicherladung · M2","2","1"],["A3","0x37A3","Frostschutzgrenze · M2","2","2"],["A4","0x37A4","KeineFrostschutzfunktionM2 · M2","0",null],["A5","0x37A5","Sparschaltung nach Außentemperatur · M2","5","5"],["A6","0x37A6","Erweiterte Sparschaltung · M2","36","17"],["A7","0x37A7","Mischersparfunktion · M2","0","1"],["A9","0x37A9","Pumpenstillstand bei Absenkung · M2","0","0"],["B0","0x37B0","RaumaufschaltungM2 · M2","0",null],["B2","0x37B2","RaumeinflussM2 · M2","8",null],["B5","0x37B5","RaumSommerspar_GWGM2 · M2","0",null],["B6","0x37B6","SchnellkorrekturM2 · M2","0",null],["B7","0x37B7","EinschaltoptimierungM2 · M2","0",null],["B8","0x37B8","AufheizgradientM2 · M2","10",null],["B9","0x37B9","LernenEinschaltM2 · M2","0",null],["C0","0x37C0","AusschaltoptimierungM2 · M2","0",null],["C1","0x37C1","AbsenkzeitM2 · M2",null,null],["C2","0x37C2","LernenAusschaltM2 · M2","0",null],["C4","0x37C4","Regelverhalten des Mischers · M2","1","1"],["C5","0x37C5","Mindestvorlauftemperatur · M2","20","20"],["C6","0x37C6","Maximalvorlauftemperatur · M2",null,"65"],["C7","0x37C7","KonfOptmierteMischerregelungM2 · M2","0",null],["C8","0x37C8","BegrenzungRaumeinflussM2 · M2","31",null],["C9","0x37C9","OptMiRegMitAufheizphaseM2 · M2","0",null],["D5","0x37D5","WirkungExtBA_UmschaltungM2 · M2","0",null],["E1","0x37E1","OffsetRT_SolltemperaturM2 · M2","1",null],["E2","0x37E2","RT_KorrekturFernbedienungM2 · M2","50",null],["E5","0x37E5","Erkennung drehzahlgeregelter Pumpe · M2","0","0"],["E6","0x37E6","DPumpeMaxDrehzahlM2 · M2","100",null],["E7","0x37E7","DPumpeMinDrehzahlM2 · M2","20",null],["E8","0x37E8","DPumpeDrehzahlNebenbetriebM2 · M2","0",null],["E9","0x37E9","DPumpeMinDrehzahlReduziertM2 · M2","20",null],["F1","0x37F1","Temperaturprogramm · M2","0","0"],["F2","0x37F2","Dauer des Partybetriebs · M2","0","0"],["F8","0x37F8","StartModTRSollredM2 · M2","-5",null],["F9","0x37F9","EndeModTRSollredM2 · M2","-14",null],["FA","0x37FA","UeberhoehungVTSollM2 · M2","20",null],["FB","0x37FB","DauerUeberhoehungVTSollM2 · M2",null,null],["02","0x5702","Brennertyp","0","0"],["03","0x5703","Öl- oder Gasbetrieb","0","0"],["04","0x5704","Schalthysterese des Kessels","0","1"],["05","0x5705","Kesseltemperaturdifferenz","8","5"],["06","0x5706","Maximale Kesseltemperatur","85","85"],["10","0x5710","ZuschaltintegralHeizbetrieb","20",null],["11","0x5711","ZuschaltintegralSpeicherladung","20",null],["12","0x5712","Abschaltintegral","20",null],["13","0x5713","Ausschaltdifferenz","6",null],["15","0x5715","LaufzeitStellantriebBrenner","15",null],["16","0x5716","OffsetModBrenner","6",null],["17","0x5717","KrModBrenner","12",null],["18","0x5718","TnModBrenner","300",null],["1A","0x571A","AnfoptModBrenner","6",null],["1C","0x571C","StartverzoegerungBrenner","120",null],["1F","0x571F","Abgastemperatur für Wartung","0","0"],["21","0x5721","Brennerstunden für Wartung","0","0"],["23","0x5723","Wartungsintervall","0","0"],["24","0x5724","Wartungsanzeige","0","0"],["26","0x5726","Verbrauch Brennerstufe 1",null,"25"],["28","0x5728","Intervallzündung","0","0"],["29","0x5729","VerbrauchBrenner2",null,null],["32","0x5732","KonfKT_SolltemperaturExtern","70",null],["33","0x5733","BrenneranforderungExtern","0",null],["55","0x6755","Regelverfahren der Speicherladung","0","1"],["56","0x6756","Einstellbereich Warmwasser-Sollwert","0","0"],["58","0x6758","Zweiter Warmwasser-Sollwert","0","0"],["59","0x6759","Einschaltdifferenz der Speicherladung","0","6"],["60","0x6760","Kesselüberhöhung bei Speicherladung","20","20"],["61","0x6761","Einschalten der Speicherladepumpe","0","0"],["62","0x6762","Nachlauf der Speicherladepumpe","10","10"],["64","0x6764","Warmwasser bei Partybetrieb","2","2"],["66","0x6766","Zugriff auf Warmwasser-Sollwert","4","0"],["67","0x6767","WW_Soll3","40",null],["70","0x6770","Relaisausgang der Zirkulationspumpe","0","0"],["71","0x6771","Zirkulation bei erstem Warmwasser-Sollwert","0","0"],["72","0x6772","Zirkulation bei zweitem Warmwasser-Sollwert","0","0"],["73","0x6773","Einschaltintervall der Zirkulationspumpe","0","5"],["74","0x6774","ZPumpeKurzzeit","5",null],["75","0x6775","Zirkulationspumpe im Sparbetrieb","0","0"],["00","0x7700","Anlagenschema","1","4"],["54","0x7754","Solar_Info","0",null],["7C","0x777C","ResetRegelung","0",null],["7F","0x777F","Ein- oder Mehrfamilienhaus","1","1"],["80","0x7780","Verzögerung der Störmeldung",null,"1"],["81","0x7781","Uhrfunktion","1","1"],["82","0x7782","Monat der Sommerzeitumstellung","3","3"],["83","0x7783","Woche der Sommerzeitumstellung","5","5"],["84","0x7784","Wochentag der Sommerzeitumstellung","7","7"],["85","0x7785","Monat der Winterzeitumstellung","10","10"],["86","0x7786","Woche der Winterzeitumstellung","5","5"],["87","0x7787","Wochentag der Winterzeitumstellung","7","7"],["88","0x7788","CelsiusFahrenheit","0",null],["89","0x7789","Teilnehmerkennung am KM-BUS","1","1"],["8A","0x778A","Anzeigebedingungen für Codierungen","175","175"],["8E","0x778E","Zugriff auf Störmeldungen","4","4"],["90","0x7790","Zeitkonstante der Außentemperatur",null,"10"],["92","0x7792","Erweiterungsmodul M4","0","0"],["93","0x7793","Wartungsanzeige im Speicherbetrieb","0","0"],["94","0x7794","Erkennung Anschlusserweiterung","0","0"],["95","0x7795","Erkennung Kommunikationsmodul","0","0"],["9D","0x779D","KennungKAE0_10V","0",null]];
const serviceTime=t=>t?new Date(t*1000).toLocaleString('de-DE',{timeZone:'Europe/Berlin'}):'–';
const utcIso=t=>new Date(t*1000).toISOString().replace('.000Z','Z');
function exportRange(selection,now,from,through){
  if(selection==='all')return [0,now+1];
  if(selection==='previous'){
    const year=new Date(now*1000).getUTCFullYear();
    return [Date.UTC(year-1,0,1)/1000,Date.UTC(year,0,1)/1000];
  }
  if(selection==='custom'){
    const a=Date.parse(from+'T00:00:00Z')/1000,b=Date.parse(through+'T00:00:00Z')/1000+86400;
    if(!Number.isFinite(a+b) || b<=a)throw Error('Bitte gültiges Anfangs- und Enddatum wählen.');
    return [a,b];
  }
  return [now-Number(selection)*86400,now+1];
}
function settingsTimeline(files,start,end){
  const observations=new Map(),snapshots=[];
  for(const {name,saved,doc} of files){
    if(!Array.isArray(doc.addresses) || !Array.isArray(doc.values) || doc.addresses.length!==doc.values.length)throw Error('Codierstand unlesbar: '+name);
    const readings=[];let touches=false;
    doc.addresses.forEach((addr,i)=>{
      const address='0x'+addr.toString(16).toUpperCase().padStart(4,'0'),[v,t]=doc.values[i];
      readings.push([address,v,t?utcIso(t):null]);
      if(v===null || !Number.isFinite(v) || !Number.isFinite(t) || t<=0 || t>=end)return;
      touches ||= t>=start;
      const key=doc.profile+'/'+doc.revision+'/'+address;
      if(!observations.has(key))observations.set(key,[]);
      observations.get(key).push({profile:doc.profile,revision:doc.revision,address,value:v,t,file:name});
    });
    if(touches || (saved>=start && saved<end))snapshots.push({file:name,saved_utc:utcIso(saved),profile:doc.profile,revision:doc.revision,readings});
  }
  const baseline=[],changes=[];
  for(const items of observations.values()){
    items.sort((a,b)=>a.t-b.t);
    let prev;
    for(const item of items){
      if(item.t>=start && prev && prev.value!==item.value){
        changes.push({profile:item.profile,revision:item.revision,address:item.address,old_value:prev.value,new_value:item.value,
          last_observed_old_utc:utcIso(prev.t),first_observed_new_utc:utcIso(item.t),old_file:prev.file,new_file:item.file});
      }
      prev=item;
    }
    const before=items.filter(v=>v.t<start).at(-1);
    if(before)baseline.push({profile:before.profile,revision:before.revision,address:before.address,value:before.value,observed_utc:utcIso(before.t),file:before.file});
  }
  changes.sort((a,b)=>a.first_observed_new_utc.localeCompare(b.first_observed_new_utc));
  return {last_observations_before_range:baseline,snapshot_columns:['address','raw_value','observed_utc'],snapshots,observed_changes:changes};
}
async function exportRead(url,signal,type='json',optional=false,progress){
  const started=Date.now();
  const file=url.match(/[?&](?:name|date|boot)=([^&]+)/)?.[1];
  const label=file?(url.includes('boot=')?'boot-'+file+'.csv':file):url.split('?')[0];
  for(let attempt=0;;attempt++){
    signal.throwIfAborted();
    const c=new AbortController(),cancel=()=>c.abort();
    signal.addEventListener('abort',cancel,{once:true});
    const timeout=setTimeout(cancel,20000);
    try{
      const res=await deviceFetch(url,{cache:'no-store',signal:c.signal});
      if(optional && res.status===404)return null;
      if(!res.ok){
        const detail=(await res.text()).trim().slice(0,120);
        const wait=Number(res.headers.get('Retry-After'));
        throw Object.assign(Error(label+' · HTTP '+res.status+(detail?' · '+detail:'')),
          {status:res.status,retryMs:wait>0?Math.min(wait*1000,4000):0});
      }
      return await res[type]();
    }catch(e){
      signal.throwIfAborted();
      const busy=e.status===503 || e.status===429;
      if(e.status && e.status<500 && !busy)throw e;
      const offline=!e.status && (e.name==='TypeError'||c.signal.aborted);
      if(attempt>=(busy?7:offline&&progress?20:2) || Date.now()-started>=90000){
        if(offline)throw Error(label+' · ESP im Netzwerk nicht erreichbar');
        if(e.status)throw e;
        throw Error(label+' · '+(c.signal.aborted?'Zeitüberschreitung':e.message));
      }
      if(progress)progress(label+' · '+(offline?'Verbindung unterbrochen':'Abruf verzögert')+' · erneuter Versuch '+(attempt+1));
      const ms=Math.max(e.retryMs||0,Math.min(4000,500*2**attempt));
      await new Promise((resolve,reject)=>{
        const stop=()=>{clearTimeout(timer);reject(signal.reason);};
        const timer=setTimeout(()=>{signal.removeEventListener('abort',stop);resolve();},ms);
        signal.addEventListener('abort',stop,{once:true});
      });
    }finally{clearTimeout(timeout);signal.removeEventListener('abort',cancel);}
  }
}
function tankJournal(text){
 if(!text)return [];
 if(!text.endsWith('\n'))throw Error('Tankbuch unvollständig. Bitte SD-Datei prüfen.');
 return text.trimEnd().split('\n').map((line,i)=>{
   const [saved,at,kind,a,b,c]=line.split(',').map(Number);
   if(!/^\d+(,\d+){5}$/.test(line)||![saved,at,kind,a,b,c].every(x=>Number.isSafeInteger(x)&&x<=4294967295)||kind<1||kind>7||(kind===7&&(a>10000||b||c))||at<946684800||at>saved+90)throw Error('Tankbuch prüfen · Zeile '+(i+1));
   const e={id:i+1,saved_at_s:saved,effective_at_s:at,type:['','config','gauge','delivery','void','stock','price','model'][kind]};
   if(kind===1)Object.assign(e,{nominal_l:a,usable_l:b,warning_percent:c/100});
   if(kind===2)Object.assign(e,{percent:a/100,usable_l:b,litres:a*b/10000});
   if(kind===3)Object.assign(e,{litres:a/10,total_eur:b?b/100:null});
   if(kind===4)e.void_id=a;
   if(kind===5)e.litres=a/10;
   if(kind===6)e.eur_per_l=a?a/10000:null;
   if(kind===7)Object.assign(e,{source:a?'burner_hours':'controller',litres_per_hour:a?a/100:null});
   return e;
 });
}
async function fileInventory(signal,progress){
  const inventory=new Map();
  let cursor=0;
  do{const page=await exportRead('/api/sd/inventory?skip='+cursor,signal,'json',false,progress);
    if(!cursor)inventory.firmware=page.version;
    for(const [name,size] of page.files)inventory.set(name,size);
    cursor=page.next;
  }while(cursor!==null);
  return inventory;
}
async function exportAnalysis(start,end,signal,write,progress,csv=false,source=''){
  const get=(url,type,optional)=>exportRead(url,signal,type,optional,progress);
  progress('SD-Verzeichnis');
  const inventory=await fileInventory(signal,progress);
  const hardware=csv?{fields:[]}:await get('/api/hardware');
  const days=Array.from(inventory).filter(([f])=>/^\d{4}-\d\d-\d\d\.csv$/.test(f))
    .map(([f,size])=>[Date.parse(f.slice(0,10)+'T00:00:00Z')/1000,size])
    .filter(([t])=>t<end&&t+daySeconds>start).sort((a,b)=>a[0]-b[0]);
  const codes=[],jobs=days.map(([t,size])=>{
    const date=utcIso(t).slice(0,10);return {file:date+'.csv',size,query:'date='+date,basis:'utc'};
  });
  for(const [name,size] of inventory){
    const matched=/^(codes|boot)-(\d+)\.(json|csv)$/.exec(name);
    if(!matched)continue;
    const id=Number(matched[2]);
    if(matched[1]==='codes'){
      // A stand can be saved later than its individual readings.
      if(!csv)codes.push({name,saved:id,doc:await get('/api/sd/document?name='+name)});
    }else{
      const anchorName='clock-'+id+'.json';
      const anchor=inventory.has(anchorName)?await get('/api/sd/document?name='+anchorName):null;
      if(anchor && (anchor.boot!==id || !Number.isFinite(anchor.utc_epoch_s) || !Number.isFinite(anchor.uptime_s)))throw Error('Ungültiger Zeitanker: '+anchorName);
      if(anchor && anchor.utc_epoch_s-anchor.uptime_s>=end)continue;
      jobs.push({file:name,size,query:'boot='+id,basis:anchor?'reconstructed_from_boot_anchor':'unassigned_boot',anchor});
    }
  }
  const backup=source&&source!=='govee'?null:await get('/api/sd/room-backup','arrayBuffer',true);
  const roomFallback=new Map((backup?decodeRoomBackup(backup):[]).filter(p=>p[0]>=start && p[0]<end).map(([t,c,h])=>[t,{room_temperature:c,room_humidity:h}]));
  const meta={schema:'kw2-heating-archive/1',exported_utc:utcIso(Math.floor(Date.now()/1000)),
    range:{from_inclusive_utc:utcIso(start),until_exclusive_utc:utcIso(end)},display_timezone:'Europe/Berlin',
    simulation_events:{source:'control_sim',meaning:'Nur validierter Entwurf, keine Übertragung an die Regelung',value:'angefragter Wert',offset_column:'zuletzt bekannter alter Wert, sonst leer'},
    installation:{controller:'Vitotronic 200 KW2',boiler:'Vitola 200',burner:'Vitoflame 22 kW',storage:'Vitocell 100 CHA 160 l',room_sensor:'Govee H5179'},
    exporting_firmware:inventory.firmware||null,
    manual_reference_settings:{provenance:'Manuell mitgeteilte Anlagenreferenz, Aktivierungszeit unbekannt.',room_normal_C:20,room_reduced_C:16,hot_water_C:60,
      heating_curve_slope:1.4,heating_curve_level_K:0,schedule_timezone:'Europe/Berlin',
      heating_mon_fri:['05:30–08:00','15:00–21:30'],heating_sat_sun:['08:30–21:30'],hot_water_daily:['05:00–21:30'],circulation_daily:['05:00–21:30']},
    measurement_columns:['utc','source','metric','value','unit','boot_uptime_s'],
    metric_dictionary:hardware.fields.map(f=>({key:f.address.startsWith('GPIO')?'probe_gpio'+f.address.slice(4):f.address,name:f.name,unit:f.unit,binary:f.binary})),
    schedule_encoding:{key:'plan_AAAA_pN',meaning:'AAAA = hex Optolink address, N=phase 1..4. raw_pair is two bytes: high byte=start, low byte=end. 0xffff=disabled. Each time byte: hour=byte>>3, minute=(byte&7)*10. Controller local wall time; no UTC conversion. Bases: A1 2000, M2 3000, WW 2100, circulation 2200; Monday +0, each following day +8. Repeated reads are observations; local drafts never appear as live measurements.'},
    other_metrics:{room_temperature:'Govee Raumtemperatur (degC)',room_humidity:'relative Feuchte (%)',room_battery:'Govee Batterie (%)',
      control_sim:'Geprüfter Browserentwurf. Nicht an die Heizung übertragen, keine aktive Einstellung.',control_sim_before:'Zum Simulationszeitpunkt zuletzt gelesener Gerätewert. Keine Änderung und keine Fühlerkalibrierung.',
      calibration:'Angewandter Offset (K) des gleichzeitigen Rohrfühlerwerts. Rohwert = Messwert minus Offset. Ohne Offsetzeile ist die historische Korrektur unbekannt.',
      calibration_event:'Vom Nutzer gespeicherter Fühleroffset (K), gültig ab der folgenden Wandlung.',
      monitor:'burner_rate_lph ist die eingestellte Annahme in l/h, kein gemessener Verbrauch. Bei konfiguriertem Durchsatz auch zum Zeitstempel des Brennerstundenzählers protokolliert.',
      system:'reset_reason = ESP-IDF Reset-Code; kw_responding,sd_ready,wifi_connected = 0/1; ble_start_failed = 1 bei Fehler.'},
    coding_dictionary:catalog.map(([code,address,description,factory,ref])=>({code,address,description,factory,factory_profile:'V200KW2_6',manual_reference_2026_11_26:ref})),
    analysis_notes:['Codierwerte sind Rohwerte. null = nicht ausgelesen. Manuelle Referenz und Werkvorgabe sind keine Messung.',
      'Ein Codierstand wird beim Speichern archiviert. Ohne Auslesung ist der tatsächliche Änderungszeitpunkt unbekannt. Zwischenstände können fehlen.',
      'Vergleiche Messungen vor last_observed_old_utc und nach first_observed_new_utc. Ein zeitlicher Zusammenhang beweist keine Ursache.',
      'Unveränderte wiederholte Werte sind Beobachtungen. Fehlende Messungen sind keine Nullwerte. Zählerdifferenzen nur innerhalb plausibler Abschnitte auswerten.',
      'unassigned_boot: Keine Kalenderzeit bestimmbar. Diese separaten Dateien gehören möglicherweise nicht zum Zeitraum. reconstructed_from_boot_anchor: UTC aus Startzeit und Laufzeit geschätzt.',
      'sd_room_backup enthält frühere Flash-Messungen auf SD nur für Quellen/Zeitpunkte, für die eine Tages- oder zuordenbare Startdatei keinen Wert liefert.'],
    settings:settingsTimeline(codes,start,end),available_daily_files:days.map(([t])=>utcIso(t).slice(0,10))};
  if(!csv&&inventory.has('tank-v1.csv')){
    const journal=await get('/api/tank','text');
    meta.tank={schema:2,unit:'litres of usable fuel',time:'Unix seconds UTC',currency:'EUR',
      interpretation:'Events effective before range end, including prior context. Apply void_id exclusions, then sort by effective_at_s and id. Last gauge or stock is the baseline. Add later deliveries and deduct oil counter delta. The latest active model at evaluation time applies to the whole calculation, including past periods. Default controller uses 0x7574. burner_hours uses 0x08A7 delta times litres_per_hour. No unusable residual deduction.',
      events:tankJournal(journal).filter(e=>e.effective_at_s<end)};
  }
  meta.source_filter=source||null;
  const csvRow=row=>row.map(x=>'"'+String(x??'').replaceAll('"','""')+'"').join(',')+'\r\n';
  if(csv)await write(csvRow(['timestamp_utc','source','key','value','unit','uptime_s','time_basis','file']));
  else await write(JSON.stringify(meta).slice(0,-1)+',"measurement_files":[');
  let groupCount=0,dated=0,unassigned=0;
  for(const job of jobs){
    progress(job.file);
    const decoder=new TextDecoder();let tail='',first=true,bad=0,buffer='';
    const group={file:job.file,time_basis:job.basis,source_bytes:job.size};
    if(job.anchor)group.time_anchor=job.anchor;
    if(!csv)await write((groupCount++?',':'')+JSON.stringify(group).slice(0,-1)+',"rows":[');
    const accept=line=>{
      if(!line.trim() || /^(timestamp_utc|uptime_s),/.test(line))return;
      const parts=line.trimEnd().split(',');const [stamp,src,key,val,unit]=parts;
      if(parts.length!==5 || !src || !key || !val.trim() || !Number.isFinite(Number(val))){bad++;return;}
      if(source&&src!==source)return;
      const relative=job.basis!=='utc',up=relative?Number(stamp):null;
      if(relative && (!/^\d+$/.test(stamp) || !Number.isSafeInteger(up))){bad++;return;}
      const t=relative?(job.anchor?job.anchor.utc_epoch_s-job.anchor.uptime_s+up:null):Date.parse(stamp)/1000;
      if(t!==null && !Number.isFinite(t)){bad++;return;}
      if(t!==null && (t<start || t>=end))return;
      if(t===null)unassigned++;else dated++;
      if(t!==null && src==='govee' && roomFallback.has(t))delete roomFallback.get(t)[key];
      if(csv){buffer+=csvRow([t===null?null:utcIso(t),src,key,val,unit,up,job.basis,job.file]);return;}
      buffer+=(first?'':',')+JSON.stringify([t===null?null:utcIso(t),src,key,Number(val),unit,up]);first=false;
    };
    let packed=null;
    if(job.basis==='utc'&&job.size>=65536&&job.file.slice(0,10)<utcIso(Date.now()/1000).slice(0,10)){
      try{
        const data=await requestPackedDay(job.file.slice(0,10),signal,()=>{},true);
        if(data.length===job.size)packed=data;
      }catch(error){signal.throwIfAborted();}
    }
    for(let offset=0;offset<job.size;){
      const n=Math.min(131072,job.size-offset);
      const bytes=packed?packed.subarray(offset,offset+n):await get('/api/export?'+job.query+'&offset='+offset+'&bytes='+n,'arrayBuffer');
      if(bytes.byteLength!==n)throw Error('Datei hat sich verändert: '+job.file);
      offset+=n;progress(job.file+' ('+Math.floor(offset*100/job.size)+' %)');
      const lines=(tail+decoder.decode(bytes,{stream:offset<job.size})).split('\n');tail=lines.pop();
      for(const line of lines)accept(line);
      if(buffer){await write(buffer);buffer='';}
    }
    if(tail)accept(tail);
    if(csv){if(bad)throw Error(job.file+' · '+bad+' ungültige Zeilen');if(buffer)await write(buffer);}
    else await write(buffer+'],"malformed_rows":'+bad+'}');
  }
  const recovered=[];
  for(const [t,values] of roomFallback)for(const [k,v] of Object.entries(values))recovered.push([utcIso(t),'govee',k,v,k==='room_temperature'?'degC':'pct',null]);
  if(csv)await write(recovered.map(r=>csvRow([...r,'sd_room_backup',''])).join(''));
  else await write('],"sd_room_backup":'+JSON.stringify(recovered)+',"counts":'+JSON.stringify({dated_rows:dated,unassigned_rows:unassigned,additional_room_rows:recovered.length})+'}');
  return {dated,unassigned,extra:recovered.length};
}
const exportPeriod=el('json-period');
el('json-from').value=el('json-through').value=new Date().toISOString().slice(0,10);
exportPeriod.onchange=()=>{el('json-dates').hidden=exportPeriod.value!=='custom';};
let exportController=null;
el('json-stop').onclick=()=>exportController?.abort();
el('json-download').onclick=async()=>{
  const state=el('json-status'),button=el('json-download'),stop=el('json-stop');
  const controller=new AbortController();exportController=controller;
  let stream;
  try{
    const [a,b]=exportRange(exportPeriod.value,Math.floor(Date.now()/1000),el('json-from').value,el('json-through').value);
    const csv=el('io-format').value==='csv';
    const name='Heizungsanalyse-'+utcIso(a).slice(0,10)+'-bis-'+utcIso(b-1).slice(0,10)+(csv?'.csv':'.json');
    button.disabled=true;stop.hidden=false;state.textContent='SD-Dateien und Codierstände werden gelesen …';
    if(window.showSaveFilePicker && window.isSecureContext){
      const handle=await window.showSaveFilePicker({suggestedName:name});stream=await handle.createWritable();
    }
    const chunks=[],pending=[];let bytes=0;
    const write=async text=>{
      if(stream){await stream.write(text);return;}
      pending.push(text);bytes+=text.length;
      if(bytes>=262144){chunks.push(new Blob(pending));pending.length=0;bytes=0;}
    };
    const result=await exportAnalysis(a,b,controller.signal,write,f=>state.textContent='Lese '+f+' …',csv,el('io-source').value);
    controller.signal.throwIfAborted();
    if(stream)await stream.close();
    else{
      const url=URL.createObjectURL(new Blob([...chunks,...pending],{type:csv?'text/csv':'application/json'}));
      const link=document.createElement('a');link.href=url;link.download=name;link.click();setTimeout(()=>URL.revokeObjectURL(url),60000);
    }
    state.textContent='Export fertig · '+(result.dated+result.extra)+' datierte Zeilen · '+result.unassigned+' Zeilen ohne Kalenderzeit.';
  }catch(e){if(stream)await stream.abort().catch(()=>{});state.textContent=e.name==='AbortError'?'Export abgebrochen.':'Export fehlgeschlagen · '+e.message;}
  finally{exportController=null;button.disabled=false;stop.hidden=true;}
};
async function serviceRequest(path,body){
  const options={cache:'no-store',signal:AbortSignal.timeout(8000)};
  if(body!==undefined)Object.assign(options,{method:'POST',headers:{...authHeaders(),'X-Heizungsmonitor':'settings'},body:new URLSearchParams(body)});
  if(body!==undefined && !authState.authenticated){openAuth();throw Error('Bitte anmelden.');}
  const r=await deviceFetch('/api/'+path,options);
  if(!r.ok)throw new Error((await r.text()).slice(0,140)||String(r.status));
  return r;
}
let chipExpiry;
function renderChip(values){
 const [now,low,high]=Array.isArray(values)?values:[];
 const show=v=>Number.isFinite(v)?v.toLocaleString('de-DE',{minimumFractionDigits:1,maximumFractionDigits:1})+' °C':'—';
 el('chip-now').textContent=show(now);
 el('chip-range').textContent='Seit Start · Min. '+show(low)+' · Max. '+show(high);
 el('chip-state').textContent=Number.isFinite(now)?'Aktuell':'Messwert nicht verfügbar';
 clearTimeout(chipExpiry);
 chipExpiry=setTimeout(()=>{
   el('chip-now').textContent='—';
   el('chip-state').textContent='Keine aktuellen Daten';
   el('chip-range').textContent='Warte auf Verbindung …';
 },22000);
}
async function showSystem(){
 if(!el('service-panel').open)return;
 try{
 const d=await (await serviceRequest('system')).json();
 renderChip(d.chipTempC);
 el('system-health').textContent=`Firmware ${d.version} · Start ${serviceTime(d.bootUtc)} · Laufzeit ${d.up} s · Neustartgrund ${(["unbekannt","Einschalten","extern","Software","Panic","Interrupt-Watchdog","Task-Watchdog","Watchdog","Tiefschlaf","Unterspannung","SDIO"][d.reset]??d.reset)} · Starts ${d.boots} · WLAN ${d.wifi===3?'verbunden':'getrennt'} (${d.rssi} dBm), ${d.disconnects} Abbrüche · Heap ${d.heap} B (Minimum ${d.minHeap}, größter Block ${d.largestHeapBlock}) · SD ${d.sd?'bereit':'fehlt'} · frei / gesamt ${d.freeMiB??'–'} / ${d.totalMiB??'–'} MiB · Uhr ${d.clock?'synchronisiert':'wartet'} · Erfassung vor ${d.collectorAgeMs} ms, SD-Task vor ${d.writerAgeMs} ms · Warteschlange ${d.queue} · Optolink ${d.kwOk} Antworten, ${d.kwErrors} Fehler, zuletzt ${serviceTime(d.lastKW)} · Govee zuletzt ${serviceTime(d.lastGovee)}`;
 el('boot-export').href='/api/export?boot='+d.boots;el('boot-export').hidden=!d.sd;
 el('system-writes').replaceChildren(...d.writes.map(([ok,fail,lost,last],i)=>{const p=document.createElement('p');p.textContent=`${['Govee','Rohrfühler','Optolink','System'][i]} · ${ok} Zeilen geschrieben, ${fail} Schreibfehler, ${lost} abgewiesene Einreihungen · zuletzt ${serviceTime(last)}`;return p;}));
 el('system-events').replaceChildren(...d.events.map(e=>{const li=document.createElement('li');li.textContent=e;return li;}));
 d.probes.forEach((v,i)=>{const pin=[4,27][i],id='cal-'+pin;
 if(!el(id)){const box=document.createElement('div');box.innerHTML='<h3></h3><p></p><label>Offset (K) <input type="number" min="-20" max="20" step="0.1"></label> <button>Speichern</button> <button>Auf 0 setzen</button>';box.id=id;box.querySelector('h3').textContent=['Warmwasser Zirkulationsrücklauf','Heizung Rücklauf'][i];const input=box.querySelector('input');input.value=v.configured;
 box.querySelectorAll('button').forEach((b,n)=>b.onclick=async()=>{if(n)input.value=0;if(!input.checkValidity()||input.value==='')return;try{await serviceRequest('calibrate',{pin,tenths:Math.round(Number(input.value)*10)});el('service-result').textContent='Gespeichert. Gilt ab der nächsten Messung.';}catch(e){el('service-result').textContent=e.message;}});
 el('calibration').append(box);}
 el(id).querySelector('p').textContent=`Roh ${v.raw??'–'} °C · korrigiert ${v.value??'–'} °C · angewendet ${v.offset} K · eingestellt ${v.configured} K`;});
 }catch(e){el('system-health').textContent='Diagnose nicht erreichbar · '+e.message;}
}
let codeData=null,previousCodes={};
const codeSource=el('code-source'), storedCodes=new Map();
let codeGeneration=0;
async function refreshCodeSources(){
  const inventory=await fileInventory(new AbortController().signal);
  const selected=codeSource.value;
  codeSource.replaceChildren(new Option('Letzte Geräteabfrage',''));
  for(const name of [...inventory.keys()].filter(n=>/^codes-\d+\.json$/.test(n)).sort().reverse()){
    codeSource.add(new Option('SD · '+serviceTime(Number(name.slice(6,-5))),name));
  }
  if([...codeSource.options].some(o=>o.value===selected))codeSource.value=selected;
}
async function loadCodeFile(name){
  if(!storedCodes.has(name)){
    const doc=await exportRead('/api/sd/document?name='+name,new AbortController().signal);
    if(!/^V200KW2(?:_[456])?$/.test(doc.profile) || !Array.isArray(doc.addresses) || doc.addresses.length!==doc.values.length)throw Error('Codierstand nicht lesbar');
    const lookup=new Map(doc.addresses.map((a,i)=>[a,doc.values[i]]));
    storedCodes.set(name,{...doc,values:catalog.map(r=>lookup.get(Number(r[1]))??[null,null])});
  }
  return storedCodes.get(name);
}
let controlState=null,controlDrafts={};
try{controlDrafts=JSON.parse(localStorage.getItem('heizungsmonitor.control-drafts')) || {};}catch{}
function saveControlDrafts(){try{localStorage.setItem('heizungsmonitor.control-drafts',JSON.stringify(controlDrafts));}catch{}}
async function previewControl(spec,input){
 const resultNode=el(spec.expert?'expert-result':'control-result'),modeNode=el(spec.expert?'expert-mode':'control-mode'),keyNode=null;
 if(!input.checkValidity() || !input.value){resultNode.textContent='Bitte einen Wert im angezeigten Bereich eingeben.';return;}
 if(!modeNode.checked){resultNode.textContent='Simulationsmodus ist nicht aktiviert.';return;}
 if(!authState.authenticated){openAuth();resultNode.textContent='Bitte anmelden.';return;}
 if(!confirm('Nur simulieren: '+spec.name+'\nZuletzt gelesen: '+(spec.value??'Unbekannt')+' '+spec.unit+'\nEntwurf: '+input.value+' '+spec.unit+'\nEs wird nichts an die Heizung übertragen.'))return;
 if(spec.expert && !confirm('Zusätzliche Expertenbestätigung · nur Simulation\nCodierung 73: '+(spec.value??'Unbekannt')+' → '+input.value+'\nKeine Änderung an der Heizung.'))return;
 try{
  const r=await deviceFetch('/api/control/preview',{method:'POST',headers:{'X-Heizungsmonitor':'control',...authHeaders()},body:new URLSearchParams({key:spec.key,tenths:Math.round(Number(input.value)*10),confirmation:'SIMULIEREN',expert_confirmation:spec.expert?'EXPERTE':''}),signal:AbortSignal.timeout(8000)});
  if(!r.ok)throw Error((await r.text()).slice(0,180));
  const result=await r.json();if(!result.simulated || result.transmitted!==false)throw Error('Unerwartete Antwort');
  resultNode.textContent='SIMULATION erfolgreich geprüft · keine Übertragung · Protokoll als Simulation vorgemerkt.';
 }catch(e){resultNode.textContent='Prüfung fehlgeschlagen · '+e.message;}
}
function renderControl(){
 if(!controlState)return;
 const enabled=el('control-mode').checked;
 const controlGroup=s=>s.key.startsWith('program_')?'Betriebsprogramm':s.key.startsWith('eco_') || s.key.startsWith('party_')?'Sonderbetriebsarten':s.key.startsWith('slope_') || s.key.startsWith('level_')?'Heizkennlinie':'Temperaturen';
 const controls=controlState.controls.filter(s=>!s.expert).sort((a,b)=>['Betriebsprogramm','Temperaturen','Sonderbetriebsarten','Heizkennlinie'].indexOf(controlGroup(a))-['Betriebsprogramm','Temperaturen','Sonderbetriebsarten','Heizkennlinie'].indexOf(controlGroup(b)));
 for(const spec of controls){
  const group=controlGroup(spec),groupId='control-group-'+group;
  if(!el(groupId)){const h=document.createElement('h3');h.id=groupId;h.className='control-group';h.textContent=group;el('control-fields').append(h);}

  let card=el('control-'+spec.key);
  if(!card){
   card=document.createElement('div');card.className='card';card.id='control-'+spec.key;
   const title=document.createElement('small');title.textContent=spec.name;
   const current=document.createElement('strong');current.className='control-current';
   const age=document.createElement('small');age.className='control-observed';
   const label=document.createElement('label');label.textContent='Neuer Entwurf · '+spec.unit+' ';
   const input=document.createElement(spec.key.startsWith('program_') || spec.unit==='Status'?'select':'input');
   if(input.tagName==='SELECT'){
    const opts=spec.key.startsWith('program_')?[['','Bitte wählen'],['0','Nur Warmwasser · Rohwert 0'],['3','Heizen und Warmwasser · Rohwert 3 (zu prüfen)'],['4','Heizen und Warmwasser · Rohwert 4 (zu prüfen)'],['5','Abschaltbetrieb · Rohwert 5']]:[['','Bitte wählen'],['0','Aus'],['1','Ein']];
    opts.forEach(([v,t])=>input.add(new Option(t,v)));
   }else{input.type='number';input.min=spec.minimum;input.max=spec.maximum;input.step=spec.step;input.placeholder='Neuer Wert';}
   input.value=controlDrafts[spec.key]??'';
   input.oninput=()=>{controlDrafts[spec.key]=input.value;saveControlDrafts();card.classList.toggle('control-dirty',input.value!=='');};label.append(input);
   const limits=document.createElement('small');limits.textContent=spec.minimum+' bis '+spec.maximum+' '+spec.unit+' · Schritt '+spec.step;
   const actions=document.createElement('div');actions.className='code-tools';
   const preview=document.createElement('button');preview.textContent='Entwurf prüfen';preview.onclick=()=>previewControl(controlState.controls.find(s=>s.key===spec.key),input);
   const discard=document.createElement('button');discard.textContent='Verwerfen';discard.onclick=()=>{input.value='';delete controlDrafts[spec.key];saveControlDrafts();card.classList.remove('control-dirty');};
   actions.append(preview,discard);card.append(title,current,age,label,limits,actions);el('control-fields').append(card);
  }
  setValue(card.querySelector('.control-current'),spec.value,spec.unit);
  const programName=spec.key.startsWith('program_')?({0:'Nur Warmwasser',3:'Heizen und Warmwasser',4:'Heizen und Warmwasser',5:'Abschaltbetrieb'}[spec.value]||'Programmzuordnung nicht bestätigt'):'';
  card.querySelector('.control-observed').textContent=spec.at?(programName?programName+' · ':'')+'Zuletzt gelesen · '+serviceTime(spec.at):'Keine aktuelle Geräteantwort';
  card.querySelector('input,select').disabled=!enabled;card.querySelector('button').disabled=!enabled;
  card.classList.toggle('control-dirty',card.querySelector('input,select').value!=='');
 }
}
let controlRequest;
async function loadControls(){
 if(!controlRequest)controlRequest=deviceFetch('/api/control',{cache:'no-store',signal:AbortSignal.timeout(8000)}).then(r=>{if(!r.ok)throw Error(String(r.status));return r.json();}).finally(()=>controlRequest=null);
 controlState=await controlRequest;return controlState;
}
async function showControl(){
 if(!el('control-panel').open)return;
 try{await loadControls();renderControl();}catch(e){el('control-result').textContent='Steuerungsstatus nicht erreichbar · '+e.message;}
}
el('control-mode').onchange=renderControl;el('control-panel').addEventListener('toggle',showControl);setInterval(showControl,15000);
function renderExpert(){
 const spec=controlState?.controls.find(s=>s.expert);if(!spec)return;
 el('expert-current').textContent='Zuletzt gelesen: '+(spec.value??'Keine aktuelle Geräteantwort')+(spec.at?' · '+serviceTime(spec.at):'');
 el('expert-value').disabled=!el('expert-mode').checked;el('expert-preview').disabled=!el('expert-mode').checked;
 el('expert-card').classList.toggle('control-dirty',el('expert-value').value!=='');
 const options=codingDocs?.codes['73']?.options || [];
 el('expert-options').replaceChildren(...options.map(([v,meaning])=>{const item=document.createElement('li');item.textContent=v+' · '+meaning+(spec.value===Number(v)?' · Aktuell':'');if(spec.value===Number(v))item.className='current-option';return item;}));
}
async function showExpert(){
 if(!el('expert-panel').open)return;
 try{await Promise.all([loadControls(),loadCodingDocs()]);renderExpert();}catch(e){el('expert-result').textContent='Expertenstatus nicht erreichbar · '+e.message;}
}
el('expert-value').value=controlDrafts.circ_interval??'';
el('expert-value').oninput=()=>{controlDrafts.circ_interval=el('expert-value').value;saveControlDrafts();renderExpert();};
el('expert-preview').onclick=()=>{const spec=controlState?.controls.find(s=>s.expert);if(spec)previewControl(spec,el('expert-value'));};
el('expert-discard').onclick=()=>{el('expert-value').value='';delete controlDrafts.circ_interval;saveControlDrafts();renderExpert();};
el('expert-mode').onchange=renderExpert;el('expert-panel').addEventListener('toggle',showExpert);setInterval(showExpert,15000);
window.addEventListener('pageshow',()=>{el('control-mode').checked=false;el('expert-mode').checked=false;renderControl();renderExpert();});
let codingDocs=null,codingDocsRequest;
async function loadCodingDocs(){
 if(codingDocs)return codingDocs;
 if(!codingDocsRequest)codingDocsRequest=deviceFetch('/api/codes/docs',{cache:'no-cache',signal:AbortSignal.timeout(20000)}).then(r=>{if(!r.ok)throw Error('Codierdokumentation nicht erreichbar');return r.json();}).then(d=>codingDocs=d).finally(()=>codingDocsRequest=null);
 return codingDocsRequest;
}
function codeInfo(row){
 const info=codingDocs?.codes[row[0]];
 if(!info)return null;
 if(row[1].startsWith('0x27') && ['A7','C4','C6','C7','C9','F1'].includes(row[0]))return null;
 return info;
}
function factoryValue(row){
 const info=codeInfo(row);
 return info && !info.condition.includes('Vitocrossal')?info.factory:null;
}
function codingCategory(row){
 if(row[1].startsWith('0x57'))return 'Kessel und Brenner';
 if(row[1].startsWith('0x67'))return Number.parseInt(row[0],16)>=0x70?'Zirkulation':'Warmwasser';
 if(row[0]==='00')return 'Anlagenkonfiguration';
 if(row[1].startsWith('0x77'))return 'Kommunikation und Regelung';
 if(row[1].startsWith('0x27') || row[1].startsWith('0x37'))return ['A3','A4','A5','A6','A7','A9','E5','E6','E7','E8','E9'].includes(row[0])?'Pumpen und Sparfunktionen':'Heizkreis und Mischer';
 return 'Sonstige';
}
function codingRows(data,search='',category='',diffOnly=false){
 return catalog.map((row,i)=>({row,i,factory:factoryValue(row),value:data.values[i]?.[0]??null})).filter(x=>{
  if(/^0x27/i.test(x.row[1]))return false;
  if(/^V200KW2(?:_[456])?$/.test(data.profile) && data.supported?.[x.i]===false)return false;
  if(category && codingCategory(x.row)!==category)return false;
  const info=codeInfo(x.row);
  if(search && ![...x.row.slice(0,3),info?.title,info?.meaning].join(' ').toLocaleLowerCase('de-DE').includes(search.toLocaleLowerCase('de-DE')))return false;
  return !diffOnly || (x.value!==null && x.factory!==null && x.value!==Number(x.factory));
 });
}
function renderCodes(){
 if(!codeData)return;
 const d=codeData,available=codingRows(d),rows=codingRows(d,el('code-search').value.trim(),el('code-category').value,el('code-diff').checked);
 const received=available.filter(x=>x.value!==null),diffs=received.filter(x=>x.factory!==null && x.value!==Number(x.factory));
 const at=Math.max(0,...d.values.map(v=>v[1]||0));
 el('code-device').textContent=(/^V200KW2(?:_[456])?$/.test(d.profile)?d.profile:'Profil noch unbestätigt')+' · '+Number(d.device||0).toString(16).toUpperCase()+' / '+Number(d.revision||0).toString(16).toUpperCase();
 el('code-counts').textContent=available.length+(/^V200KW2(?:_[456])?$/.test(d.profile)?' verfügbare Adressen · ':' Katalogeinträge · Profil nicht bestätigt · ')+received.length+' gelesen · '+diffs.length+' Werkabweichungen · '+rows.length+' angezeigt · letzte gültige Messung: '+serviceTime(at);
 el('code-progress').hidden=!d.active;el('code-progress').max=available.length;el('code-progress').value=available.filter(x=>x.i<d.position).length;
 el('code-body').replaceChildren(...rows.map(({row,i,value:v,factory:def})=>{
  const [k,a,name,,ref]=row,info=codeInfo(row),tr=document.createElement('tr'),prior=previousCodes[a];
  const diff=v!==null && def!==null && v!==Number(def);
  const address=document.createElement('td'),button=document.createElement('button');button.textContent=k+' / '+a;button.onclick=()=>showCodeDetail(i);address.append(button);tr.append(address);
  const group=name.endsWith(' · A1')?' · A1':name.endsWith(' · M2')?' · M2':'';
  for(const x of [(info?.title || name)+ (info?group:''),def??'Unbekannt',ref,v,[diff?'Andere Werkvorgabe':'',v!=null&&ref!=null&&v!==Number(ref)?'Andere Referenz':'',v!=null&&prior!=null&&prior!==v?'vorher '+prior:''].filter(Boolean).join(' · '),serviceTime(d.values[i][1])]){const td=document.createElement('td');td.textContent=x??'–';tr.append(td);}
  if(diff)tr.className='factory-difference';return tr;
 }));
}
async function showCodeDetail(index){
 await loadCodingDocs();
 const row=catalog[index],info=codeInfo(row),[value,at]=codeData.values[index],root=el('code-detail');root.replaceChildren();
 const title=document.createElement('h2');title.id='code-detail-title';title.textContent=row[0]+' · '+(info?.title || row[2]);root.append(title);
 const line=(heading,text)=>{const h=document.createElement('h3'),p=document.createElement('p');h.textContent=heading;p.textContent=text;root.append(h,p);};
 line('Ausgelesener Stand',row[1]+' · '+(codeSource.value?'SD-Stand':'Geräteabfrage')+' · '+(value??'Noch nicht gelesen')+' · '+serviceTime(at));
 line('Werk und Referenz','Anleitung: '+(info?.factory??'Nicht eindeutig dokumentiert')+' · manuelle Referenz 26.11.2026: '+(row[4]??'Keine')+' · Datenbankwert nur Variante _6: '+(row[3]??'Unbekannt'));
 line('Verifizierte Funktionsbeschreibung',info?.meaning || 'Für diese Adresse liegt in der verwendeten Anleitung keine eindeutig zugeordnete Beschreibung vor. Die technische Lesekatalogbezeichnung bleibt sichtbar.');
 if(info){
  line('Dokumentierte Möglichkeiten',info.range?'Rohwertbereich '+info.range.join(' bis ')+' · Rohwertschritt '+info.raw_step+' · Einheit '+(info.unit || 'ohne Einheit')+(info.factor!==1?' · Umrechnung siehe Funktionsbeschreibung':''):'Diskrete Optionen; nur die unten aufgeführten Werte sind belegt.');
  const list=document.createElement('ul');for(const [v,meaning] of info.options){const li=document.createElement('li');li.textContent=v+' · '+meaning+(value===Number(v)?' · Aktuell':'');if(value===Number(v))li.className='current-option';list.append(li);}root.append(list);
  line('Voraussetzungen und Abhängigkeiten',info.condition || 'Keine zusätzlichen Bedingungen in diesem Eintrag dokumentiert. Anlagen- und Gerätevariante weiterhin abgleichen.');
  line('Hinweise',info.safety || 'Keine automatische Bewertung der Einstellung. Eine Abweichung von der Werkangabe ist kein Fehler.');
  const link=document.createElement('a');link.href=codingDocs.source.url+'#page='+info.page;link.target='_blank';link.rel='noopener';link.textContent=codingDocs.source.title+' · Seite '+info.page;root.append(link);
 }
 line('Gültigkeit und offene Angaben',codingDocs.source.scope+' Konkrete Auswirkungen auf deine Anlage und nicht beschriebene Abhängigkeiten sind nicht verifiziert.');
 line('Schreibzugriff','Gesperrt. Für diese Codieradresse ist keine reale Schreibfreigabe hinterlegt.'+(row[1]==='0x6773'?' Für Codierung 73 ist eine getrennte Simulation im Expertenmodus verfügbar.':''));
 el('code-dialog').showModal();
}
el('code-detail-close').onclick=()=>el('code-dialog').close();
for(const id of ['code-search','code-category','code-diff'])el(id).addEventListener(id==='code-search'?'input':'change',renderCodes);
function codeStatus(d){
 const revision=Number(d.revision||0).toString(16).toUpperCase().padStart(4,'0');
 const device=Number(d.device||0).toString(16).toUpperCase().padStart(4,'0');
 const received=d.values.filter(v=>v[0]!==null).length;
 const states={
   idle:'Abfrage noch nicht gestartet · Aktuelle Codierungen lesen drücken.',
   identifying:'Gerätekennung wird gelesen …',
   identity_timeout:'Gerätekennung: keine vollständige Antwort. Lesekopf prüfen und erneut lesen.',
   identity_invalid:'Gerätekennung: Antwort unvollständig oder gestört. Erneut lesen.',
   unsupported_profile:'Gerätekennung 0x'+device+' / 0x'+revision+' · noch kein zugeordneter Lesekatalog.',
   scan_timeout:'Abfrage nach 10 Minuten beendet · '+received+' Werte empfangen.',
   reading:'Lesen läuft · '+d.profile+' · '+received+' Werte empfangen.',
   complete:'Abfrage beendet · '+d.profile+' · Kennung 0x'+device+' / 0x'+revision+' · '+received+' Werte empfangen.'
 };
 return states[d.state] || (d.active?'Abfrage läuft …':'Bitte Codierungen erneut lesen.');
}
async function showCodes(){
 if(!el('code-panel').open)return;
 const generation=++codeGeneration, name=codeSource.value;
 try{
 await loadCodingDocs();
 const d=name?await loadCodeFile(name):await (await serviceRequest('codes')).json();
 const index=codeSource.selectedIndex, priorName=codeSource.options[index+1]?.value;
 const prior=priorName?await loadCodeFile(priorName):null;
 if(generation!==codeGeneration)return;
 previousCodes=prior?Object.fromEntries(catalog.map((r,i)=>[r[1],prior.values[i][0]])):{};
 codeData=d; el('code-save').disabled=!!name || d.active || !d.values.some(v=>v[0]!==null);
 el('code-state').textContent=name?'Gespeicherter SD-Stand · '+serviceTime(Number(name.slice(6,-5)))+' · '+d.profile:codeStatus(d);
 renderCodes();
 }catch(e){el('code-state').textContent=e.message;}
}
el('code-read').onclick=async()=>{try{codeSource.value='';await serviceRequest('codes',{});await showCodes();}catch(e){el('code-state').textContent=e.message;}};
el('code-export').onclick=()=>{if(!codeData)return;const rows=catalog.map((row,i)=>({code:row[0],address:row[1],meaning:codeInfo(row)?.title || row[2],factory:factoryValue(row),factory_source:codingDocs?.source,variant_database_reference:codeData.profile==='V200KW2_6'?row[3]:null,manual_reference:row[4],value:codeData.values[i][0],utc:codeData.values[i][1]}));const link=document.createElement('a');link.href=URL.createObjectURL(new Blob([JSON.stringify({profile:codeData.profile,device:codeData.device,revision:codeData.revision,rows},null,2)],{type:'application/json'}));link.download='kw2-codierungen.json';link.click();setTimeout(()=>URL.revokeObjectURL(link.href),1000);};
codeSource.onchange=showCodes;
el('code-save').onclick=async()=>{try{const path=await (await serviceRequest('codes/save',{})).text();await refreshCodeSources();codeSource.value=path.split('/').pop();await showCodes();}catch(e){el('code-state').textContent=e.message;}};
el('service-panel').ontoggle=showSystem;el('code-panel').ontoggle=async()=>{
 if(!el('code-panel').open)return;
 try{await refreshCodeSources();}catch{}await showCodes();
};
setInterval(showSystem,15000);setInterval(showCodes,15000);

const weekNames=['Montag','Dienstag','Mittwoch','Donnerstag','Freitag','Samstag','Sonntag'];
let planState=null,planGroup=1,planDay=0,planDrafts={};
try{const saved=JSON.parse(localStorage.getItem('heizungsmonitor.plan-drafts'));if(saved && typeof saved==='object' && !Array.isArray(saved))planDrafts=saved;}catch{}
function savePlanDrafts(){try{localStorage.setItem('heizungsmonitor.plan-drafts',JSON.stringify(planDrafts));}catch{}}
function decodePlan(raw){
 if(!/^[a-f0-9]{16}$/.test(raw||''))return null;
 const bytes=raw.match(/../g).map(x=>parseInt(x,16)),phases=[];
 for(let i=0;i<8;i+=2){
  if(bytes[i]===255 && bytes[i+1]===255)continue;
  const minute=b=>(b>>3)*60+(b&7)*10;
  const a=minute(bytes[i]),b=minute(bytes[i+1]);
  if((bytes[i]&7)>5 || (bytes[i+1]&7)>5 || a>=b || b>1440 || (phases.length && a<phases.at(-1)[1]))return null;
  phases.push([a,b]);
 }
 return phases;
}
function encodePlan(phases){
 if(phases.length>4)throw Error('Höchstens vier Zeitphasen pro Tag.');
 const bytes=[];let end=0;
 for(const [a,b] of phases){
  if(!Number.isInteger(a) || !Number.isInteger(b) || a%10 || b%10 || a<end || b<=a || b>1440)throw Error('10-Minuten-Schritte verwenden, Phasen zeitlich ordnen und Überschneidungen entfernen.');
  const byte=m=>((Math.floor(m/60)<<3)+(m%60)/10).toString(16).padStart(2,'0');bytes.push(byte(a),byte(b));end=b;
 }
 while(bytes.length<8)bytes.push('ff');return bytes.join('');
}
const clockPlan=m=>`${String(Math.floor(m/60)).padStart(2,'0')}:${String(m%60).padStart(2,'0')}`;
function planKey(day){return planGroup+':'+day;}
function planRaw(day){return planDrafts[planKey(day)]??planState?.groups[planGroup][day].raw;}
function renderPlan(){
 if(!planState)return;
 el('plan-week').style.setProperty('--plan-color',['var(--amber)','var(--amber)','#9cbfff','var(--mint)'][planGroup]);
 el('plan-circuit-label').hidden=planGroup>1;
 el('plan-note').textContent=planGroup<2?'Außerhalb der Zeitphasen gilt der reduzierte Raum-Sollwert der Regelung. Aktiv ist der Mischerkreis M2 (Schema 00:4).':planGroup===2?'Eine begonnene Speicherladung kann regulär über das Phasenende hinauslaufen. Automatikmodus und Sonderfunktion der vierten Phase sind noch nicht verifiziert; vorhandene Rohwerte werden nicht umgedeutet.':'Zeitfreigabe und tatsächlicher Pumpenstatus sind verschieden. Codierung 73 bestimmt zusätzlich den Intervallbetrieb. Zeiten und Temperaturen zur Trinkwasserhygiene mit dem Fachbetrieb abstimmen; kurze Laufzeiten garantieren keine ausreichende Zirkulation.';
 el('plan-week').replaceChildren(...weekNames.map((name,day)=>{
  const row=document.createElement('div');row.className='week-day';const button=document.createElement('button');button.type='button';button.textContent=name+(planKey(day) in planDrafts?' · Entwurf':'');button.onclick=()=>editPlan(day);
  const body=document.createElement('div'),scale=document.createElement('div');scale.className='day-scale';scale.innerHTML='<span>00:00</span><span>06:00</span><span>12:00</span><span>18:00</span><span>24:00</span>';
  const track=document.createElement('div');track.className='day-track';const phases=decodePlan(planRaw(day)),text=document.createElement('p');text.className='day-times';
  const source=planState.groups[planGroup][day];
  text.textContent=phases===null?'Noch kein gültiger Geräteplan':phases.length?phases.map(([a,b])=>clockPlan(a)+'–'+clockPlan(b)).join(' · '):'Alle vier Phasen deaktiviert';
  const drafted=planKey(day) in planDrafts;
  if(drafted)text.textContent='Entwurf: '+text.textContent;
  else if(source.raw)text.textContent+=' · gelesen '+serviceTime(source.at)+(source.fresh?'':' · nicht aktuell');
  if(phases)for(const [a,b] of phases){const block=document.createElement('span');block.className='day-block';block.style.left=(a/14.4)+'%';block.style.width=((b-a)/14.4)+'%';block.title=clockPlan(a)+'–'+clockPlan(b);track.append(block);}
  body.append(scale,track,text);
  if(drafted){const original=document.createElement('p');original.className='day-times';const saved=decodePlan(source.raw);original.textContent='Gerät: '+(saved?(saved.length?saved.map(([a,b])=>clockPlan(a)+'–'+clockPlan(b)).join(' · '):'Alle Phasen deaktiviert'):'Nicht gelesen')+(source.at?' · gelesen '+serviceTime(source.at):'')+(source.fresh?'':' · nicht aktuell');body.append(original);}
  row.append(button,body);return row;
 }));
}
function editPlan(day){
 const phases=decodePlan(planRaw(day));if(!phases){el('plan-status').textContent='Zuerst gültigen Geräteplan auslesen. Es werden keine Beispielzeiten eingesetzt.';return;}
 planDay=day;const editor=el('plan-editor');editor.hidden=false;editor.replaceChildren();
 const title=document.createElement('h3');title.textContent=weekNames[day]+' bearbeiten · lokaler Entwurf';editor.append(title);
 const info=document.createElement('p');info.textContent='Ende 00:00 bedeutet Tagesende 24:00. Leere Phasen werden deaktiviert. Die Änderungen bleiben bis zur Übertragung nur in diesem Browser.';editor.append(info);
 for(let i=0;i<4;++i){
  const row=document.createElement('div');row.className='phase-row';
  for(let side=0;side<2;++side){const label=document.createElement('label');label.textContent=`Phase ${i+1} · ${side?'Ende':'Beginn'}`;const input=document.createElement('input');input.type='time';input.step=600;input.value=phases[i]?clockPlan(phases[i][side]%1440):'';label.append(input);row.append(label);}
  const remove=document.createElement('button');remove.type='button';remove.textContent='Entfernen';remove.onclick=()=>row.querySelectorAll('input').forEach(n=>n.value='');row.append(remove);editor.append(row);
 }
 const actions=document.createElement('div');actions.className='actions';const commit=document.createElement('button');commit.type='button';commit.textContent='Tag vormerken';
 function collect(){
  const pairs=[];
  editor.querySelectorAll('.phase-row').forEach(row=>{const [a,b]=row.querySelectorAll('input');if(!a.value && !b.value)return;if(!a.value || !b.value || !a.checkValidity() || !b.checkValidity())throw Error('Beginn und Ende vollständig in 10-Minuten-Schritten angeben.');const minute=t=>{const [h,m]=t.split(':').map(Number);return h*60+m;};pairs.push([minute(a.value),b.value==='00:00'?1440:minute(b.value)]);});return encodePlan(pairs);
 }
 commit.onclick=()=>{try{planDrafts[planKey(day)]=collect();savePlanDrafts();renderPlan();el('plan-status').textContent='Ungespeicherter Entwurf · '+weekNames[day];}catch(e){el('plan-status').textContent=e.message;}};
 const target=document.createElement('select');target.setAttribute('aria-label','Tag kopieren nach');[['work','Montag bis Freitag'],['weekend','Samstag und Sonntag'],['all','Alle Tage'],...weekNames.map((n,i)=>[String(i),n])].forEach(([v,t])=>target.add(new Option(t,v)));
 const copy=document.createElement('button');copy.type='button';copy.textContent='Tagesplan kopieren';copy.onclick=()=>{try{const raw=collect(),days=target.value==='all'?[0,1,2,3,4,5,6]:target.value==='work'?[0,1,2,3,4]:target.value==='weekend'?[5,6]:[Number(target.value)];for(const d of days)planDrafts[planKey(d)]=raw;savePlanDrafts();renderPlan();el('plan-status').textContent='Als Entwurf kopiert · '+days.map(d=>weekNames[d]).join(', ');}catch(e){el('plan-status').textContent=e.message;}};
 actions.append(commit,target,copy);editor.append(actions);
}
async function loadPlans(){
 if(!el('schedule-panel').open)return;
 try{const r=await serviceRequest('schedules');planState=await r.json();renderPlan();if(planState.active)el('plan-status').textContent='Gerätepläne werden gelesen …';}catch(e){el('plan-status').textContent=e.message;}
}
function selectPlan(g){planGroup=g;el('plan-editor').hidden=true;['heating','water','circ'].forEach((key,i)=>el('plan-'+key).setAttribute('aria-selected',String(i===(g<2?0:g-1))));renderPlan();}
el('plan-heating').onclick=()=>selectPlan(Number(el('plan-circuit').value));el('plan-water').onclick=()=>selectPlan(2);el('plan-circ').onclick=()=>selectPlan(3);el('plan-circuit').onchange=()=>selectPlan(Number(el('plan-circuit').value));
el('schedule-panel').addEventListener('toggle',loadPlans);setInterval(loadPlans,15000);
el('plan-read').onclick=async()=>{try{await serviceRequest('schedules/read',{});el('plan-status').textContent='Leseauftrag gestartet. Lokale Entwürfe bleiben erhalten.';}catch(e){el('plan-status').textContent=e.message;}};
el('plan-discard').onclick=()=>{for(let d=0;d<7;++d)delete planDrafts[planKey(d)];savePlanDrafts();el('plan-editor').hidden=true;renderPlan();};
el('plan-check').onclick=async()=>{
 try{
  if(!authState.authenticated){openAuth();return;}
  const days=[0,1,2,3,4,5,6].filter(d=>planKey(d) in planDrafts);if(!days.length)throw Error('Zuerst einen Tagesentwurf vormerken.');
  if(!confirm('Nur Entwürfe prüfen · '+['Heizung A1','Heizung M2','Warmwasser','Zirkulation'][planGroup]+'\n'+days.map(d=>weekNames[d]).join(', ')+'\nKeine Übertragung an die Heizung.'))return;
  for(const d of days){const response=await serviceRequest('schedules/preview',{group:planGroup,day:d,raw:planDrafts[planKey(d)],previous:planState.groups[planGroup][d].raw||'',confirmation:'SIMULIEREN'});const result=await response.json();if(result.transmitted!==false)throw Error('Unerwartete Geräteantwort.');}
  el('plan-status').textContent='Entwürfe gültig · keine Übertragung. Für reale Änderungen fehlen noch freigegebene Schreibtests.';
 }catch(e){el('plan-status').textContent=e.message;}
};

// Analysis engine. All time ranges here are half open, in UTC seconds.
const analysisFields=[
 ['0x0842','Brennerfreigabe',30],['0x0802','Kessel',60],['0x0800','Außen',120],
 ['room_temperature','Raum · Govee',60],['0x080C','Vorlauf 17B',120],['GPIO27','Heizung Rücklauf',60]
];
function heatingAnalysis(start,until,blocks,totals){
 const stats=analysisFields.map(([key,label,interval])=>({key,label,interval,count:0,sum:0,covered:0,largest:0,last:start}));
 const buckets=new Map(),events=new Map(),segments=[],phases=[];
 for(const {keys,rows} of blocks)for(const r of rows){
   const [id,at,count,first,last,mean,min,max,a,b,,,flags,gap,raw]=r;
   const field=stats.findIndex(x=>x.key===keys[id]);
   if(field<0||!count||first<start||last>=until||last<first||!Number.isFinite(mean))continue;
   if(!field&&![a,b,min,max].every(x=>x===0||x===1))continue;
   const hour=Math.floor(first/3600)*3600;
   if(!buckets.has(hour))buckets.set(hour,analysisFields.map(()=>[]));
   buckets.get(hour)[field].push({count,first,last,mean,gap,raw,a,b,flags});
 }
 let spread=0,pairs=0;
 for(const [hour,groups] of [...buckets].sort((a,b)=>a[0]-b[0])){
   const seconds=Math.min(until,hour+3600)-Math.max(start,hour),means=[],bounds=[];
   groups.forEach((items,i)=>{
     if(!items.length)return;
     // Mixed state hours include change rows in addition to the summary.
     // Hours with a large gap contain only individual samples.
     const summary=items.find(r=>!r.raw),st=stats[i];
     const readings=summary?[summary]:items.sort((a,b)=>a.first-b.first);
     let count=0,sum=0;
     for(const r of readings){
       st.largest=Math.max(st.largest,r.gap,r.first-st.last);
       st.last=r.last;sum+=r.mean*r.count;count+=r.count;
     }
     st.covered+=Math.min(seconds,count*st.interval);
     st.sum+=sum;st.count+=count;means[i]=sum/count;bounds[i]=[readings[0].first,readings.at(-1).last];
     if(i===0){
       const points=new Map();
       for(const r of items){points.set(r.first,r.a);points.set(r.last,r.b);}
       for(const [t,value] of points)events.set(t,{value,hour,continuous:!!summary&&summary.gap<=120&&!(summary.flags&1)});
     }
   });
   if(bounds[4]&&bounds[5]&&Math.max(bounds[4][0],bounds[5][0])<=Math.min(bounds[4][1],bounds[5][1])){spread+=means[4]-means[5];pairs++;}
 }
 for(const s of stats){
   s.largest=Math.max(s.largest,until-1-s.last);
   s.mean=s.count?s.sum/s.count:null;s.coverage=s.covered/(until-start);
 }
 let prev=null,begin=null,changes=0;
 for(const [t,point] of [...events].sort((a,b)=>a[0]-b[0])){
   if(prev){
     const linked=t-prev.t<=120||(point.hour===prev.hour&&point.continuous);
     if(!linked)begin=null;
     else {
       const tail=segments.at(-1);
       if(tail&&tail.to===prev.t&&tail.on===prev.value)tail.to=t;
       else segments.push({from:prev.t,to:t,on:prev.value});
       if(point.value!==prev.value){
         if(point.value)changes++;
         if(begin!=null)phases.push({from:begin,to:t,on:prev.value,seconds:t-begin});
         begin=t;
       }
     }
   }
   prev={...point,t};
 }
 const average=on=>{const rows=phases.filter(p=>p.on===on);return rows.length?rows.reduce((n,p)=>n+p.seconds,0)/rows.length:null;};
 const counter=k=>{const x=totals[k];return x&&!x.incomplete&&!x.flags&&!x.resets&&Number.isFinite(x.value)&&x.value>=0?x.value:null;};
 return {stats,segments,phases,changes,avgOn:average(1),avgOff:average(0),spread:pairs?spread/pairs:null,pairs,
   starts:counter('0x088A'),hours:counter('0x08A7'),oil:counter('0x7574')};
}
function showAnalysis(a,start,until){
 const fmt=(n,d=1)=>Number.isFinite(n)?n.toLocaleString('de-DE',{maximumFractionDigits:d}):'—';
 const val=(n,u,d)=>Number.isFinite(n)?fmt(n,d)+' '+u:'—';
 const duration=n=>n==null?'—':n<60?val(n,'s',0):n<3600?val(n/60,'min'):val(n/3600,'h',2);
 const card=(title,value,sub)=>'<article><small>'+title+'</small><b>'+value+'</b><small class="an-sub">'+sub+'</small></article>';
 const daily=(n,u)=>n!=null&&until-start>=86400?'Ø '+val(n*86400/(until-start),u,2)+' pro 24 h':n==null?'Zähler unvollständig oder auffällig':'Im Zeitraum';
 el('analyse-cards').innerHTML=card('Brennerstarts',fmt(a.starts,0),daily(a.starts,'Starts'))+
   card('Betriebszeit · Stufe 1',val(a.hours,'h',2),daily(a.hours,'h'))+card('Öl laut Regelung',val(a.oil,'l',2),daily(a.oil,'l'))+
   card('Laufzeit je Start',a.starts>0&&a.hours!=null?duration(3600*a.hours/a.starts):'—','Aus den Zählerständen')+
   card('Ø Freigabe an',duration(a.avgOn),'Vollständige An-Phasen')+card('Ø Pause',duration(a.avgOff),'Vollständige Aus-Phasen');
 const width=1000/(until-start);
 const track= a.segments.map(p=>'<rect x="'+((p.from-start)*width)+'" width="'+((p.to-p.from)*width)+'" height="32" fill="'+(p.on?'#ffc688':'#527889')+'"><title>'+stamp(p.from)+' – '+stamp(p.to)+(p.on?' · An':' · Aus')+'</title></rect>').join('');
 el('analyse-track').innerHTML='<svg role="img" aria-label="Zeitverlauf der Brennerfreigabe" viewBox="0 0 1000 32" height="32" preserveAspectRatio="none">'+track+'</svg><div class="an-sub"><span>'+stamp(start)+'</span><span>'+stamp(until-1)+'</span></div>';
 const runs=a.phases.filter(p=>p.on);
 el('analyse-cycles').textContent=a.segments.length?
   a.changes+' beobachtete Einschaltungen · '+runs.length+' vollständige An-Phasen · davon '+runs.filter(p=>p.seconds<300).length+' unter 5 min. '+
   (a.starts!=null&&a.starts!==a.changes?'Abweichung zum Startzähler. Freigabe und tatsächlicher Start können sich unterscheiden. ':'')+
   'Unvollständige Phasen und Messlücken zählen nicht zum Mittel.':'Keine zusammenhängenden Freigabedaten.';
 const list=el('analyse-list'),more=el('analyse-more');
 list.textContent=a.phases.length?'':'Keine vollständige Phase erfasst.';
 const when=new Intl.DateTimeFormat('de-DE',{timeZone:'Europe/Berlin',day:'2-digit',month:'2-digit',hour:'2-digit',minute:'2-digit',second:'2-digit',timeZoneName:'short'});
 let pos=a.phases.length;
 function page(){
   for(let i=0;i<20&&pos;i++){
     const p=a.phases[--pos],row=document.createElement('div');row.className='an-row';
     row.innerHTML='<b>'+(p.on?'Freigabe an':'Pause')+'</b><span>'+duration(p.seconds)+'</span><small>'+when.format(p.from*1000)+' – '+when.format(p.to*1000)+'</small>';
     list.append(row);
   }
   more.hidden=!pos;
 }
 more.onclick=page;page();
 el('analyse-temps').innerHTML=a.stats.slice(1).map(s=>card('Ø '+s.label,val(s.mean,'°C'),fmt(s.count,0)+' Messungen')).join('')+
   card('Ø Spreizung',val(a.spread,'K'),a.pairs+' gemeinsame Stundenfenster');
 el('analyse-quality').innerHTML=a.stats.map(s=>{
   const pct=Math.floor(s.coverage*100);
   return '<div class="an-row'+(pct<90||s.largest>3*s.interval+30?' warn':'')+'"><span>'+s.label+'</span><div><b>'+pct+' %</b><progress aria-label="Abdeckung '+s.label+'" max="100" value="'+pct+'"></progress></div><small>'+(s.count?fmt(s.count,0)+' Werte · größter Abstand '+duration(s.largest):'Keine Messwerte')+'</small></div>';
 }).join('');
 el('analyse-result').hidden=false;
}
// Optimisation, read-only. Uses hourly SD summaries and recorded state edges.
const optKeys=['0x0845','0x3906','0x3306','0x0804'];
function optSamples(blocks,start,until){
 const hours=new Map(),edges=new Map();
 for(const {keys,rows} of blocks)for(const r of rows){
   const [id,,count,first,last,mean,min,max,a,b,,,flags,gap,raw]=r,key=keys[id];
   if(!count||first<start||last>=until||first>last||flags||!Number.isFinite(mean))continue;
   if(key==='0x0845'&&[a,b,min,max].every(x=>x===0||x===1)){
     const h=Math.floor(first/3600);
     if(raw||gap<=390){edges.set(first,{v:a,h});edges.set(last,{v:b,h});}
   }
   const t=Math.floor(first/3600)*3600;
   if(raw||t<start||t+3600>until||last-first<2700||gap>(key==='0x3306'?930:390))continue;
   if(!hours.has(t))hours.set(t,{t});
   hours.get(t)[key]=mean;
 }
 const local=new Intl.DateTimeFormat('en-GB',{timeZone:'Europe/Berlin',hour:'2-digit',hourCycle:'h23'});
 const list=[...hours.values()].sort((a,b)=>a.t-b.t);
 for(const h of list)h.local=Number(local.format(h.t*1000));
 const pump=[];
 let previous=null,lastStart=null;
 for(const [t,p] of [...edges].sort((a,b)=>a[0]-b[0])){
   const linked=previous&&(t-previous.t<=390||(p.h===previous.h&&hours.get(p.h*3600)?.['0x0845']!=null));
   if(!linked)lastStart=null;
   else if(previous.v===0&&p.v===1){pump.push({t,short:lastStart!=null&&t-lastStart<3600});lastStart=t;}
   previous={...p,t};
 }
 return {list,pump};
}
function optPairs(days,mid){
 const early=days.filter(d=>d.t<mid&&d.demand>=3&&d.oil!=null);
 const pairs=[];
 for(const d of days){
   if(d.t<mid||d.oil==null||!(d.demand>=3))continue;
   early.sort((a,b)=>Math.abs(a.demand-d.demand)-Math.abs(b.demand-d.demand));
   if(early.length&&Math.abs(early[0].demand-d.demand)<=.1*d.demand)pairs.push([early.shift(),d]);
 }
 return pairs;
}
function recommendations(a,blocks,start,until,totalsByDay,model,price){
 const {list,pump}=optSamples(blocks,start,until);
 const cards=[],mean=xs=>xs.reduce((s,v)=>s+v,0)/xs.length;
 const n=(v,d=1)=>v.toLocaleString('de-DE',{maximumFractionDigits:d});
 const add=(name,level,confidence,fact,action)=>cards.push({name,level,confidence,fact,action});
 const missing=(name,fact,action)=>add(name,0,'Offen',fact,action);
 const runs=a.phases.filter(x=>x.on===1),short=runs.filter(x=>x.seconds<300).length,frac=short/runs.length;
 if(runs.length<5||a.stats[0].coverage<.75)missing('Brennertaktung',runs.length+' vollständige Freigaben. Mindestens fünf und 75 % Abdeckung erforderlich.','Einen längeren Zeitraum mit durchgehenden Brennerdaten wählen.');
 else add('Brennertaktung',frac>=.5?3:frac>=.25?2:1,runs.length>=20&&a.stats[0].coverage>=.95?'Hoch':'Mittel',
   short+' von '+runs.length+' Freigaben kürzer als 5 min. Ø '+n(a.avgOn/60)+' min je Freigabe.',
   frac>=.25?'Kurze Phasen mit der Speicherladung vergleichen. Treten sie im Heizbetrieb auf, Wärmeabnahme und Heizkurve M2 prüfen lassen. Ziel sind längere zusammenhängende Laufzeiten.':'Aktuelle Laufzeiten als Vergleich für die nächste ähnlich kalte Woche nutzen.');
 const heat=list.filter(h=>h.local>=8&&h.local<20&&h['0x3906']>=.8&&h['0x0845']===0&&
   ['0x0800','room_temperature','0x3306','0x080C'].every(k=>Number.isFinite(h[k]))).sort((a,b)=>a['0x0800']-b['0x0800']);
 const part=hs=>({out:mean(hs.map(h=>h['0x0800'])),flow:mean(hs.map(h=>h['0x080C'])),delta:mean(hs.map(h=>h.room_temperature-h['0x3306']))});
 const cold=part(heat.slice(0,heat.length>>1)),mild=part(heat.slice(heat.length>>1));
 if(heat.length<12||mild.out-cold.out<3)missing('Heizkurve M2',heat.length+' geeignete Heizstunden. Mindestens zwölf mit unterschiedlicher Witterung erforderlich.','Außen-, Vorlauf-, Govee- und Raumsollwerte bei laufender M2-Pumpe ohne Speicherladung vergleichen.');
 else{
   const slope=Math.abs(cold.delta-mild.delta)>=1,offset=Math.abs((cold.delta+mild.delta)/2)>=1;
   const line=x=>n(x.out)+' °C außen, '+n(x.flow)+' °C Vorlauf, Raum minus Soll '+n(x.delta)+' K';
   add('Heizkurve M2',slope||offset?2:1,heat.length>=36?'Mittel':'Gering',line(cold)+'. Milderer Zeitraum mit '+line(mild)+'.',
    slope?'Neigung prüfen. Bei Kälte ist die Raumabweichung '+(cold.delta>mild.delta?'höher':'niedriger')+'. Fühlerplatz und Thermostatstellung zuerst prüfen, damit der Raum bei wechselndem Wetter gleichmäßig warm bleibt.':
    offset?'Niveau und Raumsoll M2 prüfen. Der Raum liegt über beide Gruppen hinweg eher '+(cold.delta>0?'über':'unter')+' dem Soll. Ziel ist weniger dauerhafte Abweichung.':'Kein deutlicher Hinweis auf eine unpassende Neigung oder ein verschobenes Niveau. Vergleich bei anderer Witterung wiederholen.');
 }
 const losses=[];
 for(let i=0;i<list.length;i++){
   if(list[i].local!==22)continue;
   for(let j=i;j<list.length&&j<i+9;j++){
     if(list[j].t-list[i].t!==(j-i)*3600||!Number.isFinite(list[j].room_temperature))break;
     if(list[j].local===5){losses.push(list[i].room_temperature-list[j].room_temperature);break;}
   }
 }
 if(!losses.length)missing('Nachtabsenkung','Kein vollständiges Nachtfenster mit Raumwerten.','Zeitraum mit mindestens einer Nacht von 22 bis 06 Uhr wählen.');
 else{
   const drop=mean(losses);
   add('Nachtabsenkung',Math.abs(drop)>=2||drop<-.5?2:1,losses.length>=5?'Mittel':'Gering',
    losses.length+' Nächte · Raumtemperatur von 22 bis 05 Uhr im Stundenmittel um '+n(Math.abs(drop))+' K '+(drop<0?'gestiegen.':'gesunken.'),
    drop>=2?'Morgendlichen Komfort mit dem Beginn der Heizzeit und dem reduzierten Raumsoll M2 abgleichen. Ziel ist eine rechtzeitige Erwärmung.':drop<-.5?'Nächtliche Wärmequellen und M2-Zeitprogramm prüfen. Ziel ist weniger unnötiges Aufheizen.':'Bei passendem Morgenkomfort das Zeitprogramm beibehalten. Der Temperaturverlauf allein belegt keine Einsparung.');
 }
 const wet=list.filter(h=>Number.isFinite(h['0x0845'])),temps=wet.map(h=>h['0x0804']).filter(Number.isFinite);
 const fast=pump.filter(p=>p.short).length;
 if(wet.length<12||wet.length*3600<(until-start)*.7)missing('Warmwasser',wet.length+' vollständige Stunden mit Ladepumpenstatus.','Mindestens zwölf Stunden und 70 % Abdeckung wählen. Die Speichertemperatur allein belegt keine Nachladung.');
 else add('Warmwasser',fast>=3&&fast>=pump.length*.4?3:fast?2:1,wet.length>=48&&temps.length>=24?'Mittel':'Gering',
   pump.length+' beobachtete Ladestarts, davon '+fast+' weniger als 60 min nach dem vorherigen Start.'+(temps.length?' Ø Speicher '+n(mean(temps))+' °C.':''),
   fast?'Ladezeiten mit Zapfungen und Zirkulationszeiten abgleichen. Bei häufigen Starts ohne Entnahme Speicherverluste prüfen lassen. Ziel sind weniger unnötige Nachladungen.':'Keine eng aufeinanderfolgenden Ladestarts beobachtet. Bei geänderten Nutzungszeiten erneut prüfen.');
 const days=[];
 for(const [t,rows] of totalsByDay){
   const weather=list.filter(h=>h.t>=t&&h.t<t+86400&&Number.isFinite(h['0x0800']));
   if(weather.length!==24)continue;
   const oil=fuelAmount(rows,model);
   if(oil!=null)days.push({t,oil,demand:mean(weather.map(h=>Math.max(0,16-h['0x0800'])))});
 }
 const pairs=optPairs(days,(start+until)/2);
 const source=model?'Laufzeit × '+n(model,2)+' l/h':'Regelungszähler';
 let potential=null;
 if(pairs.length<3)missing('Ölverbrauch & Witterung',days.length+' vollständige Tage · '+pairs.length+' passende Paare · '+source+'.','Mindestens drei Paare nötig. Einen längeren Zeitraum mit ähnlich kalten Tagen in beiden Hälften auswählen.');
 else{
   const before=mean(pairs.map(p=>p[0].oil)),after=mean(pairs.map(p=>p[1].oil)),delta=after-before;
   const positive=pairs.filter(([x,y])=>y.oil>x.oil).length;
   if(before<=0)missing('Ölverbrauch & Witterung','Kein positiver Referenzverbrauch.','Zähler und Vergleichszeitraum prüfen.');
   else{
     const pct=100*delta/before;
     add('Ölverbrauch & Witterung',pct>=20?3:pct>=10?2:1,pairs.length>=7?'Mittel':'Gering',
       pairs.length+' Paare · '+source+' · früher '+n(before,2)+' l/Tag, später '+n(after,2)+' l/Tag ('+(pct>0?'+':'')+n(pct)+' %).',
       pct>=10?'Zeitprogramme, Raumtemperatur und Warmwassernutzung vor und nach dem Anstieg vergleichen. Ziel ist die Rückkehr zum früheren Verbrauch bei vergleichbarem Komfort.':'Kein deutlicher Mehrverbrauch bei ähnlicher Witterung. Diesen Zeitraum als Vergleich aufbewahren.');
     if(pairs.length>=5&&positive>=pairs.length*.8&&pct>=10)potential=delta*pairs.length;
   }
 }
 if(potential==null)missing('Einsparpotenzial','Keine belastbare Liter- oder Kostenschätzung.','Mindestens fünf passende Tagespaare und ein wiederkehrender Mehrverbrauch sind erforderlich. Einzelne Auffälligkeiten werden nicht addiert.');
 else add('Einsparpotenzial',2,'Gering','Szenario · etwa '+n(potential)+' l'+(price>0?' bzw. '+n(potential*price,2)+' € bei '+n(price,4)+' €/l':' · kein Rechenpreis hinterlegt')+' für die '+pairs.length+' späteren Vergleichstage.',
   'Falls der frühere Verbrauch wieder erreichbar ist. Veränderte Nutzung berücksichtigen und nach einer einzelnen Änderung erneut vergleichen. Keine garantierte Ersparnis.');
 return cards;
}
function showOptimisation(cards){
 const names=['Daten fehlen','Unauffällig','Prüfen','Vorrangig prüfen'];
 const root=el('opt-cards');root.replaceChildren();
 const priority=[2,3,1,0];
 for(const c of [...cards].sort((a,b)=>priority[a.level]-priority[b.level])){
   const card=document.createElement('article');card.className='opt-card opt-'+c.level;
   for(const [tag,text] of [['small',names[c.level]],['h3',c.name],['p',c.fact],['p',c.action],['span','Verlässlichkeit · '+c.confidence]]){
     const node=document.createElement(tag);node.textContent=text;card.append(node);
   }
   root.append(card);
 }
 el('opt-results').hidden=false;
}
function resetAnalysis(){
 analysisRequest?.abort();analysisRequest=null;
 el('opt-results').hidden=true;el('opt-run').textContent='Empfehlungen berechnen';
 el('opt-note').textContent='Zeitraum wählen. Für den Witterungsvergleich sind 30 Tage empfehlenswert.';
 el('analyse-result').hidden=true;el('analyse-track').textContent='';el('analyse-list').textContent='';el('analyse-more').onclick=null;
 el('analyse-run').textContent='Zeitraum analysieren';
 el('analyse-note').textContent='Verwendet den Zeitraum aus „Verlauf & Vergleich“, unabhängig von der Kurvenauswahl.';
}
async function runAnalysis(opt=false){
 if(analysisRequest&&analysisRequest.optimisation===opt){resetAnalysis();return;}
 resetAnalysis();
 const controller=new AbortController(),token=selectionToken();
 controller.optimisation=opt;analysisRequest=controller;
 const button=el(opt?'opt-run':'analyse-run'),note=el(opt?'opt-note':'analyse-note');
 button.textContent='Abbrechen';
 const notify=text=>{if(analysisRequest===controller)note.textContent=text;};
 try{
   notify('SD-Tage prüfen …');
   const days=await archiveDaysList(controller);
   const windowRange=chartWindow();
   const recent=rangeTotals?.token===token&&!totalsError&&rangeTotals.end<=windowRange.end&&windowRange.end-rangeTotals.end<=60;
   const start=recent?rangeTotals.start:!archiveDate.value&&periodSelect.value==='all'&&days.length?days[0]:windowRange.start;
   const end=Math.min(recent?rangeTotals.end:windowRange.end,Math.floor(Date.now()/1000));
   const selected=days.filter(day=>day<=end&&day+86400>start);
   if(end<=start||!selected.length){notify('Keine SD-Daten im gewählten Zeitraum.');return;}
   const totals=rangeTotals?.token===token&&rangeTotals.start===start&&rangeTotals.end===end&&!totalsError?
      rangeTotals.values:await periodSummary(days,start,end,controller,notify);
   const blocks=[],daily=new Map();
   const tank=opt?tankData?.state:null,model=tank?.model??0,price=tank?.price;
   for(const day of selected){
     notify('Analyse · Tagesabschnitt '+(blocks.length+1)+' von '+selected.length);
     for(let attempt=0;;attempt++){
       const m=await readyDay(day,controller,notify);
       const ids=analysisFields.map(([key])=>key).concat(opt?optKeys:[]).map(key=>m.keys.indexOf(key)).filter(id=>id>=0);
       if(!ids.length){blocks.push({keys:m.keys,rows:[]});break;}
       const query='day='+day+'&from='+Math.max(day,start)+'&until='+Math.min(day+86400,end+1)+'&keys='+ids.join(',')+'&coarse=0&version='+m.bytes+'&boot='+m.bootHash;
       try{
         const reply=await readView('/api/archive/bins?'+query,controller,'json',true);
         if(reply.status===202)throw Object.assign(Error('Tagesindex wird aktualisiert'),{status:409});
         blocks.push({keys:m.keys,rows:reply.data});break;
       }catch(e){if(e.status!==409||attempt>=2)throw e;metaCache.delete(day);controller.archiveSnapshots?.delete(day);}
     }
     if(opt&&day>=start&&day+86400<=end+1){
       const rows=await daySummary(day,day,day+86399,controller,notify);
       daily.set(day,combineCounterSummaries([rows],day,day+86399));
     }
   }
   controller.signal.throwIfAborted();
   if(token!==selectionToken())return;
   const result=heatingAnalysis(start,end+1,blocks,totals);
   if(opt)showOptimisation(recommendations(result,blocks,start,end+1,daily,model,price));
   else showAnalysis(result,start,end+1);
   notify('Ausgewertet · '+fullStamp(start)+' – '+fullStamp(end)+' · Momentaufnahme'+(opt&&!tank?' · Tankbuch nicht geladen, Vergleich über Regelungszähler ohne Preis.':''));
 }catch(e){
   if(!controller.signal.aborted)notify('Analyse unvollständig · '+e.message+' · bitte erneut versuchen.');
 }finally{
   if(analysisRequest===controller){analysisRequest=null;button.textContent=opt?'Neu berechnen':'Neu analysieren';}
 }
}
el('analyse-run').onclick=()=>runAnalysis();
el('opt-run').onclick=()=>runAnalysis(true);
// Tank book calculations. No reduction for unusable contents is applied twice.
function tankState(entries,asOf){
 const all=entries.filter(e=>e.effective_at_s<=asOf);
 const voided=new Set(all.filter(e=>e.type==='void').map(e=>e.void_id));
 const active=all.filter(e=>!voided.has(e.id)&&e.type!=='void').sort((x,y)=>x.effective_at_s-y.effective_at_s||x.id-y.id);
 const config=active.findLast(e=>e.type==='config')||{nominal_l:8300,usable_l:8000,warning_percent:15};
 const reading=active.findLast(e=>e.type==='gauge'||e.type==='stock');
 const deliveries=active.filter(e=>e.type==='delivery');
 let cost=0,volume=0;
 for(const d of deliveries)if(d.total_eur!=null){volume+=d.litres;cost+=d.total_eur;}
 const added=active.slice(active.indexOf(reading)+1).reduce((n,e)=>n+(e.type==='delivery'?e.litres:0),0);
 const explicit=active.findLast(e=>e.type==='price')?.eur_per_l;
 return {config,reading,voided,added,model:active.findLast(e=>e.type==='model')?.litres_per_hour??0,price:explicit??(volume?cost/volume:null),explicit};
}
function tankOil(row){
 return row&&row.count>=2&&!row.incomplete&&!row.flags&&!row.resets&&Number.isFinite(row.value)&&row.value>=0?row.value:null;
}
function tankBalance(state,used){
 const {config,reading,added}=state;
 const value=reading?(used==null?null:reading.litres+added-used):config.usable_l*.23;
 if(value==null||value>config.usable_l+.001)return {invalid:value!=null,litres:null};
 return {litres:Math.max(0,value),below:value<-.001};
}
function tankForecast(now,litres,config,rates,history=[]){
 const base=rates[0],months=Array.from({length:12},()=>[]);
 const warm=history.filter(h=>h.temp>=16),cold=history.filter(h=>h.temp<16);
 const mean=arr=>arr.reduce((s,n)=>s+n,0)/arr.length;
 const floor=warm.length>=3?mean(warm.map(h=>h.oil)):null;
 const slope=floor!=null&&cold.length>=3?Math.max(0,cold.reduce((s,h)=>s+h.oil-floor,0)/cold.reduce((s,h)=>s+16-h.temp,0)):null;
 for(const h of history)months[new Date(h.day*1000).getUTCMonth()].push(h);
 const days=[],band=rates.filter(Number.isFinite);
 let seasonal=0;
 if(base!=null)for(let i=0;i<365;i++){
   const sample=months[new Date((now+i*86400)*1000).getUTCMonth()];
   let estimate=base;
   if(sample.length>=5){
     seasonal++;
     estimate=slope==null?mean(sample.map(h=>h.oil)):mean(sample.map(h=>floor+slope*Math.max(0,16-h.temp)));
   }
   days.push(estimate);
 }
 const sum=n=>days.length?days.slice(0,n).reduce((s,d)=>s+d,0):null;
 if(days.length)band.push(sum(365)/365);
 function reach(amount){
   if(amount==null)return null;
   if(amount<=0)return 0;
   let remaining=amount;
   for(let i=0;i<days.length;i++){
     if(days[i]>0&&remaining<=days[i])return i+remaining/days[i];
     remaining-=days[i];
   }
   return null;
 }
 const reserve=config.usable_l*config.warning_percent/100;
 return {sum,seasonal,floor,reach:reach(litres),warning:reach(litres==null?null:litres-reserve),
   low:band.length?Math.min(...band):null,high:band.length?Math.max(...band):null};
}
let tankData=null,tankController=null,tankBusy=false,tankReport=null,tankLast=0;
const tankNum=(n,d=1)=>Number.isFinite(n)?n.toLocaleString('de-DE',{maximumFractionDigits:d}):'—';
const tankUnit=(n,u,d)=>Number.isFinite(n)?tankNum(n,d)+' '+u:'—';
const tankEuros=n=>Number.isFinite(n)?n.toLocaleString('de-DE',{style:'currency',currency:'EUR'}):'—';
const tankCost=(n,p)=>n==null||p==null?null:n*p;
const tankNow=()=>Math.floor(Date.now()/1000);
function tankInputs(){
 const s=tankData?.state||tankState([],tankNow()),config=s.config;
 const kind=Number(el('tank-kind').value),reading=s.reading;
 const spec={
  1:['Nennvolumen (l)',config.nominal_l,1,1000000,1,'Nutzvolumen (l)',config.usable_l,1,1000000,1,'Die Warnschwelle gilt für die nutzbaren Liter. Eine frühere Ablesung behält ihre damalige Literzahl.'],
  2:['Schwimmer (%)',reading?Math.min(100,Math.round(reading.litres/config.usable_l*10000)/100):23,0,100,.01,'',0,0,0,1,''],
  3:['Geliefert (l)','',.1,1000000,.1,'Gesamtpreis (€) · optional','',.01,10000000,.01,'Gesamtbetrag inklusive Lieferung und Steuern. Ohne Preis bleibt diese Lieferung aus dem Preismittel heraus.'],
  5:['Nutzbarer Bestand (l)','',0,config.usable_l,.1,'',0,0,0,1,'Direkte Messung in Litern. Kein Abzug für unbrauchbare Reste.'],
  6:['Rechenpreis (€/l)',s.explicit??'',0,100,.0001,'',0,0,0,1,'Mit 0 wieder den Durchschnitt aus bekannten Lieferpreisen verwenden.']
 }[kind];
 for(const [key,i] of [['a',0],['b',5]]){
   const f=el('tank-'+key);el('tank-'+key+'-label').textContent=spec[i];
   Object.assign(f,{disabled:!spec[i],required:key==='a'||kind===1,min:spec[i+2],max:spec[i+3],step:spec[i+4],value:spec[i+1]});
 }
 el('tank-b-wrap').hidden=!spec[5];el('tank-c-wrap').hidden=kind!==1;
 Object.assign(el('tank-c'),{disabled:kind!==1,required:kind===1,value:config.warning_percent});
 el('tank-time').value=berlinWall(tankNow());
 el('tank-help').textContent=spec[10];tankGaugeHint();
}
function tankGaugeHint(){
 if(el('tank-kind').value!=='2')return;
 const size=tankData?.state.config.usable_l??8000;
 el('tank-help').textContent=tankUnit(el('tank-a').valueAsNumber*size/100,'l')+' nutzbar bei '+tankUnit(size,'l')+' Nutzvolumen. Wert und Zeitpunkt vor dem Speichern prüfen.';
}
function tankList(){
 const container=el('tank-entries');container.replaceChildren();
 const {entries,state}=tankData;
 for(const e of [...entries].reverse()){
   const row=document.createElement('div');row.className='an-row';
   const label=document.createElement('b'),info=document.createElement('small');
   label.textContent='#'+e.id+' · '+({gauge:'Ablesung',stock:'Bestand',delivery:'Lieferung',config:'Einstellungen',price:'Rechenpreis',model:'Tankgrundlage',void:'Storno'})[e.type];
   const desc={gauge:tankUnit(e.percent,'%',2)+' ≈ '+tankUnit(e.litres,'l'),stock:tankUnit(e.litres,'l'),
     delivery:tankUnit(e.litres,'l')+' · '+tankEuros(e.total_eur)+(e.total_eur?' · '+tankUnit(e.total_eur/e.litres,'€/l',4):''),
     config:tankUnit(e.nominal_l,'l')+' / '+tankUnit(e.usable_l,'l')+' · Warnung '+tankUnit(e.warning_percent,'%',2),
     price:e.eur_per_l?tankUnit(e.eur_per_l,'€/l',4):'Aus Lieferungen',model:e.litres_per_hour?'Brennerstunden × '+tankUnit(e.litres_per_hour,'l/h',2):'Ölzähler der Regelung',void:'Eintrag #'+e.void_id};
   info.textContent=fullStamp(e.effective_at_s)+' · '+desc[e.type];row.append(label,info);
   if(state.voided.has(e.id))label.textContent+=' · storniert';
   else if(e.type!=='void'){
     const cancel=document.createElement('button');cancel.type='button';cancel.textContent='Stornieren';
     cancel.onclick=()=>{if(confirm('Eintrag #'+e.id+' stornieren? Die Originaldaten bleiben im Tankbuch.'))saveTank(4,tankNow(),e.id);};
     row.append(cancel);
   }
   container.append(row);
 }
}
async function saveTank(kind,at,a,b=0,c=0){
 if(!tankData||tankBusy)return;
 tankBusy=true;el('tank-save').disabled=true;
 const feedback=el(kind===7?'fuel-feedback':'tank-feedback');el('fuel-save').disabled=true;feedback.textContent='Speicherung läuft …';
 try{
   await serviceRequest('tank',{rev:tankData.rev,kind,at,a,b,c});
   feedback.textContent='Eintrag auf SD gespeichert.';await readTank();
 }catch(e){feedback.textContent=e.message+' Vor einem erneuten Versuch bitte aktualisieren.';}
 finally{tankBusy=false;el('tank-save').disabled=!tankData;if(tankData)fuelStatus();}
}
el('tank-kind').onchange=tankInputs;el('tank-a').oninput=tankGaugeHint;
el('tank-edit').ontoggle=()=>{if(el('tank-edit').open)el('tank-time').value=berlinWall(tankNow());};
el('tank-form').onsubmit=event=>{
 event.preventDefault();
 try{
   const kind=Number(el('tank-kind').value),at=berlinEpoch(el('tank-time').value);
   const a=el('tank-a').valueAsNumber,b=Number(el('tank-b').value),c=el('tank-c').valueAsNumber;
   if(at>tankNow())throw Error('Der Zeitpunkt liegt in der Zukunft.');
   if(kind===1&&b>a)throw Error('Das Nutzvolumen darf das Nennvolumen nicht übersteigen.');
   const cfg=tankState(tankData.entries,at).config;
   if(kind===5&&a>cfg.usable_l)throw Error('Bestand größer als das damals eingestellte Nutzvolumen.');
   const fields={1:[a,b,Math.round(c*100)],2:[Math.round(a*100),cfg.usable_l],3:[Math.round(a*10),Math.round(b*100)],5:[Math.round(a*10)],6:[Math.round(a*10000)]};
   if(kind===2&&cfg.usable_l!==tankData.state.config.usable_l&&!confirm('Damals galten '+cfg.usable_l+' l Nutzvolumen. Ablesung mit diesem Wert speichern?'))return;
   saveTank(kind,at,...fields[kind]);
 }catch(e){el('tank-feedback').textContent=e.message;}
};
function compareGauge(){
 const [a,b,x,m]=['start-pct','end-pct','extra','counter'].map(key=>el('tank-'+key).valueAsNumber);
 const k=(tankData?.state.config.usable_l??8000)/100,delta=(a-b)*k+x;
 el('tank-check').textContent=!(a>=0&&a<=100&&b>=0&&b<=100&&x>=0&&delta>=0)?'Bitte Ablesungen und Lieferungen prüfen.':
  'Grob geschätzt '+tankUnit(delta,'l')+' verbraucht. Ein Prozentpunkt entspricht '+tankUnit(k,'l')+'.'+(m>=0?' Differenz zum Zähler (Schätzung minus Zähler) '+tankUnit(delta-m,'l')+'.':'');
}
for(const id of ['start-pct','end-pct','extra','counter'])el('tank-'+id).oninput=compareGauge;
function fuelAmount(rows,model){
 const value=tankOil(rows?.[model?'0x08A7':'0x7574']);
 return value==null?null:value*(model||1);
}
function fuelModel(){
 return el('fuel-source').value==='hours'?Number(el('fuel-rate').value):0;
}
function fuelStatus(){
 const model=fuelModel(),changed=model!==tankData.state.model;
 const name=model?'Brennerstunden × '+tankUnit(model,'l/h',2):'Ölzähler der Regelung';
 el('fuel-status').textContent=(changed?'Vorschau · ':'Aktiv · ')+name+
   ' · Gilt für den gesamten Zeitraum ab Ablesung und die Prognose. Der Originalzähler und die separate Öl-Schätzung bleiben unverändert.'+
   (!model?' Der Vergleichswert dient nur der Vorschau.':'');
 el('fuel-save').disabled=!changed||tankBusy;
}
function fuelReport(raw,model){
 const rates=[],past=[];let basis='';
 for(const [label,rows] of raw.periods){
   const amount=fuelAmount(rows,model);past.push([label,amount]);
   if((label==='7 Tage'||label==='30 Tage')&&amount!=null){rates.unshift(amount/parseInt(label));basis=label;}
 }
 const key=model?'0x08A7':'0x7574',total=raw.history?.[key];
 if(!rates.length&&total?.count>=2&&total.last-total.first>=172800&&raw.now-total.last<=(model?90:1830)&&!total.flags&&!total.resets&&Number.isFinite(total.value)&&total.value>=0){
    rates.push(total.value*(model||1)*86400/(total.last-total.first));basis='verfügbare Historie';
 }
 const weather=raw.weather?.filter(h=>h[key]!=null).map(h=>({day:h.day,temp:h.temp,oil:h[key]*(model||1)}));
 return {now:raw.now,used:raw.empty?0:fuelAmount(raw.since,model),past,rates,basis,weather};
}
function fuelComparison(raw){
 const factor=Number(el('fuel-rate').value);
 const periods=raw.since?[['Seit Ablesung',raw.since],...raw.periods]:raw.periods;
 return '<table><thead><tr><th>Zeitraum</th><th>Laufzeit</th><th>Regelung</th><th>Bei '+tankUnit(factor,'l/h',2)+'</th><th>Differenz</th><th>Regelung je h</th></tr></thead><tbody>'+periods.map(([label,rows])=>{
   const hours=tankOil(rows['0x08A7']),meter=fuelAmount(rows,0),estimate=fuelAmount(rows,factor);
   const delta=meter==null||estimate==null?null:estimate-meter;
   return '<tr><td>'+label+'</td><td>'+tankUnit(hours,'h',2)+'</td><td>'+tankUnit(meter,'l',2)+'</td><td>'+tankUnit(estimate,'l',2)+'</td><td>'+tankUnit(delta,'l',2)+'</td><td>'+tankUnit(hours>0&&meter!=null?meter/hours:null,'l/h',2)+'</td></tr>';
 }).join('')+'</tbody></table>';
}
function fuelPreview(){
 if(!tankData)return;
 el('fuel-feedback').textContent='';
 paintTank();
}
el('fuel-source').onchange=fuelPreview;el('fuel-rate').oninput=fuelPreview;
el('fuel-form').onsubmit=e=>{
 e.preventDefault();if(!tankData||el('fuel-save').disabled)return;
 saveTank(7,tankNow(),Math.round(fuelModel()*100));
};
function paintTank(){
 if(!el('fuel-rate').checkValidity()){
   el('fuel-save').disabled=true;el('fuel-status').textContent='Bitte 0,01 bis 100 l/h eingeben. Anzeige noch unverändert.';return;
 }
 compareGauge();
 const {reading,config,price,added,explicit}=tankData.state;
 fuelStatus();
 const r=tankReport?fuelReport(tankReport,fuelModel()):null,used=r?.used??null, balance=tankBalance(tankData.state,used);
 const qty=balance.litres,shown=qty??reading?.litres, pct=shown*100/config.usable_l;
 const est=tankForecast(r?.now||tankNow(),qty,config,r?.rates||[],r?.weather||[]);
 const fmtDate=n=>new Date(((r?.now||tankNow())+n*86400)*1000).toLocaleDateString('de-DE',{timeZone:'Europe/Berlin'});
 const tile=(name,number,note)=>'<article><small>'+name+'</small><b>'+number+'</b><small class="an-sub">'+note+'</small></article>';
 el('tank-caption').textContent=!reading?'Vorschau · noch nicht gespeichert':qty==null?'Letzte Ablesung':'Geschätzter Nutzvorrat';
 el('tank-litres').textContent='≈ '+tankUnit(shown,'l',0);
 el('tank-percent').textContent=tankUnit(pct,'%',1)+' von '+tankUnit(config.usable_l,'l',0);
 el('tank-fill').style.height=Math.min(100,pct)+'%';
 el('tank-limit').style.bottom=config.warning_percent+'%';
 el('tank-stats').innerHTML=tile('Reichweite',est.reach==null?(qty>0&&est.sum(365)>0&&est.sum(365)<qty?'über 1 Jahr':'—'):tankUnit(Math.floor(est.reach),'Tage',0),est.reach!=null?'Bis etwa '+fmtDate(est.reach):'Prognose bis 365 Tage')+
   tile('Warnschwelle',tankUnit(config.warning_percent,'%',2),est.warning!=null?(est.warning===0?'Bereits erreicht':'Erreicht ca. '+fmtDate(est.warning)):tankUnit(config.usable_l*config.warning_percent/100,'l'))+
   tile('Ölwert',tankEuros(tankCost(qty,price)),price==null?'Preis eintragen':tankUnit(price,'€/l',4)+(explicit?' · manuell':' · Liefermittel'));
 const warnings=[];
 if(!reading)warnings.push('23 % sind ein Schätzwert. Bitte Ablesung und Datum im Tankbuch bestätigen. Bis dahin bleibt der Vorschauwert unverändert.');
 if(balance.invalid)warnings.push('Rechnerischer Bestand über dem Nutzvolumen. Lieferungen und Ablesung prüfen.');
 else if(balance.below)warnings.push('Rechnerisch aufgebraucht. Bitte am Tank kontrollieren.');
 else if(reading&&qty==null)warnings.push('Noch keine vollständige Zählerdifferenz seit der Ablesung. Die gewählte Datenquelle benötigt vollständige Messwerte an beiden Grenzen.');
 if(est.warning===0)warnings.push('Vorrat an oder unter der Warnschwelle.');
 el('tank-warning').textContent=warnings.join(' ');el('tank-warning').hidden=!warnings.length;
 el('tank-note').textContent=tankUnit(config.nominal_l,'l',0)+' Nennvolumen · '+tankUnit(config.usable_l,'l',0)+' nutzbar'+
  (reading?' · Ablesung '+fullStamp(reading.effective_at_s)+' · danach geliefert '+tankUnit(added,'l')+' · verbraucht '+tankUnit(used,'l',2):' · 0 % = kein nutzbares Heizöl');
 const table=(title,rows)=>'<table><thead><tr><th>'+title+'</th><th>Öl</th><th>Kosten</th></tr></thead><tbody>'+rows.map(([key,v])=>'<tr><td>'+key+'</td><td>'+tankUnit(v,'l',1)+'</td><td>'+tankEuros(tankCost(v,price))+'</td></tr>').join('')+'</tbody></table>';
 el('fuel-compare').innerHTML=r?fuelComparison(tankReport):'';
 el('tank-tables').innerHTML=r?table('Verbrauch',r.past)+table('Prognose',[7,30,90,365].map(n=>[n+' Tage',est.sum(n)])):'';
 el('tank-model').textContent=!r?'Warte auf SD-Zählerstände …':[
  'Stand '+fullStamp(r.now),r.rates.length?'Basis '+tankUnit(r.rates[0],'l/Tag',2)+' ('+r.basis+')':'Keine belastbare Verbrauchsrate. Mindestens 48 h mit vollständigen Zählerständen erforderlich.',
  Math.round(est.high*300)>Math.round(est.low*300)?'30-Tage-Szenarien '+tankNum(est.low*30)+' bis '+tankUnit(est.high*30,'l'):null,
  r.rates.length&&!est.seasonal?'Konstante Hochrechnung ohne Saisonkorrektur. Lange Zeiträume sind entsprechend unsicher.':null,
  r.weather?'Saisonmodell für '+est.seasonal+' von 365 Tagen. Übrige Tage verwenden die Basisrate. '+(est.floor!=null?'Grundverbrauch an warmen Tagen (ab 16 °C) '+tankUnit(est.floor,'l/Tag',2):'Zu wenige warme Tage für eine Grundlast.') : null,
  'Striche kennzeichnen fehlende oder unvollständige Angaben.'
 ].filter(Boolean).join(' · ');
}
async function readTank(){
 tankController?.abort();tankController=null;tankReport=null;el('fuel-save').disabled=true;
 el('tank-save').disabled=true;
 try{
   const text=await (await serviceRequest('tank')).text();
   const entries=tankJournal(text);
   tankData={rev:text.length,entries,state:tankState(entries,tankNow())};
   el('fuel-source').value=tankData.state.model?'hours':'meter';
   el('fuel-rate').value=(tankData.state.model||2.2).toFixed(2);
   tankInputs();tankList();paintTank();el('tank-save').disabled=false;
   if(oilHistory||oilStarted)refreshTank(false);
 }catch(e){
   tankData=null;el('fuel-compare').textContent='';el('fuel-status').textContent='';el('tank-note').textContent='Tankbuch nicht verfügbar · '+e.message;
   for(const name of ['litres','percent','stats','warning','entries','tables','model'])el('tank-'+name).textContent='';
   el('tank-fill').style.height='0%';
 }
}
async function refreshTank(season){
 if(!tankData)return;
 tankController?.abort();
 const controller=new AbortController();tankController=controller;
 const button=el('tank-season'),note=el('tank-model');
 button.textContent='Berechnung abbrechen';
 const notify=text=>{if(controller===tankController)note.textContent=text;};
 try{
   notify('Ölzähler aus dem SD-Archiv werden ausgewertet …');
   const days=await archiveDaysList(controller);
   if(!days.length)throw Error('Keine SD-Tage vorhanden.');
   const now=tankNow(),today=berlinEpoch(berlinWall(now).slice(0,10)+'T00:00');
   const yesterday=berlinEpoch(berlinWall(today-3600).slice(0,10)+'T00:00');
   const year=berlinEpoch(berlinWall(now).slice(0,4)+'-01-01T00:00');
   const memo=new Map();
   async function range(from,to=now){
     controller.signal.throwIfAborted();
     if(from>=to||from<days[0]-1830)return {};
     const k=from+'/'+to;
     if(!memo.has(k))memo.set(k,await periodSummary(days,from,to,controller,notify));
     return memo.get(k);
   }
   const {reading,added}=tankData.state,empty=reading?.litres===0&&!added;
   const since=reading&&!empty?await range(reading.effective_at_s):null;
   const periods=[];
   for(const [label,start,end] of [['Heute',today,now],['Gestern',yesterday,today-1],['7 Tage',now-7*86400,now],['30 Tage',now-30*86400,now],['Seit Jahresbeginn',year,now]]){
     const result=await range(start,end);periods.push([label,result]);
     const meter=result['0x7574'],input=el('tank-counter');
     if(meter?.lastValue>=0&&now-meter.last<=1830&&!meter.flags&&!input.dataset.edited){
       input.value=Number(meter.lastValue.toFixed(2));
       el('tank-stamp').textContent='Zählerstand laut SD vom '+fullStamp(meter.last)+' · nur bei unverändertem Zähler seit Start vergleichbar.';
     }
   }
   // Reuse the same archive read for both models when no complete week is available.
   const hasRate=model=>periods.some(([label,rows])=>(label==='7 Tage'||label==='30 Tage')&&fuelAmount(rows,model)!=null);
   const history=hasRate(0)&&hasRate(1)?null:await range(days[0]);
   const weather=season?[]:tankReport?.weather;
   if(season){
     const selected=days.filter(day=>day>=now-366*86400&&day+86400<=now);
     for(const [i,day] of selected.entries()){
       notify('Saisonvergleich · '+(i+1)+' von '+selected.length+' SD-Tagen');
       const data=await daySummary(day,day,day+86399,controller,notify);
       const totals=combineCounterSummaries([data],day,day+86399),sample={day};
       for(const key of ['0x7574','0x08A7'])sample[key]=totals[key]?.count>=36?tankOil(totals[key]):null;
       if(sample['0x7574']==null&&sample['0x08A7']==null)continue;
       const meta=await readyDay(day,controller,notify),id=meta.keys.indexOf('0x0800');
       if(id<0)continue;
       const reply=await readView('/api/archive/bins?day='+day+'&from='+day+'&until='+(day+86400)+'&keys='+id+'&coarse=1&version='+meta.bytes+'&boot='+meta.bootHash,controller,'json',true);
       if(reply.status!==200)throw Error('Tagesindex noch nicht bereit.');
       let count=0,sum=0;
       for(const row of reply.data){count+=row[2];sum+=row[2]*row[5];}
       if(count>=480)weather.push({...sample,temp:sum/count});
     }
   }
   controller.signal.throwIfAborted();
   if(controller!==tankController)return;
   tankReport={now,empty,since,periods,history,weather};tankLast=Date.now();paintTank();
 }catch(e){
   if(!controller.signal.aborted)notify('Berechnung unvollständig · '+e.message+' · bitte aktualisieren.');
 }finally{if(controller===tankController){tankController=null;button.textContent='Temperatur & Saison einbeziehen';}}
}
el('tank-counter').oninput=()=>{el('tank-counter').dataset.edited='1';el('tank-stamp').textContent='Manuell eingetragen';compareGauge();};
el('tank-season').onclick=()=>{
 if(tankController){tankController.abort();el('tank-model').textContent='Berechnung abgebrochen.';}
 else refreshTank(true);
};
el('tank-refresh').onclick=()=>{if(!tankBusy)readTank();};
tankInputs();
setTimeout(readTank,2500);
initViews(document);
window.dashboardReady=true;
</script></html>)HTML";
