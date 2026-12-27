#pragma once
static const char studioScript[] PROGMEM=R"STUDIO(
const studio=(()=>{
 const led=el('matrix'),ctx=led.getContext('2d'),note=el('note'),motion=el('motion')
 const names=appNames,sources=[...el('sources').children]
 const icons=[
  ['♥','Heart',[14,31,63,126,63,31,14]],
  ['★','Star',[8,40,60,31,60,40,8]],
  ['☺','Smile',[62,65,85,97,85,65,62]],
  ['☀','Sun',[73,42,28,127,28,42,73]],
  ['♫','Music',[96,112,31,5,101,117,31]],
  ['←','Left arrow',[8,28,42,73,8,8,8]],
  ['→','Right arrow',[8,8,8,73,42,28,8]],
  ['✓','Check',[16,32,64,32,16,8,4]],
  ['⚡','Lightning',[16,24,92,62,29,12,4]]
 ]
 const hex=bytes=>Array.from(bytes,n=>n.toString(16).padStart(2,'0')).join('')
 const unpack=s=>Uint8Array.from(s.match(/../g)||[],n=>parseInt(n,16))
 const unicode=document.createElement('canvas')
 unicode.width=unicode.height=72
 const pen=unicode.getContext('2d',{willReadFrequently:true})
 const segmenter=typeof Intl.Segmenter==='function'?new Intl.Segmenter(undefined,{granularity:'grapheme'}):null
 let font,kind=0,picture=new Uint8Array(32),strip=[],effects=[0,1,0],history=[]
 let savedText='',savedStrip=[],active=0,loading=false,sending=false,quote='',timer,paused=false,stroke=null
 let cursor=[0,0],revision=0
 const stop=el('stop')
 let busStop='',busRows=[],busStatus='',service=0
 // null follows all current and future services. A Set is a draft until Show buses.
 let chosen=null,savedServices='*',rosterKey=''
 function filterValue(){return chosen===null?'*':[...chosen].join(',')}
 function setFilter(value){
  chosen=value==='*'?null:new Set(value.split(',').filter(Boolean))
  service=0
 }
 function editFilter(value){
  chosen=value;service=0;change()
 }
 el('allBuses').onclick=()=>editFilter(null)
 el('clearBuses').onclick=()=>editFilter(new Set())
 function busPicker(){
  const live=new Set(busRows.map(row=>row[0]))
  const saved=savedServices==='*'?[]:savedServices.split(',')
  const choices=new Set([...live,...saved,...(chosen||[])])
  const same=stop.value===busStop
  el('busPicker').hidden=!same||(!choices.size&&chosen===null)
  const missing=choices.size-live.size
  const total=chosen===null?live.size:chosen.size
  el('clearBuses').disabled=!total
  el('busCount').textContent=chosen===null?'All services':total+' selected'
  el('busHelp').textContent=!same?'A new stop starts with all services.':
    chosen&&total===0?'Choose at least one service.':
    total>40?'Choose up to 40 services.':
    missing?'Dashed services have no live arrivals. Check them to include them when they return.':
    !choices.size?'Load the stop to choose services.':
    chosen===null?'All services, including new ones.':'Only checked services will appear on the matrix.'
  // Keep the focused checkbox when the five-second poll changes only ETAs.
  const key=JSON.stringify([[...live],[...choices]])
  if(key!==rosterKey){
   rosterKey=key
   el('busChoices').replaceChildren(...[...choices].map(no=>{
    const label=document.createElement('label'),box=document.createElement('input')
    box.type='checkbox';box.value=no
    if(!live.has(no)){label.className='absent';box.setAttribute('aria-label',no+' (no live data)')}
    box.onchange=()=>{
     const next=new Set(chosen===null?choices:chosen)
     if(box.checked)next.add(no)
     else next.delete(no)
     editFilter(next)
    }
    label.append(box,document.createTextNode(no))
    return label
   }))
  }
  for(const box of el('busChoices').querySelectorAll('input'))box.checked=chosen===null||chosen.has(box.value)
 }
 const eta=m=>m<0?'—':m===0?'ARR':m+' min'
 // Match the hardware's compact numerals and its narrow arrival label.
 const busDigits=['3e41413e','427f40','62514946','22414936','1814127f','27454539','3e494932','01710907','36494936','2649493e'].map(unpack)
 function busText(s){
  return Array.from(s).flatMap((c,i)=>[...(i?[0]:[]),...(/^[0-9]$/.test(c)?busDigits[+c]:glyph(c))])
 }
 function busPreview(){
  const saved=active===3&&(mirroring||stop.value===busStop)
  const filter=mirroring?(savedServices==='*'?null:new Set(savedServices.split(','))):chosen
  busPicker()
  const rows=saved?busRows.filter(row=>filter===null||filter.has(row[0])):[]
  el('play').hidden=true
  el('caption').textContent=saved?'Stop '+busStop+' · '+busStatus:
    /^\d{5}$/.test(stop.value)?'Show buses to load arrivals.':'Enter a five-digit stop code.'
  if(saved&&busRows.length&&!rows.length)el('caption').textContent=filter?.size?'No matching services right now.':'Choose a service to preview.'
  el('arrivalTable').hidden=!rows.length
  el('arrivals').replaceChildren(...rows.map(row=>{
   const tr=document.createElement('tr')
   row.forEach((v,i)=>{
    const cell=document.createElement('td')
    cell.textContent=i?eta(v):v
    tr.append(cell)
   })
   return tr
  }))
  if(mirroring)return
  function cycle(){
   if(!rows.length){
    const code=/^\d{5}$/.test(stop.value)?stop.value:'BUS'
    const pixels=[62,235,43,43,43,235,62,0,0,...busText(code)]
    paint(frame(pixels.length<=32?pixels:raster(code),0,0))
    return
   }
   const [no,m]=rows[service%rows.length]
   let cols=busText(no+' '+(m<0?'--':m===0?'ARR':m+'m'))
   if(cols.length>32&&m>0)cols=busText(no+' '+m+"'")
   if(cols.length>32&&m===0)cols=[...busText(no+' '),0,126,9,126,0,127,9,118,0,127,9,118]
   let t=0
   function step(){
    if(cols.length<=32)paint(frame(cols,0,0))
    else paint(frame(cols,1,t++))
    if(cols.length>32&&t<cols.length+32)timer=setTimeout(step,135-10*Number(el('speed').value))
    else timer=setTimeout(()=>{service++;cycle()},cols.length>32?0:3000)
   }
   paint(frame([62,235,43,43,43,235,62,0,0,0,0,...busText(no)],0,0))
   timer=setTimeout(step,1100)
  }
  cycle()
 }
 stop.oninput=change
 function glyph(ch){
  const icon=icons.find(a=>a[0]===ch.replace(/\ufe0f/g,''))
  if(icon)return icon[2]
  const code=ch.codePointAt(0)
  if(ch.length===1 && code>=32 && code<=126)return font[code-32]
  // Rasterize other graphemes locally. Persist the result so the board can
  // play it back without a browser, a network connection or a Unicode font.
  if(!ch.trim())return [0,0,0]
  pen.clearRect(0,0,72,72)
  pen.font='bold 60px sans-serif'
  pen.textAlign='center'
  pen.textBaseline='middle'
  pen.fillText(ch,36,35,70)
  const data=pen.getImageData(0,0,72,72).data
  const cols=Array(8).fill(0)
  for(let x=0;x<8;x++)for(let y=0;y<8;y++){
   let ink=0
   for(let i=0;i<9;i++)for(let j=0;j<9;j++)ink+=data[4*((9*y+i)*72+9*x+j)+3]
   if(ink>3600)cols[x]|=1<<y
  }
  while(cols.length&&!cols[0])cols.shift()
  while(cols.length&&!cols.at(-1))cols.pop()
  return cols.length?cols:font[31]
 }
 function raster(text){
  const out=[]
  for(const g of segmenter?segmenter.segment(text):text){
   if(out.length)out.push(0)
   out.push(...glyph(g.segment||g))
  }
  return out
 }
 // Same column offsets as panel::render in matrix_frames.h.
 function frame(data,effect,t){
  const n=data.length
  let start=Math.floor((32-n)/2)
  if(effect===1)start=31-t%(32+n)
  if(effect===2)start=1-n+t%(32+n)
  if(effect===3&&n!==32){
   const span=Math.abs(n-32),p=t%(2*span),pos=Math.min(p,2*span-p)
   start=n>32?-pos:pos
  }
  return Array.from({length:32},(_,x)=>effect===4&&t%2?0:(data[x-start]||0))
 }
 function paint(cols){if(!mirroring)draw(cols)}
 function draw(cols){
  ctx.clearRect(0,0,1024,256)
  for(let x=0;x<32;x++)for(let y=0;y<8;y++){
   const on=cols[x]&(1<<y)
   ctx.beginPath()
   ctx.arc(x*32+16,y*32+16,11.4,0,2*Math.PI)
   ctx.fillStyle=on?'#ff634f':'#222b3c'
   ctx.shadowColor='#ff321a'
   ctx.shadowBlur=on?15:0
   ctx.fill()
  }
  ctx.shadowBlur=0
  if(!mirroring&&kind===2&&led.matches(':focus-visible')){
   ctx.strokeStyle='#c5deff';ctx.lineWidth=2
   ctx.strokeRect(cursor[0]*32+1,cursor[1]*32+1,30,30)
  }
 }
 let appState=null,received=0,actionPending=false
 const unit=n=>String(n).padStart(2,'0')
 const sgtInput=epoch=>new Date(epoch*1000+28800000).toISOString().slice(0,16)
 function loadTools(data){
  const t=appState?.timers
  if(!t)return
  data.areas.forEach((name,i)=>el('area').add(new Option(name,i)))
  el('area').value=appState.weather.area
  ;['focus','rest','rounds'].forEach((k,i)=>el(k).value=t[i])
  el('hours').value=Math.floor(t[3]/3600);el('mins').value=Math.floor(t[3]/60%60);el('secs').value=t[3]%60
  el('countType').value=t[4]?'event':'duration'
  el('target').value=sgtInput(t[4]||Math.floor(Date.now()/1000)+86400)
 }
 function updateWeather(){
  const w=appState?.weather
  const current=active===4&&w&&(mirroring||w.area===+el('area').value)
  const good=current&&w.time
  el('temp').textContent=good?w.temp.toFixed(1)+'°C':'—'
  el('rh').textContent=good?w.humidity+'%':'—'
  el('rain').textContent=good&&w.rain>=0?w.rain+'%':'—'
  el('weatherStatus').textContent=good?w.condition+' · '+sgtInput(w.time).slice(11)+' SGT · '+w.status:current?w.status||'Loading…':'Choose Show weather to load this area.'
  el('caption').textContent=el('area').options[mirroring?w.area:el('area').selectedIndex]?.textContent||'Singapore'
  if(mirroring)return
  const pages=good?[w.temp.toFixed(1)+'C',w.condition,'RH '+w.humidity+'%',...(w.rain<0?[]:['Rain '+w.rain+'%'])]:['SG']
  let i=0
  function next(){
   const cols=busText(pages[i++%pages.length])
   let step=0
   function scroll(){
    paint(frame(cols,cols.length>32?1:0,step++))
    if(cols.length>32&&step<cols.length+32)timer=setTimeout(scroll,135-10*Number(el('speed').value))
    else if(pages.length>1)timer=setTimeout(next,cols.length>32?0:2600)
   }
   scroll()
  }
  next()
 }
 function durationInput(){return Number(el('hours').value)*3600+Number(el('mins').value)*60+Number(el('secs').value)}
 function eventInput(){return Date.parse(el('target').value+':00+08:00')/1000}
 function updateTimer(){
  const t=appState?.timers
  if(!t)return
  const pom=kind===5,event=!pom&&el('countType').value==='event'
  const on=active===kind&&!local.has(kind)
  const fixed=on&&!pom&&!!t[4]
  const phase=on?(pom?t[5]:t[8]):0
  const running=phase===1,paused=phase===2
  const stage=pom&&on?t[6]:0,rest=stage%2
  const elapsed=Math.floor((performance.now()-received)/1000)
  const total=pom?(rest?t[1]:t[0])*60:t[3]
  let left=on?(pom?t[7]:t[9]):0
  if(running||fixed)left=Math.max(0,left-elapsed)
  if(!on)left=pom?Number(el('focus').value)*60:event?eventInput()-Math.floor(Date.now()/1000):durationInput()
  if(!Number.isFinite(left)||left<0)left=0
  const done=phase===3||fixed&&!!t[10]&&!left
  const symbol=paused?'P':pom?(rest?'B':'F'):'T'
  let label=(fixed||!on&&event)&&left>=86400?Math.ceil(left/86400)+'D':
    !pom&&left>=3600?unit(Math.floor(left/3600))+'h'+unit(Math.floor(left/60%60)):
    unit(Math.floor(left/60))+':'+unit(left%60)
  if(done)label='DONE'
  if(fixed&&!t[10])label='SYNC'
  paint(frame(['DONE','SYNC'].includes(label)?busText(label):[...glyph(symbol),0,0,...busText(label)],0,0))
  el('caption').textContent=(on?'':'Preview · ')+(pom?(rest?'Break':'Focus')+' · Round '+(1+Math.floor(stage/2))+' of '+(on?t[2]:el('rounds').value):fixed?'Target · '+sgtInput(t[4]).replace('T',' ')+' SGT':'Countdown')+' · '+label
  el('progress').hidden=!on||fixed||!phase
  el('progress').value=Math.max(0,100*(1-left/total))
  el('timerActions').hidden=!on||fixed||!phase
  el('toggleTimer').hidden=!running&&!paused
  el('toggleTimer').textContent=paused?'Resume':'Pause'
  el('skip').hidden=!pom||!running||!left
  el('show').textContent=pom?(running||paused?'Restart focus':'Start focus'):event?'Show countdown':running||paused?'Restart timer':'Start timer'
  el('durationFields').hidden=event
  el('eventFields').hidden=!event
  el('countHint').textContent=event?'Singapore time. Date targets survive a restart.':'Set up to 99 hours, 59 minutes and 59 seconds.'
  timer=setTimeout(updateTimer,500)
 }
 for(const id of ['area','focus','rest','rounds','hours','mins','secs','target','countType'])el(id).oninput=change
 async function getAppState(){
  const r=await fetch('/state',{cache:'no-store',signal:AbortSignal.timeout(8000)})
  if(!r.ok)throw Error()
  appState=await r.json();received=performance.now()
  active=appState.active;badge()
 }
 async function timerCommand(action){
  if(actionPending||sending||waiting)return
  actionPending=true
  const k=kind
  const command=new URLSearchParams({active:k,action})
  if(k===5)command.set('stage',appState.timers[6])
  if(await post('timer',command,'timerStatus')){
   try{await getAppState()}catch{el('timerStatus').textContent='Waiting for the display…'}
  }
  if(k!==kind)el('timerStatus').textContent=''
  actionPending=false;refresh()
 }
 el('toggleTimer').onclick=()=>timerCommand(el('toggleTimer').textContent==='Pause'?'pause':'resume')
 el('skip').onclick=()=>timerCommand('skip')
 el('resetTimer').onclick=()=>timerCommand('reset')
 // Local edits own the canvas until sent or the user asks to view the board.
 // Never hydrate the editor or its undo stack from streamed pixels.
 const local=new Set(),feedLabel=el('feedLabel'),view=el('viewMode')
 let source=null,retry,watchdog,mirroring=false,paintId=0,failures=0
 let probe=null,nextProbe=0,silenceSince=0,connectedAt=0,lastGood=-Infinity
 let pending='',displayed='',snapshot=false
 const blank=new Uint8Array(32),validFrame=/^[0-6][0-2][0-9a-f]{64}$/
 const following=()=>mirroring&&!document.hidden&&!waiting
 function stopProbe(){
  if(probe)probe.abort()
  probe=null
 }
 function disconnect(){
  clearTimeout(retry);retry=null;clearInterval(watchdog);watchdog=null
  cancelAnimationFrame(paintId);paintId=0
  stopProbe()
  if(source)source.close()
  source=null;displayed='';lastGood=-Infinity
 }
 function present(){
  paintId=0
  if(!following())return
  const label=(snapshot?'Snapshot':'Live')+
    (+pending[0]!==kind?' · '+names[+pending[0]]:'')+
    ['',' · Dimmed',' · Display off'][+pending[1]]
  if(!snapshot&&!source)feedLabel.textContent='Reconnecting…'
  else if(feedLabel.textContent!==label)feedLabel.textContent=label
  if(displayed===pending)return
  displayed=pending
  draw(unpack(pending.slice(2)))
 }
 function showFrame(data,fromProbe){
  pending=data;snapshot=fromProbe;lastGood=performance.now()
  if(!paintId)paintId=requestAnimationFrame(present)
 }
 function reopen(stream,quick=false){
  if(!stream||source!==stream)return
  stream.close();source=null
  if(!quick)feedLabel.textContent='Reconnecting…'
  const delay=quick&&!failures?150:Math.min(10000,750*2**Math.min(4,failures))
  failures++
  retry=setTimeout(connect,delay+Math.random()*150)
 }
 async function recover(){
  // One request at a time. A live event or a new view cancels this response.
  const controller=probe=new AbortController(),stream=source
  const timeout=setTimeout(()=>controller.abort(),1800)
  try{
   const r=await fetch('/frame',{cache:'no-store',signal:controller.signal})
   if(!r.ok)return
   const data=await r.text()
   if(controller!==probe||controller.signal.aborted||!following()||!validFrame.test(data))return
   showFrame(data,true)
   // Once the separate request works, retire the blocked TCP connection.
   if(performance.now()-connectedAt>2200)reopen(stream,true)
  }catch{}finally{
   clearTimeout(timeout)
   if(controller===probe){
    probe=null
    nextProbe=performance.now()+Math.min(6000,1000*2**Math.min(3,Math.max(0,failures-1)))
   }
  }
 }
 function checkStream(){
  if(!following())return
  const now=performance.now()
  if(now-silenceSince<2300)return
  if(now-lastGood>2300)feedLabel.textContent=source?'Waiting for frames…':'Reconnecting…'
  if(!probe&&now>=nextProbe)recover()
  if(source&&now-Math.max(connectedAt,silenceSince)>4600)reopen(source)
 }
 function connect(){
  if(!following()||source)return
  clearTimeout(retry);retry=null
  connectedAt=performance.now()
  if(!watchdog){
   silenceSince=connectedAt;nextProbe=0
   watchdog=setInterval(checkStream,250)
  }
  const stream=source=new EventSource('/frames')
  stream.onerror=()=>reopen(stream)
  stream.onmessage=e=>{
   if(source!==stream||!following()||!validFrame.test(e.data))return
   stopProbe();nextProbe=0;failures=0;silenceSince=performance.now()
   showFrame(e.data,false)
  }
 }
 function setView(){
  const follow=kind===active&&!local.has(kind)&&'EventSource' in window
  view.hidden=kind!==active||!('EventSource' in window)
  view.textContent=follow?(kind===2?'Edit artwork':'Preview'):'View live'
  if(!follow){
   disconnect()
   failures=0;feedLabel.textContent='Preview'
  }else if(!mirroring||!source&&!retry){
   feedLabel.textContent='Connecting…';draw(blank)
  }
  mirroring=follow
  el('caption').hidden=follow&&(kind===1||kind===2)
  if(follow&&!source&&!retry)connect()
 }
 view.onclick=()=>{
  if(mirroring)local.add(kind)
  else local.delete(kind)
  paused=kind===2&&local.has(kind)&&!!effects[2]
  refresh()
 }
 function suspend(){
  disconnect()
  if(mirroring){feedLabel.textContent='Connecting…';draw(blank)}
 }
 document.addEventListener('visibilitychange',()=>document.hidden?suspend():connect())
 window.addEventListener('pagehide',suspend)
 window.addEventListener('pageshow',connect)
 // Inactive Stocks uses a local animation of saved quotes. Live Stocks
 // always comes from Parola's buffer, including errors and transitions.
 function stockPreview(){
  const speed=Number(el('speed').value),ms=135-10*speed
  const separated=+el('mode').value
  const glyphs={'.':[64],'^':[4,2,127,2,4],'~':[16,32,127,32,16]}
  const stockText=s=>Array.from(s).flatMap((c,i)=>[...(i?[0]:[]),...(glyphs[c]||busText(c))])
  let index=0,panels=[],phase=0,hasPrice=false
  function next(){
   if(!panels.length){
    const rows=appState.rows
    const [symbol,price,change,,error]=rows.length?rows[index++%rows.length]:['Add ticker']
    phase=0;hasPrice=!!price&&!error
    const labels=[symbol]
    if(error)labels.push(error)
    else if(price){
     const usd='$'+price.toFixed(2)
     labels.push(separated&&stockText(usd).length>32?usd.slice(1):usd)
     if(Number.isFinite(change))labels.push((change>0?'^':change<0?'~':'=')+Math.abs(change).toFixed(2)+'%')
    }
    panels=separated?labels:[labels.join(' ')]
   }
   const label=panels.shift(),cols=stockText(label)
   const hold=(phase++===1&&hasPrice?2400:1850)+(5-speed)*160
   const moving=!separated||cols.length>32
   let t=0
   function step(){
    paint(frame(cols,moving?1:0,t++))
    if(moving&&t<32+cols.length)timer=setTimeout(step,ms)
    else timer=setTimeout(next,moving?ms:hold)
   }
   step()
  }
  next()
 }
 el('mode').addEventListener('change',()=>{if(!kind&&font)preview()})
 el('speed').addEventListener('input',()=>{if(font&&!mirroring)preview()})
 function preview(){
  clearTimeout(timer)
  setView()
  if(kind>=4){
   el('play').hidden=true
   return kind===4?updateWeather():updateTimer()
  }
  if(kind===3)return busPreview()
  if(mirroring||kind===0){
   el('play').hidden=true
   if(!mirroring)stockPreview()
   return
  }
  const src=kind===2?picture:strip,fx=effects[kind]
  el('play').hidden=!fx
  el('play').textContent=paused?'Play preview':'Pause preview'
  let t=0
  function step(){
   paint(frame(src,fx,t++))
   if(!paused)timer=setTimeout(step,fx===4?650:135-10*Number(el('speed').value))
  }
  paint(frame(src,fx===3||src.length>32?3:0,0))
  if(!paused&&fx&&src.some(Boolean))timer=setTimeout(step,650)
 }
 function refresh(){
  if(!font)return
  if(kind>=4){
   el('show').disabled=sending||waiting||actionPending
   preview();return
  }
  if(kind===3){
   const invalid=stop.value===busStop&&chosen!==null&&(!chosen.size||chosen.size>40)
   el('show').disabled=sending||waiting||invalid||!/^\d{5}$/.test(stop.value)
   preview();return
  }
  const size=Array.from(note.value).length
  if(kind===1)strip=size>200?[]:note.value===savedText?savedStrip:raster(note.value)
  const long=kind===1&&strip.length>32
  if(long&&[0,4].includes(effects[1]))effects[1]=1
  for(const option of motion.options)option.disabled=long&&[0,4].includes(+option.value)||kind===2&&+option.value===3
  motion.value=effects[kind]
  el('chars').textContent=size+' / 200'
  el('fit').textContent=kind===2?'Select a preset or draw your own.':size>200?'Shorten the message to 200 characters.':
   (long?'Long messages need a moving effect. ':'')+(/[^ -~]/.test(note.value)?'Check symbols and other scripts in the preview.':'')
  el('caption').textContent=['32 × 8 · Watchlist', '32 × 8 · '+strip.length+' columns', '32 × 8 · '+picture.reduce((n,c)=>n+c.toString(2).split('1').length-1,0)+' lit'][kind]
  el('show').disabled=sending||waiting||(kind===1?size>200||!strip.some(Boolean):kind===2&&!picture.some(Boolean))
  el('undo').disabled=!history.length
  preview()
 }
 function change(){
  local.add(kind);revision++
  el('sent').textContent=kind>=5?'Start to apply the new settings.':'Preview only. Send to update the display.'
  paused=kind===2&&!!effects[2]
  refresh()
 }
 function select(k){
  kind=k;paused=false;stroke=null;revision++
  sources.forEach((b,i)=>b.setAttribute('aria-pressed',i===k))
  el('stockTools').hidden=el('stockSettings').hidden=k!==0
  el('workspace').querySelector('.desk').classList.toggle('bus',k===3)
  if(!el('setup').open)el('device').open=false
  el('textTools').hidden=k!==1
  el('artTools').hidden=k!==2
  el('busTools').hidden=k!==3
  el('weatherPanel').hidden=el('weatherTools').hidden=k!==4
  el('pomTools').hidden=k!==5
  el('countTools').hidden=k!==6
  el('timerPanel').hidden=k<5
  el('timerStatus').textContent=''
  el('arrivalTable').hidden=true
  el('customTools').hidden=k!==1&&k!==2
  el('iconLabel').textContent=k===1?'Insert a symbol':'Replace with a preset'
  el('sendActions').hidden=false
  el('show').textContent=['Show stocks','Send text','Send artwork','Show buses','Show weather','Start focus','Start timer'][k]
  el('sent').textContent=''
  led.classList.toggle('edit',k===2)
  led.tabIndex=k===2?0:-1
  led.setAttribute('aria-label',k===2?'32 by 8 drawing. Move with arrow keys and toggle with Space.':'32 by 8 LED preview')
  refresh()
 }
 function remember(){
  if(history.length>=30)history.shift()
  history.push(picture.slice())
 }
 sources.forEach((b,i)=>b.onclick=()=>select(i))
 for(const [ch,name,cols] of icons){
  const b=document.createElement('button')
  b.className='minor';b.title=name;b.setAttribute('aria-label',name);b.textContent=ch
  b.onclick=()=>{
   if(kind===1){
    note.setRangeText(ch,note.selectionStart,note.selectionEnd,'end')
    note.focus()
   }else{
    remember();picture.fill(0);picture.set(cols,Math.floor((32-cols.length)/2))
   }
   change()
  }
  el('icons').append(b)
 }
 el('undo').onclick=()=>{if(history.length){picture=history.pop();change()}}
 el('flip').onclick=()=>{remember();picture.reverse();change()}
 el('clearArt').onclick=()=>{remember();picture.fill(0);change()}
 note.oninput=change
 motion.onchange=()=>{effects[kind]=+motion.value;change();paused=false;preview()}
 el('play').onclick=()=>{
  if(!paused){paused=true;clearTimeout(timer);el('play').textContent='Play preview'}
  else{paused=false;preview()}
 }
 function point(e){
  const r=led.getBoundingClientRect()
  return [Math.min(31,Math.max(0,Math.floor((e.clientX-r.left)*32/r.width))),
          Math.min(7,Math.max(0,Math.floor((e.clientY-r.top)*8/r.height)))]
 }
 function dragTo(e){
  if(!stroke||stroke.id!==e.pointerId)return
  const [x,y]=point(e),dx=x-stroke.x,dy=y-stroke.y
  const steps=Math.max(1,Math.abs(dx),Math.abs(dy))
  for(let i=1;i<=steps;i++){
   const col=stroke.x+Math.round(dx*i/steps),bit=1<<(stroke.y+Math.round(dy*i/steps))
   if(stroke.erase)picture[col]&=~bit
   else picture[col]|=bit
  }
  stroke.x=x;stroke.y=y;change()
 }
 led.onpointerdown=e=>{
  if(kind!==2||stroke||!e.isPrimary||e.button!==0)return
  e.preventDefault()
  const [x,y]=point(e)
  remember();led.setPointerCapture(e.pointerId)
  stroke={x,y,id:e.pointerId,erase:picture[x]&(1<<y)}
  dragTo(e)
 }
 led.onpointermove=dragTo
 led.onpointerup=led.onpointercancel=led.onlostpointercapture=()=>{stroke=null}
 led.onfocus=led.onblur=()=>{if(kind===2)preview()}
 led.onkeydown=e=>{
  if(kind!==2||!['ArrowLeft','ArrowRight','ArrowDown','ArrowUp',' '].includes(e.key))return
  e.preventDefault()
  if(e.key===' '){remember();picture[cursor[0]]^=1<<cursor[1];change()}
  else{
   const i=+(e.key==='ArrowDown'||e.key==='ArrowUp')
   cursor[i]=Math.min(i?7:31,Math.max(0,cursor[i]+(['ArrowUp','ArrowLeft'].includes(e.key)?-1:1)))
   local.add(kind);paused=true;preview()
  }
 }
 function badge(){el('liveMode').textContent='On device · '+names[active]}
 el('show').onclick=async()=>{
  if(sending||waiting||actionPending)return
  const mode=kind,stamp=revision,message=note.value,cols=strip.slice()
  const body=new URLSearchParams({active:mode,effect:effects[mode]||0})
  if(mode===4)body.set('area',el('area').value)
  if(mode===5)for(const key of ['focus','rest','rounds']){
   if(!el(key).reportValidity())return
   body.set(key,+el(key).value)
  }
  if(mode===6){
   if(el('countType').value==='event'){
    if(!el('target').reportValidity())return
    body.set('target',eventInput())
   }else{
    for(const key of ['hours','mins','secs'])if(!el(key).reportValidity())return
    if(!durationInput()){el('sent').textContent='Enter at least one second.';return}
    body.set('target',0);body.set('duration',durationInput())
   }
  }
  if(mode===3){
   body.set('stop',stop.value)
   body.set('services',stop.value===busStop?filterValue():'*')
  }
  if(mode===1){body.set('message',hex(new TextEncoder().encode(message)));body.set('strip',hex(cols))}
  if(mode===2)body.set('picture',hex(picture))
  sending=true;el('show').disabled=true
  const ok=await post('content',body,'sent')
  if(ok){
   if(revision===stamp)local.delete(mode)
   if(mode===3){
    const nextStop=body.get('stop')
    if(active!==3||busStop!==nextStop){busRows=[];busStatus='Loading';service=0}
    savedServices=body.get('services')
    if(busStop!==nextStop)setFilter(savedServices)
    busStop=nextStop
   }
   active=mode;badge()
   if(mode>=4)el('timerStatus').textContent=''
   if(mode>=4)try{await getAppState()}catch{el('sent').textContent='Saved. Waiting for the display…'}
   if(mode===1){savedText=message;savedStrip=cols}
   if(revision!==stamp)el('sent').textContent='New edits are still in preview.'
  }
  if(kind!==mode)el('sent').textContent=''
  sending=false;refresh()
 }
 async function sync(d){
  const first=d.rows[0]?.[0]||''
  if(!sending&&!actionPending){
   const switched=active!==d.active
   const update=switched||JSON.stringify(appState?.weather)!==JSON.stringify(d.weather)
   appState=d;received=performance.now()
   active=d.active;badge()
   if(font&&switched&&mirroring)select(active)
   else if(font&&(switched||kind>=5||kind===4&&update))refresh()
   const rows=d.buses||[],code=d.stop||'',status=d.busStatus||''
   const selected=d.services||'*'
   if(code!==busStop||selected!==savedServices||status!==busStatus||JSON.stringify(rows)!==JSON.stringify(busRows)){
    if(code!==busStop||(selected!==savedServices&&filterValue()===savedServices))setFilter(selected)
    savedServices=selected
    if(stop.value===busStop)stop.value=code
    busStop=code;busStatus=status;busRows=rows
    if(kind===3)refresh()
   }
  }
  if(first!==quote){quote=first;if(!kind)refresh()}
  if(font||loading)return
  loading=true
  try{
   const r=await fetch('/content',{cache:'no-store',signal:AbortSignal.timeout(8000)})
   if(!r.ok)throw Error()
   const data=await r.json()
   savedText=new TextDecoder().decode(unpack(data.message))
   savedStrip=unpack(data.strip)
   note.value=savedText||'ESP32'
   picture=unpack(data.picture)
   effects=[0,data.textFx,data.artFx,0]
   font=data.font.map(unpack)
   loadTools(data)
   active=data.active;badge();select(active)
   el('workspace').disabled=false
  }catch{font=null;el('liveMode').textContent='Editor unavailable · retrying'}
  finally{loading=false}
 }
 return {sync,suspend,connect,recent:()=>performance.now()-lastGood<2300}
})()
)STUDIO";
