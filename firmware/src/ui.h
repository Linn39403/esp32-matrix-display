static const char page[] PROGMEM = R"HTML(<!doctype html>
<html lang=en><meta charset=utf-8><meta name=viewport content="width=device-width,initial-scale=1">
<title>Matrix display</title><link rel=icon href="data:,">
<style>
*{box-sizing:border-box}body{margin:0;background:#0c101c;color:#f1f4ff;font:16px system-ui}main{max-width:840px;margin:auto;padding:30px 16px}.row{display:flex;gap:10px;align-items:center;flex-wrap:wrap}h2{font-size:18px;margin:0 0 16px}small,p,label{color:#aab5d0;font-size:14px;line-height:1.6}section{background:#161d30;border:1px solid #2b354e;border-radius:18px;padding:20px;margin:16px 0}input,button{border:1px solid #404d6a;padding:12px;border-radius:10px;background:#0f1526;color:inherit;font:inherit;min-width:0}input{flex:1;width:100%}button{cursor:pointer;background:#98b6ff;color:#101939;font-weight:650}button:disabled{opacity:.45}b,.up{color:#98b6ff}.down,#msg{color:#ff998c}#chips button{font:14px monospace;color:#f1f4ff;background:#252f4b;padding:8px;margin:5px 5px 0 0}#chips{margin:10px 0 20px}article{display:grid;grid-template-columns:1fr auto;gap:5px;padding:14px 0;border-top:1px solid #303b56;font:16px monospace}article span{text-align:right}article small{grid-column:1/-1}summary{cursor:pointer}label{display:block;margin:12px 0}#rate{max-width:108px}#msg{overflow-wrap:anywhere}

main{max-width:1080px}
.layout{display:grid;grid-template-columns:1fr 1fr;gap:18px}.layout section{margin:0;min-width:0}
h2{font-size:20px;letter-spacing:-.5px}button:hover{filter:brightness(1.12)}
#status{color:#bcc9ed;margin:0 0 12px}#msg,#feedback{color:#b8cbff;margin:0;font-size:14px}
.actions{display:flex;align-items:center;gap:12px;flex-wrap:wrap;margin-top:18px}
section{padding:24px}select{font:inherit;color:inherit;background:#10182b;padding:12px;width:100%;border:1px solid #404d6a;border-radius:10px}
input[type=range]{padding:0;height:26px;accent-color:#91adff;cursor:pointer}
output{float:right;color:#d5dfff;font-weight:600}
#screen label{color:#ecf0ff;margin-bottom:4px}
.ends{display:flex;justify-content:space-between;font-size:12px;color:#aab5d0}
#hint,#pace{font-size:13px;margin-top:6px}
#quotes{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(100%,285px),1fr));column-gap:24px}
article{padding:18px 0}.up{color:#9ec3ff}.down{color:#ffa184}
@media(max-width:750px){.layout{grid-template-columns:1fr}main{padding:16px 12px}section{padding:18px}}


.row label{min-width:0;flex:1} .row select{width:auto;flex:1;min-width:105px}#chips span{cursor:grab;display:inline-flex;align-items:center;padding:4px 4px 4px 10px;margin:4px 6px 0 0;background:#252f4b;border-radius:10px;gap:3px;font-size:14px}
#chips button{padding:3px 6px;margin:0;border:0;color:#c0d5ff;font:20px system-ui}
.minor{background:#273659;color:#ccdcff;font-size:14px}
section{scroll-margin:16px}#system details{padding:14px 0;border-bottom:1px solid #303b56}
#system h2{margin-bottom:2px}summary{color:#c3d5ff;font-weight:600}
#system code{color:#e2eaff}#system .row input{flex-basis:185px}
#restartMsg{display:block;margin-top:10px}footer{margin-top:18px}
@media(max-width:540px){.row{gap:6px}.row select{padding:10px 4px}#chips button{padding:6px 9px}}
[hidden]{display:none!important}#studio{background:linear-gradient(125deg,#1b2540,#151c2e 75%)}
#workspace{border:0;padding:0;margin:0;min-width:0}
.between{justify-content:space-between}.between h2,.between label{margin:0}
#studio a{color:#aecaff;font-size:14px;text-underline-offset:3px}
#liveMode{border:1px solid #384765;border-radius:30px;padding:3px 11px;color:#c0d5ff}
#sources{width:fit-content;max-width:100%;margin:19px 0;gap:2px;background:#0b1121;border-radius:12px;padding:4px;flex-wrap:nowrap}
#sources button{border:0;background:transparent;padding:9px 16px;font-size:15px;color:#b7c6e6;white-space:nowrap}
#sources [aria-pressed=true]{background:#34466c;color:white;box-shadow:0 1px 4px #050b19}
.desk{display:grid;grid-template-columns:minmax(0,1.65fr) minmax(285px,1fr);gap:26px}
.bezel{background:#070a11;padding:clamp(6px,1vw,12px);border-radius:14px;border:1px solid #44526d;box-shadow:inset 0 2px 6px #0009}
#matrix{display:block;width:100%;aspect-ratio:4;user-select:none}
#matrix.edit{touch-action:none;cursor:crosshair}
#matrix:focus-visible{outline:2px solid #97bfff}#studio .minor{padding:7px 11px}
.under{margin:10px 0;gap:6px}#caption{font-size:13px}
#studio p{margin:6px 0 10px}#studio label,#chars{color:#c1cce3}#studio #note{margin-top:6px}
#studio #sent{margin-bottom:0;color:#bdd4ff;overflow-wrap:anywhere}
#studio #fit{display:block;font-size:13px;margin-top:5px}
#icons{gap:6px}#icons button{padding:5px 8px;font:20px system-ui;min-width:36px;background:#24304b;color:#e7eeff}
#icons button:hover,#studio .minor:hover{background:#384c74}
@media(max-width:760px){.desk{grid-template-columns:minmax(0,1fr);gap:10px}#sources button{padding:9px 11px;font-size:14px}#sources{margin:14px 0}#studio{padding:16px}#liveMode{font-size:12px}.under{margin-bottom:4px}}
#stop{font:600 20px monospace;letter-spacing:.16em;margin-top:5px}
#busPicker{margin:12px 0}
#busPicker button{font-size:13px}
#busCount{font-weight:600;font-size:14px}
#busChoices{display:grid;grid-template-columns:repeat(auto-fill,minmax(72px,1fr));gap:6px;margin:10px 0 4px}
#busChoices label{display:flex;align-items:center;justify-content:center;gap:6px;padding:9px 3px;cursor:pointer;border:1px solid #40506d;background:#111a2c;border-radius:9px;margin:0;font:600 14px system-ui;overflow-wrap:anywhere}
#busChoices label:has(:checked){color:#e4edff;background:#283f68;border-color:#6187cb}
#busChoices input{flex:none;width:15px;height:15px;margin:0;accent-color:#9fbeff}
#busChoices .absent{border-style:dashed}
#busHelp{display:block;margin:6px 0;font-size:13px}
#arrivalTable{width:100%;border-collapse:collapse;text-align:right;font-size:15px;font-variant-numeric:tabular-nums}
#arrivalTable :is(td,th){padding:9px 0;border-bottom:1px solid #34405b}
#arrivalTable th{font-size:13px;color:#b7c6e6;font-weight:500}
#arrivalTable :is(td,th):first-child{text-align:left}
#arrivalTable td:first-child{color:#aecaff;font-weight:700}
#arrivalTable td:nth-child(2){color:#ffc193;font-weight:600}
@media(max-width:510px){#sources{display:grid;width:100%;grid-template-columns:1fr 1fr}}
#device{border-top:1px solid #303b56;margin-top:20px}
#device>summary{padding:18px 0;font-size:16px}
#device>summary:focus-visible{outline:2px solid #97bfff}
#device>summary small{margin-left:10px;font-weight:400}
#stockSettings footer{margin:14px 0;font-size:13px}
#styleMsg,#wifiMsg{font-size:14px;color:#bdd4ff}
@media(max-width:760px){
 #device>summary small{display:block;margin:4px 0 0 18px}
 .desk.bus .previewPane{display:contents}
 .desk.bus .tools{grid-row:3}
 .desk.bus #arrivalTable{grid-row:4}
}
#sources{width:100%;display:grid;grid-template-columns:repeat(7,minmax(0,1fr))}
#sources button{padding:11px 3px;font-size:14px}
@media(max-width:920px){#sources{grid-template-columns:repeat(4,minmax(0,1fr))}}
@media(max-width:530px){#sources{grid-template-columns:repeat(2,minmax(0,1fr))}}
.fields,.stats{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:8px}
.fields input,#target,#area,#countType{margin-top:5px;padding:10px 7px}
.fields label{margin:4px 0}
.stats{margin:14px 0}
.stats div{border-radius:10px;background:#0f1627;padding:12px 8px;font-size:13px;color:#adbfdf}
.stats strong{display:block;margin-top:5px;font:600 clamp(15px,2vw,19px) system-ui;color:#f5f7ff}
#timerActions{margin:10px 0}
#timerStatus,#weatherStatus{color:#ccdaff;overflow-wrap:anywhere}
#progress{width:100%;accent-color:#ffa38b;height:9px}
#device>summary small{line-height:1.4}
#rules{margin:16px 0}
.rule{display:grid;grid-template-columns:minmax(120px,1fr) 1.5fr 2fr auto;gap:10px;align-items:center;margin-bottom:12px;border-top:1px solid #34405b;padding-top:12px}
.days{display:flex;gap:4px;flex-wrap:wrap}
.days button{font-size:13px;padding:8px 0;width:32px;background:#222d47;color:#cbd7ec}
.days [aria-pressed=true]{background:#98b6ff;color:#101939}
.rule select,.rule input{padding:10px 6px}
@media(max-width:800px){.rule{grid-template-columns:1fr 1fr}.days{grid-column:1/-1}.rule .remove{grid-column:1/-1;justify-self:start}}
#auto{width:auto;accent-color:#98b6ff}
#health{margin-bottom:12px}
@media(max-width:480px){#health{grid-template-columns:1fr 1fr}.fields input{font-size:16px}}
</style>
<main>
<p id=status>Connecting…</p>
<section id=studio>
<div class="row between"><h2>Matrix studio</h2><small id=liveMode>Reading display…</small></div>
<fieldset id=workspace disabled>
<div class=row id=sources aria-label="Display content">
<button data-kind=0 aria-pressed=false>Stocks</button>
<button data-kind=1 aria-pressed=false>Free text</button>
<button data-kind=2 aria-pressed=false>Pixel art</button>
<button data-kind=3 aria-pressed=false>Bus arrivals</button>
<button data-kind=4 aria-pressed=false>Weather</button>
<button data-kind=5 aria-pressed=false>Pomodoro</button>
<button data-kind=6 aria-pressed=false>Countdown</button>
</div>
<div class=desk><div class=previewPane>
<div class=bezel><canvas id=matrix width=1024 height=256 aria-label="32 by 8 LED preview"></canvas></div>
<div class="row between under"><div class=row><small id=feedLabel>Preview</small><small id=caption>32 × 8 LED preview</small></div><button class=minor id=viewMode hidden>Preview</button><button class=minor id=play hidden>Pause preview</button></div>
<div id=timerPanel hidden>
<progress id=progress value=0 max=100 aria-label="Timer progress"></progress>
<div class=row id=timerActions><button class=minor id=toggleTimer>Pause</button><button class=minor id=skip>Skip phase</button><button class=minor id=resetTimer>Reset</button></div>
<small id=timerStatus role=status></small>
<p>Closing the dashboard or switching tabs keeps the timer running. Showing another app or restarting the board ends a focus session or duration timer.</p></div>
<div id=weatherPanel hidden>
<div class=stats><div>Temp<strong id=temp>—</strong></div><div>Humidity<strong id=rh>—</strong></div><div>Rain chance<strong id=rain>—</strong></div></div>
<small id=weatherStatus></small></div>
<table id=arrivalTable hidden aria-label="Singapore bus arrival estimates">
<thead><tr><th>Service</th><th>Next</th><th>2nd</th><th>3rd</th></tr></thead>
<tbody id=arrivals></tbody></table>
</div>
<div class=tools>
<div id=stockTools hidden><strong>Show the watchlist</strong>
<p>Cycle through symbols, prices and daily changes. Manage your list <a href="#editor">below</a>.</p></div>
<div id=textTools hidden>
<div class="row between"><label for=note>Message</label><small id=chars></small></div>
<input id=note placeholder="Type your message…" autocomplete=off spellcheck=false>
</div>
<div id=artTools hidden>
<strong>Draw on the LEDs</strong>
<p>Tap or drag to draw. Start on a lit pixel to erase.</p>
<div class=row><button class=minor id=undo>Undo</button><button class=minor id=flip>Mirror</button><button class=minor id=clearArt>Clear</button></div>
</div>
<div id=busTools hidden>
<strong>Singapore bus arrivals</strong>
<label>Bus stop code<input id=stop type=text inputmode=numeric maxlength=5 pattern="[0-9]{5}" placeholder="00000" autocomplete=off></label>
<div id=busPicker hidden>
<div class="row between"><span id=busCount aria-live=polite></span>
<div class=row><button class=minor id=allBuses>Select all</button><button class=minor id=clearBuses>Clear</button></div></div>
<div id=busChoices role=group aria-label="Services to display"></div>
</div>
<small id=busHelp>Load a stop to choose services.</small>
<p>Updates every 30 seconds while active.</p>
<small>Estimates from LTA via <a href="https://github.com/cheeaun/arrivelah" target="_blank" rel="noreferrer">ArriveLah</a>. ARR means under a minute.</small>
</div>
<div id=weatherTools hidden><strong>Singapore weather</strong>
<label>Forecast area<select id=area></select></label>
<p>Temperature, humidity and rain chance for the current hour. Refreshes every 15 minutes while active.</p>
<small>Weather by <a href="https://open-meteo.com/" target="_blank" rel=noreferrer>Open-Meteo</a> · Areas from <a href="https://data.gov.sg/datasets/d_3f9e064e25005b0e42969944ccaf2e7a/view" target="_blank" rel=noreferrer>NEA</a></small></div>
<div id=pomTools hidden><strong>Focus sessions</strong>
<p>Alternate focus and break periods. The final focus round ends the session.</p>
<div class=fields>
<label>Focus (min)<input type=number id=focus min=1 max=99 required value=25></label>
<label>Break (min)<input type=number id=rest min=1 max=60 required value=5></label>
<label>Rounds<input type=number id=rounds min=1 max=12 required value=4></label></div>
<small>F = focus · B = break · P = paused</small></div>
<div id=countTools hidden><strong>Countdown</strong>
<label>Count down by<select id=countType><option value=duration>Duration</option><option value=event>Date and time</option></select></label>
<div class=fields id=durationFields>
<label>Hours<input type=number id=hours min=0 max=99 value=0 required></label>
<label>Minutes<input type=number id=mins min=0 max=59 value=5 required></label>
<label>Seconds<input type=number id=secs min=0 max=59 value=0 required></label></div>
<label id=eventFields hidden>Target in Singapore time (UTC+8)<input type=datetime-local id=target min="2024-01-01T00:00" max="2038-01-19T11:14" required></label>
<small id=countHint>Set up to 99 hours, 59 minutes and 59 seconds.</small></div>
<div id=customTools hidden>
<label id=iconLabel>Insert a symbol</label>
<div id=icons class=row></div>
<label for=motion>Effect</label><select id=motion>
<option value=0>Still</option><option value=1>Scroll left</option><option value=2>Scroll right</option>
<option value=3>Bounce</option><option value=4>Blink</option></select>
<small id=fit></small>
</div>
<div class=actions id=sendActions hidden><button id=show></button></div>
<p id=sent role=status></p>
</div></div></fieldset></section>
<div id=stockSettings hidden>
<section id=market>
<h2>Latest quotes <small> / USD</small></h2><small id=marketStatus></small><div id=quotes></div>
</section>
<div class=layout>
<section id=editor><h2>Watchlist <small id=count></small></h2>
<p>Drag to reorder or use ‹ ›. Select × to remove a ticker, then save.</p><form class=row id=add><input aria-label="Symbols" id=symbols disabled placeholder="AAPL, MSFT, NVDA" required><button>Add ticker</button></form>
<div id=chips></div>
<label for=rate>Refresh entire list every</label><div class=row><input id=rate type=number min=1 max=1440 required value=5><span>minutes</span></div><p id=pace></p>
<div class=actions><button id=save disabled>Save watchlist</button><span id=msg role=status></span></div></section>
<section id=reading><h2>Reading style</h2>
<label for=mode>Quote transitions</label>
<select id=mode disabled><option value=1>Pause &amp; read</option><option value=0>Continuous scroll</option></select>
<p id=hint>Show the ticker, price and daily change one at a time.</p>
<div class=actions><button id=applyStyle disabled>Apply style</button><span id=styleMsg role=status></span></div></section></div>
<footer><small>Yahoo Finance · Percent change from previous close. Quote times are local. Prices may be delayed.</small></footer>
</div>
<details id=device>
<summary>Device settings <small>Power, display, schedules and system</small></summary>
<div class=layout>
<section id=screen><h2>LED display</h2>
<div class=row><button class=minor id=power disabled>Display power</button><small id=powerMsg role=status></small></div>
<label for=speed>Scroll speed <output id=speedOut for=speed></output></label>
<input type=range min=1 max=10 value=5 id=speed disabled>
<div class=ends><span>Slower</span><span>Faster</span></div>
<label for=brightness>Brightness <output id=brightnessOut for=brightness></output></label>
<input type=range min=1 max=4 value=1 id=brightness disabled>
<div class=ends><span>Dim</span><span>Brighter</span></div>
<div class=actions><button id=apply disabled>Apply display</button><span id=feedback role=status></span></div></section>

<section id=night><h2>Night mode <small> / Singapore · UTC+8</small></h2>
<select id=nightMode aria-label="Night mode"><option value=0>Disabled</option><option value=1>Dim to minimum</option><option value=2>Turn display off</option></select>
<div class=row><label>Start<input type=time id=start required></label><label>End<input type=time id=end required></label></div>
<p id=nightStatus></p>
<div class=actions><button id=setNight>Save schedule</button><small id=nightMsg role=status></small></div></section>
</div>
<section id=automation><div class="row between"><h2>App schedule</h2><label><input type=checkbox id=auto disabled> Enabled</label></div>
<p>Switch apps at these times in Singapore (UTC+8). Select the days for each switch. Timers start from the saved settings. Expired date targets are skipped. A manual change lasts until the next switch.</p>
<div id=rules></div>
<div class=actions><button class=minor id=addRule disabled>Add switch</button><button id=saveRules disabled>Save app schedule</button><small role=status id=ruleMsg></small></div></section>
<section id=system><h2>System</h2>
<div class=stats id=health><div>Uptime<strong id=uptime>—</strong></div><div>Wi-Fi signal<strong id=signal>—</strong></div><div>Free heap<strong id=heap>—</strong></div></div>
<small id=build></small>
<details id=setup hidden><summary>Wi-Fi setup</summary>
<p>Enter the name and password of your 2.4 GHz network.</p>
<label>Network name<input id=ssid maxlength=32 autocomplete=off></label>
<label>Wi-Fi password<input id=pass type=password maxlength=63></label>
<div class=actions><button id=wifiSave disabled>Save Wi-Fi</button><span id=wifiMsg role=status></span></div></details>

<details><summary>Wi-Fi setup over USB</summary>
<p>Open a serial terminal at 115200 baud, 8N1. Disable local echo. Send <code>WIFI</code>, then enter your 2.4 GHz network name and password on separate lines. Send <code>SAVE</code> to test the connection. The board only saves working credentials.</p>
<p>Send <code>STATUS</code> for the device address. Press Ctrl+C to cancel setup. Saved credentials survive restarts and wireless updates.</p></details>
<details><summary>Wireless firmware update <small id=slot></small></summary>
<p>Select a signed .ota file. Older .tape files also work. The board verifies the signature before installing. Leave power connected until the dashboard returns.</p>
<div class=row><input type=file accept=".ota,.tape" id=file><button id=install disabled>Install update</button></div><p id=installMsg role=status></p></details>
<p>Restart the display and keep all saved settings.</p>
<button id=restart class=minor disabled>Restart device</button><small id=restartMsg role=status></small>
</section></details>
</main>
<script>
const el=id=>document.getElementById(id)
let list=[],init=false
const fields=['speed','brightness','mode']
function describe(){
 for(const k of fields.slice(0,2))el(k+'Out').textContent=el(k).value+' / '+el(k).max
 el('hint').textContent=+el('mode').value?'Each ticker, price and change pauses in the center. Long text scrolls.':'Each quote moves from right to left in one line.'
}
el('screen').oninput=()=>{describe();el('feedback').textContent='Unsaved changes'}
el('mode').onchange=()=>{describe();el('styleMsg').textContent='Unsaved changes'}
async function applyDisplay(style){
 const changes=style?{mode:el('mode').value}:{speed:el('speed').value,brightness:el('brightness').value}
 const body=new URLSearchParams(changes)
 el('apply').disabled=el('applyStyle').disabled=true
 await post('display',body,style?'styleMsg':'feedback')
 el('apply').disabled=el('applyStyle').disabled=waiting
}
el('apply').onclick=()=>applyDisplay(false)
el('applyStyle').onclick=()=>applyDisplay(true)
const clock=m=>[Math.floor(m/60),m%60].map(v=>String(v).padStart(2,'0')).join(':')
const minutes=k=>el(k).valueAsNumber/60000
let drag=-1,boot,waiting=false
const appNames=['Stocks','Free text','Pixel art','Bus arrivals','Weather','Pomodoro','Countdown']
let deviceOn=true
function addRule(m=480,mask=31,app=0){
 const r=document.createElement('div')
 r.className='rule'
 r.innerHTML='<input aria-label="Switch time" type=time required><select aria-label="Scheduled app"></select><div class=days></div><button class="minor remove">Remove</button>'
 r.querySelector('input').value=clock(m)
 const list=r.querySelector('select')
 appNames.forEach((name,i)=>list.add(new Option(name,i)))
 list.value=app
 ;['Mon','Tue','Wed','Thu','Fri','Sat','Sun'].forEach((name,i)=>{
  const btn=document.createElement('button')
  btn.textContent=name.slice(0,2);btn.setAttribute('aria-label',name)
  btn.setAttribute('aria-pressed',!!(mask&(1<<i)))
  btn.onclick=()=>btn.setAttribute('aria-pressed',btn.getAttribute('aria-pressed')!=='true')
  r.querySelector('.days').append(btn)
 })
 r.querySelector('.remove').onclick=()=>{r.remove();el('addRule').disabled=false}
 el('rules').append(r)
 el('addRule').disabled=el('rules').childElementCount>=12
}
el('addRule').onclick=()=>addRule()
el('saveRules').onclick=async()=>{
 if(!init||waiting||el('auto').disabled)return
 const rows=[...el('rules').children]
 const body=new URLSearchParams({enabled:+el('auto').checked,count:rows.length})
 for(const [i,r] of rows.entries()){
  const time=r.querySelector('input')
  if(!time.reportValidity())return
  const days=[...r.querySelectorAll('.days button')].reduce((n,b,j)=>n|(b.getAttribute('aria-pressed')==='true'?1<<j:0),0)
  if(!days){el('ruleMsg').textContent='Select at least one day per switch.';return}
  body.set('m'+i,time.valueAsNumber/60000);body.set('d'+i,days);body.set('a'+i,r.querySelector('select').value)
 }
 el('saveRules').disabled=true
 await post('schedule',body,'ruleMsg')
 el('saveRules').disabled=waiting
}
function powerLabel(){el('power').textContent=deviceOn?'Turn display off':'Turn display on'}
el('power').onclick=async()=>{
 el('power').disabled=true
 const next=!deviceOn
 if(await post('power',new URLSearchParams({on:+next}),'powerMsg')){deviceOn=next;powerLabel()}
 el('power').disabled=waiting
}
function extras(d){
 if(d.health){
  const [up,mem,signal,low]=d.health
  el('uptime').textContent=Math.floor(up/3600)+'h '+Math.floor(up/60%60)+'m'
  el('heap').textContent=Math.floor(mem/1024)+' KiB'
  el('signal').textContent=signal?signal+' dBm':'Offline'
  el('build').textContent='ESP32-C3'+(d.firmware?' v'+d.firmware:'')+' · '+d.slot+' · Lowest free heap '+Math.floor(low/1024)+' KiB'
  if(!init||!el('power').disabled){deviceOn=!!d.on;powerLabel();el('power').disabled=false}
  if(!init){
   el('auto').checked=!!d.schedule.enabled
   el('auto').disabled=el('addRule').disabled=el('saveRules').disabled=false
   d.schedule.rules.forEach(row=>addRule(...row))
  }
 }
 if(!init){
 el('start').value=clock(d.night[0]);el('end').value=clock(d.night[1]);el('nightMode').value=d.night[2]
 }
 boot=d.boot
 el('slot').textContent=' / '+d.slot
 el('install').disabled=el('restart').disabled=waiting||!Number.isInteger(boot)
 el('nightStatus').textContent=['Daytime brightness','Dimmed','Display off'][d.night[3]]
}
async function post(path,body,id){
 const dest=el(id);dest.textContent='Saving…'
 try{
 const r=await fetch('/'+path,{method:'POST',headers:{'X-Tape':'1'},body})
 dest.textContent=(await r.text())||(r.ok?'Saved':'Check your settings.')
 return r.ok
 }catch{dest.textContent='Connection lost. Reload to check settings.';return false}
}
el('setNight').onclick=()=>{
 if(!init||!el('start').reportValidity()||!el('end').reportValidity())return
 post('night',new URLSearchParams({mode:el('nightMode').value,start:minutes('start'),end:minutes('end')}),'nightMsg')
}
async function restartOrUpdate(path,body,id){
 const before=boot,msg=el(id)
 const busyButtons=['show','power','saveRules','apply','applyStyle','wifiSave','save','setNight','install','restart'].map(el)
 const oldStates=busyButtons.map(b=>b.disabled)
 waiting=true;if(typeof studio!=='undefined')studio.suspend()
 busyButtons.forEach(b=>b.disabled=true)
 msg.textContent=path==='restart'?'Requesting restart…':'Uploading firmware…'
 try{
  const r=await fetch('/'+path,{method:'POST',headers:{'X-Tape':'1'},body,signal:AbortSignal.timeout(60000)})
  if(!r.ok){msg.textContent=await r.text();return}
  msg.textContent='Restarting… Waiting for the device to reconnect.'
  el('status').textContent='Restarting…'
  const end=Date.now()+60000
  while(Date.now()<end){
   await new Promise(resolve=>setTimeout(resolve,2000))
   try{
    const reply=await fetch('/state',{cache:'no-store',signal:AbortSignal.timeout(3500)})
    const d=await reply.json()
    if(reply.ok && Number.isInteger(d.boot) && d.boot!==before){
     location.reload();return
    }
   }catch{}
  }
  msg.textContent='Restart not confirmed. Check the address on the display or send STATUS over USB.'
 }catch{msg.textContent='Connection lost. Check the device before trying again.'}
 finally{waiting=false;if(typeof studio!=='undefined')studio.connect();busyButtons.forEach((b,i)=>b.disabled=oldStates[i])}
}
el('restart').onclick=()=>{
 if(!init||waiting||!confirm('Restart the display? Saved settings will be kept. Unsaved edits will be lost.'))return
 restartOrUpdate('restart',new URLSearchParams({confirm:'restart'}),'restartMsg')
}
el('install').onclick=()=>{
 if(!init||waiting)return
 const file=el('file').files[0]
 if(!file||!/\.(ota|tape)$/i.test(file.name)){el('installMsg').textContent='Choose a signed .ota or .tape file.';return}
 if(!confirm('Install '+file.name+' and restart the board?'))return
 const form=new FormData();form.append('firmware',file)
 restartOrUpdate('update',form,'installMsg')
}
function move(i,j){
 if(i<0||j<0||j>=list.length||i===j)return
 list.splice(j,0,list.splice(i,1)[0]);draw()
}
function chip(s,i){
 const wrap=document.createElement('span');wrap.draggable=true
 wrap.ondragstart=e=>{drag=i;e.dataTransfer.setData('text/plain',s)}
 wrap.ondragend=()=>{drag=-1}
 wrap.ondragover=e=>e.preventDefault()
 wrap.ondrop=e=>{e.preventDefault();move(drag,i);drag=-1}
 wrap.append('⠿ '+s)
 for(const [text,name,fn] of [['‹','Move earlier',()=>move(i,i-1)],['›','Move later',()=>move(i,i+1)],['×','Remove',()=>{list.splice(i,1);draw()}]]){
 const b=document.createElement('button');b.textContent=text;b.title=name+' '+s;b.setAttribute('aria-label',b.title);b.onclick=fn;wrap.append(b)
 }
 return wrap
}
function draw(){
 el('count').textContent=' · '+list.length
 el('chips').replaceChildren(...list.map(chip))
 const min=Math.max(1,Math.ceil(list.length/30))
 el('rate').min=min
 if(+el('rate').value<min)el('rate').value=min
 el('pace').textContent='Minimum '+min+' min for this list. One request every 2 seconds or slower.'
 el('msg').textContent='Unsaved changes'
}
function append(){
 const a=el('symbols').value.toUpperCase().split(/[,\s]+/).filter(Boolean)
 const next=[...new Set([...list,...a])]
 if(next.length>300||a.some(s=>!/^[A-Z][A-Z0-9.-]{0,14}$/.test(s))||next.join(',').length>3000){
 el('msg').textContent='Use 1–15 characters per symbol (A–Z, digits, dot or dash). Up to 300 tickers and 3,000 characters including commas.';return false}
 list=next;el('symbols').value='';draw();return true
}
el('add').onsubmit=e=>{e.preventDefault();append()}
el('editor').oninput=()=>el('msg').textContent='Unsaved changes'
let pollTimer,polling=false
document.addEventListener('visibilitychange',()=>{
 clearTimeout(pollTimer)
 if(!document.hidden)poll()
})
async function poll(){
 if(polling||document.hidden)return
 clearTimeout(pollTimer)
 if(waiting){pollTimer=setTimeout(poll,5000);return}
 polling=true
 try{
 const r=await fetch('/state',{cache:'no-store',signal:AbortSignal.timeout(8000)});const d=await r.json()
 if(waiting||document.hidden)return
 // Keep background quote activity out of the shared connection line.
 const market=d.status.match(/^(Fetching quotes|Quote limit · paused for 60 s|Watchlist empty)/)?.[0]
 const connection=market?'Connected'+d.status.slice(market.length):d.status
 el('status').textContent=connection+(d.admin?' · Setup network':' · Home network')
 el('marketStatus').textContent=market||''
 extras(d)
 if(typeof studio!=='undefined')studio.sync(d)
 else el('liveMode').textContent='Refresh to load the editor'
 if(!init){for(const k of fields){el(k).value=d[k];el(k).disabled=false}describe();el('apply').disabled=el('applyStyle').disabled=false;list=d.list?d.list.split(','):[];el('rate').value=d.minutes;draw();el('msg').textContent='';el('setup').open=el('device').open=d.admin&&!d.ready;el('setup').hidden=!d.admin;el('wifiSave').disabled=!d.admin;init=true;el('symbols').disabled=false;el('save').disabled=false}
 el('quotes').replaceChildren(...d.rows.map(([s,p,c,t,error])=>{
 const a=document.createElement('article')
 const name=document.createElement('strong'),price=document.createElement('span'),info=document.createElement('small')
 name.textContent=s;price.textContent=p?'$'+p.toFixed(2)+(c==null?'':'  '+(c>=0?'+':'')+c.toFixed(2)+'%'):'—'
 price.className=c==null?'':c>=0?'up':'down'
 info.textContent=(error||'')+(t?'  '+new Date(t*1000).toLocaleString():'')
 a.append(name,price,info);return a}))
 if(!d.rows.length)el('quotes').textContent='Add a ticker to get started.'
 }catch{
  if(!waiting&&!document.hidden)el('status').textContent=
   typeof studio!=='undefined'&&studio.recent?.()?'Status update delayed':'Device unreachable · reconnecting…'
 }
 finally{
  polling=false
  if(!document.hidden)pollTimer=setTimeout(poll,5000)
 }
}
el('save').onclick=async()=>{
 if(!append()||!el('rate').reportValidity())return
 const changes={list:list.join(','),minutes:String(el('rate').valueAsNumber)}
 el('save').disabled=el('wifiSave').disabled=true
 await post('save',new URLSearchParams(changes),'msg')
 el('save').disabled=el('wifiSave').disabled=waiting
}
el('wifiSave').onclick=async()=>{
 if(!el('ssid').value){el('wifiMsg').textContent='Enter the network name.';return}
 el('save').disabled=el('wifiSave').disabled=true
 const body=new URLSearchParams({ssid:el('ssid').value,pass:el('pass').value})
 if(await post('save',body,'wifiMsg')){
  el('ssid').value=el('pass').value=''
  el('wifiMsg').textContent='Wi-Fi saved. Connecting…'
 }
 el('save').disabled=el('wifiSave').disabled=waiting
}
</script>
<script src="/studio.js"></script>
<script>poll()</script></html>)HTML";
