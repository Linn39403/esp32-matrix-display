static const char page[] PROGMEM = R"HTML(<!doctype html>
<html lang=en><meta charset=utf-8><meta name=viewport content="width=device-width,initial-scale=1">
<title>Tape • Stock ticker</title>
<style>
*{box-sizing:border-box}body{margin:0;background:#0c101c;color:#f1f4ff;font:16px system-ui}main{max-width:840px;margin:auto;padding:30px 16px}header,.row{display:flex;gap:10px;align-items:center;flex-wrap:wrap}header{justify-content:space-between}h1{margin:0;letter-spacing:-2px}h2{font-size:18px;margin:0 0 16px}small,p,label{color:#aab5d0;font-size:14px;line-height:1.6}section{background:#161d30;border:1px solid #2b354e;border-radius:18px;padding:20px;margin:16px 0}input,button{border:1px solid #404d6a;padding:12px;border-radius:10px;background:#0f1526;color:inherit;font:inherit;min-width:0}input{flex:1;width:100%}button{cursor:pointer;background:#98b6ff;color:#101939;font-weight:650}button:disabled{opacity:.45}b,.up{color:#98b6ff}.down,#msg{color:#ff998c}#chips button{font:14px monospace;color:#f1f4ff;background:#252f4b;padding:8px;margin:5px 5px 0 0}#chips{margin:10px 0 20px}article{display:grid;grid-template-columns:1fr auto;gap:5px;padding:14px 0;border-top:1px solid #303b56;font:16px monospace}article span{text-align:right}article small{grid-column:1/-1}summary{cursor:pointer}label{display:block;margin:12px 0}#rate{max-width:108px}#msg{overflow-wrap:anywhere}

main{max-width:1080px}header{padding-bottom:16px;border-bottom:1px solid #303b56}
.layout{display:grid;grid-template-columns:1fr 1fr;gap:18px}.layout section{margin:0;min-width:0}
h2{font-size:20px;letter-spacing:-.5px}button:hover{filter:brightness(1.12)}
#status{color:#bcc9ed}#msg,#feedback{color:#b8cbff;margin:0;font-size:14px}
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

nav{display:flex;gap:12px 22px;flex-wrap:wrap}nav a{color:#a9c5ff;text-decoration:none;font-weight:600;font-size:14px}nav a:hover{text-decoration:underline}
.row label{min-width:0;flex:1} .row select{width:auto;flex:1;min-width:105px}#chips span{cursor:grab;display:inline-flex;align-items:center;padding:4px 4px 4px 10px;margin:4px 6px 0 0;background:#252f4b;border-radius:10px;gap:3px;font-size:14px}
#chips button{padding:3px 6px;margin:0;border:0;color:#c0d5ff;font:20px system-ui}
.minor{background:#273659;color:#ccdcff;font-size:14px}
section{scroll-margin:16px}#system details{padding:14px 0;border-bottom:1px solid #303b56}
#system h2{margin-bottom:2px}summary{color:#c3d5ff;font-weight:600}
#system code{color:#e2eaff}#system .row input{flex-basis:185px}
#restartMsg{display:block;margin-top:10px}footer{margin-top:18px}
@media(max-width:540px){.row{gap:6px}.row select{padding:10px 4px}#chips button{padding:6px 9px}}
</style>
<main><header><h1><b>▥</b> Tape</h1><small>ESP32-C3 &nbsp; / &nbsp; US EQUITIES</small></header>
<p id=status>Connecting…</p>
<nav><a href="#market">Market</a><a href="#editor">Watchlist</a><a href="#screen">Display</a><a href="#night">Night mode</a><a href="#system">System</a></nav>
<section id=market>
<h2>Latest quotes <small> / USD</small></h2><div id=quotes></div>
</section>
<div class=layout>
<section id=screen><h2>LED display</h2>
<label for=mode>Reading style</label>
<select id=mode disabled><option value=1>Pause &amp; read</option><option value=0>Continuous scroll</option></select>
<p id=hint>Show the ticker, price and daily change one at a time.</p>
<label for=speed>Scroll speed <output id=speedOut for=speed></output></label>
<input type=range min=1 max=10 value=5 id=speed disabled>
<div class=ends><span>Slower</span><span>Faster</span></div>
<label for=brightness>Brightness <output id=brightnessOut for=brightness></output></label>
<input type=range min=1 max=4 value=1 id=brightness disabled>
<div class=ends><span>Dim</span><span>Brighter</span></div>
<div class=actions><button id=apply disabled>Apply display</button><span id=feedback role=status></span></div></section>
<section id=editor><h2>Watchlist <small id=count></small></h2>
<p>Drag to reorder or use ‹ ›. Select × to remove a ticker, then save.</p><form class=row id=add><input aria-label="Symbols" id=symbols disabled placeholder="AAPL, MSFT, NVDA" required><button>Add ticker</button></form>
<div id=chips></div>
<label for=rate>Refresh entire list every</label><div class=row><input id=rate type=number min=1 max=1440 required value=5><span>minutes</span></div><p id=pace></p>
<details id=setup hidden><summary>Wi-Fi setup</summary>
<p>Enter your 2.4 GHz network. Leave fields empty to keep saved settings. To change Wi-Fi, enter both network and password.</p>
<label>Network name<input id=ssid maxlength=32 autocomplete=off></label>
<label>Wi-Fi password<input id=pass type=password maxlength=63></label>
</details>
<div class=actions><button id=save disabled>Save watchlist</button><span id=msg role=status></span></div></section></div>
<div class=layout style="margin-top:18px">
<section id=night><h2>Night mode <small> / Singapore · UTC+8</small></h2>
<select id=nightMode aria-label="Night mode"><option value=0>Disabled</option><option value=1>Dim to minimum</option><option value=2>Turn display off</option></select>
<div class=row><label>Start<input type=time id=start required></label><label>End<input type=time id=end required></label></div>
<p id=nightStatus></p><p>Quotes continue to refresh overnight.</p>
<div class=actions><button id=setNight>Save schedule</button><small id=nightMsg role=status></small></div></section>
<section id=system><h2>System</h2>
<details><summary>Wi-Fi setup over USB</summary>
<p>Open a serial terminal at 115200 baud, 8N1. Disable local echo. Send <code>WIFI</code>, then enter your 2.4 GHz network name and password on separate lines. Send <code>SAVE</code> to test the connection. The board only saves working credentials.</p>
<p>Send <code>STATUS</code> for the device address. Press Ctrl+C to cancel setup. Saved credentials survive restarts and wireless updates.</p></details>
<details><summary>Wireless firmware update <small id=slot></small></summary>
<p>Select a signed .tape file. The board verifies the signature before installing. Leave power connected until the dashboard returns.</p>
<div class=row><input type=file accept=".tape" id=file><button id=install disabled>Install update</button></div><p id=installMsg role=status></p></details>
<p>Restart the ticker and keep your saved Wi-Fi, watchlist and display settings.</p>
<button id=restart class=minor disabled>Restart device</button><small id=restartMsg role=status></small>
</section></div>
<footer><small>Yahoo Finance · Percent change from previous close. Quote times are local. Prices may be delayed.</small></footer></main>
<script>
const el=id=>document.getElementById(id)
let list=[],init=false
const fields=['speed','brightness','mode']
function describe(){
 for(const k of fields.slice(0,2))el(k+'Out').textContent=el(k).value+' / '+el(k).max
 el('hint').textContent=+el('mode').value?'Each ticker, price and change pauses in the center. Long text scrolls.':'Each quote moves from right to left in one line.'
}
el('screen').oninput=()=>{describe();el('feedback').textContent='Unsaved changes'}
el('apply').onclick=async()=>{
 const body=new URLSearchParams()
 for(const k of fields)body.set(k,el(k).value)
 el('apply').disabled=true
 try{
 const r=await fetch('/display',{method:'POST',headers:{'X-Tape':'1'},body})
 el('feedback').textContent=await r.text()
 }catch{el('feedback').textContent='Connection lost. Try again.'}finally{el('apply').disabled=false}
}
const clock=m=>[Math.floor(m/60),m%60].map(v=>String(v).padStart(2,'0')).join(':')
const minutes=k=>el(k).valueAsNumber/60000
let drag=-1,boot,waiting=false
function extras(d){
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
 const busyButtons=['apply','save','setNight','install','restart'].map(el)
 const oldStates=busyButtons.map(b=>b.disabled)
 waiting=true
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
 finally{waiting=false;busyButtons.forEach((b,i)=>b.disabled=oldStates[i])}
}
el('restart').onclick=()=>{
 if(!init||waiting||!confirm('Restart Tape-C3? Saved settings will be kept. Unsaved edits will be lost.'))return
 restartOrUpdate('restart',new URLSearchParams({confirm:'restart'}),'restartMsg')
}
el('install').onclick=()=>{
 if(!init||waiting)return
 const file=el('file').files[0]
 if(!file||!file.name.endsWith('.tape')){el('installMsg').textContent='Choose a signed .tape file.';return}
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
async function poll(){
 if(waiting){setTimeout(poll,5000);return}
 try{
 const r=await fetch('/state',{cache:'no-store',signal:AbortSignal.timeout(8000)});const d=await r.json()
 if(waiting){setTimeout(poll,5000);return}
 el('status').textContent=d.status+(d.admin?' · Setup network':' · Home network')
 extras(d)
 if(!init){for(const k of fields){el(k).value=d[k];el(k).disabled=false}describe();el('apply').disabled=false;list=d.list?d.list.split(','):[];el('rate').value=d.minutes;draw();el('msg').textContent='';el('setup').open=!d.ready;el('setup').hidden=!d.admin;init=true;el('symbols').disabled=false;el('save').disabled=false}
 el('quotes').replaceChildren(...d.rows.map(([s,p,c,t,error])=>{
 const a=document.createElement('article')
 const name=document.createElement('strong'),price=document.createElement('span'),info=document.createElement('small')
 name.textContent=s;price.textContent=p?'$'+p.toFixed(2)+(c==null?'':'  '+(c>=0?'+':'')+c.toFixed(2)+'%'):'—'
 price.className=c==null?'':c>=0?'up':'down'
 info.textContent=(error||'')+(t?'  '+new Date(t*1000).toLocaleString():'')
 a.append(name,price,info);return a}))
 if(!d.rows.length)el('quotes').textContent='Add a ticker to get started.'
 }catch{el('status').textContent='Device unreachable · reconnecting…'}
 setTimeout(poll,5000)
}
el('save').onclick=async()=>{
 if(!append()||!el('rate').reportValidity())return
 el('save').disabled=true
 try{const r=await fetch('/save',{method:'POST',headers:{'X-Tape':'1'},body:new URLSearchParams({list:list.join(','),minutes:el('rate').value,ssid:el('ssid').value,pass:el('pass').value})})
 el('msg').textContent=await r.text()
 if(r.ok){for(const id of ['ssid','pass'])el(id).value='';el('setup').open=false}
 }catch{el('msg').textContent='Reload the dashboard to check settings.'}finally{el('save').disabled=false}}
poll()
</script></html>)HTML";
