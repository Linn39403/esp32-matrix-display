#pragma once
#include <esp_timer.h>
namespace apps {
Schedule schedule;
Timer pom,duration;
uint32_t checked=0;
uint64_t nowMs(){return esp_timer_get_time()/1000ULL;}
const Config &config(){return panel::current.apps;}
bool isTimer(){return panel::current.mode==panel::Pomodoro||panel::current.mode==panel::Countdown;}
void load(){
  if(prefs.isKey("switches") && prefs.getBytesLength("switches")==sizeof schedule &&
     (prefs.getBytes("switches",&schedule,sizeof schedule)!=sizeof schedule || !schedule.valid()))schedule=Schedule{};
}
void tick(){
  uint64_t ms=nowMs();
  pom.tick(ms,&config());duration.tick(ms,nullptr);
  if(!synced())return;
  uint32_t minute=time(nullptr)/60;
  if(checked==minute)return;
  checked=minute;
  int mode=schedule.match(minute);
  if(mode<0||testingWifi||updater::reboot||updater::allowed||updater::handle)return;
  // Only transition at the scheduled minute. Manual changes survive until the next rule.
  if(mode==panel::Countdown && config().target && config().target<=uint32_t(time(nullptr)))return;
  panel::Content &next=panel::pending;
  next=panel::current;next.mode=mode;
  if(!panel::valid(next)||!panel::storeContent(next))return;
  panel::address=online()?uint32_t(WiFi.localIP()):uint32_t(WiFi.softAPIP());
  panel::activateApp(mode);restartScreen=true;
}
bool canWrite(){
  if(!localWrite()){server.send(403,"text/plain","Use the device IP.");return false;}
  if(testingWifi||updater::reboot||updater::allowed||updater::handle){
    server.send(409,"text/plain","Device busy.");return false;
  }
  return true;
}
void powerPost(){
  if(!canWrite())return;
  int enabled=panel::option("on",1);
  if(enabled<0)return server.send(400,"text/plain","Invalid power setting.");
  if(enabled!=displayEnabled && !prefs.putBool("displayOn",enabled))
    return server.send(500,"text/plain","Could not save.");
  displayEnabled=enabled;restartScreen=true;
  server.send(200,"text/plain",enabled?"Display enabled. Night mode still applies.":"LEDs off. Timers continue.");
}
void schedulePost(){
  if(!canWrite())return;
  Schedule next;
  uint32_t n;
  int enabled=panel::option("enabled",1);
  if(enabled<0||!panel::number("count",0,Schedule::Limit,n)||server.args()!=int(2+3*n))
    return server.send(400,"text/plain","Check schedule size.");
  next.enabled=enabled;next.count=n;
  for(unsigned i=0;i<n;i++){
    char key[8];uint32_t minute,days,mode;
    snprintf(key,sizeof key,"m%u",i);
    if(!panel::number(key,0,1439,minute))return server.send(400,"text/plain","Check time.");
    key[0]='d';
    if(!panel::number(key,1,127,days))return server.send(400,"text/plain","Select days.");
    key[0]='a';
    if(!panel::number(key,0,panel::Countdown,mode))return server.send(400,"text/plain","Select an app.");
    if((mode==panel::Text&&!panel::current.bytes)||(mode==panel::Art&&!panel::lit(panel::current.picture,panel::Width))||
       (mode==panel::Buses&&!panel::current.stop[0]))
      return server.send(400,"text/plain","Set up and show that app once before scheduling it.");
    next.rules[i]={uint16_t(minute),uint8_t(days),uint8_t(mode)};
  }
  if(!next.valid())return server.send(400,"text/plain","Add a rule and avoid overlapping start times.");
  if(prefs.putBytes("switches",&next,sizeof next)!=sizeof next)return server.send(500,"text/plain","Could not save.");
  schedule=next;checked=time(nullptr)/60;
  server.send(200,"text/plain",enabled?"Schedule enabled.":"Schedule saved and disabled.");
}
void timerPost(){
  if(!canWrite())return;
  int mode=panel::option("active",panel::Countdown);
  if(mode!=panel::current.mode||!isTimer()||(mode==panel::Countdown&&config().target))
    return server.send(409,"text/plain","Select and start this timer first.");
  bool focus=mode==panel::Pomodoro;
  Timer &t=focus?pom:duration;
  const uint64_t now=nowMs();
  t.tick(now,focus?&config():nullptr);
  uint32_t stage;
  if(focus && (!panel::number("stage",0,22,stage)||stage!=t.stage))
    return server.send(409,"text/plain","Focus phase changed. Check the timer and retry.");
  if(!t.action(server.arg("action").c_str(),now,focus?&config():nullptr))
    return server.send(409,"text/plain","Timer changed. Refresh and retry.");
  restartScreen=true;
  server.send(200,"text/plain","Timer updated.");
}
uint32_t remaining(bool focus,uint64_t now){
  const auto &cfg=config();
  if(!focus&&cfg.target){
    uint32_t wall=time(nullptr);
    return synced()&&cfg.target>wall?cfg.target-wall:0;
  }
  const Timer &t=focus?pom:duration;
  return t.phase==Ready?(focus?cfg.focus*60:cfg.duration):t.seconds(now);
}
void state(String &s){
  const auto &cfg=config();uint64_t now=nowMs();
  char buf[420];
  snprintf(buf,sizeof buf,",\"on\":%d,\"health\":[%lu,%lu,%ld,%lu],\"timers\":[%u,%u,%u,%lu,%lu,%d,%u,%lu,%d,%lu,%lu],\"schedule\":{\"enabled\":%u,\"rules\":[",
    int(displayEnabled),(unsigned long)(now/1000),(unsigned long)ESP.getFreeHeap(),long(online()?WiFi.RSSI():0),
    (unsigned long)ESP.getMinFreeHeap(),cfg.focus,cfg.rest,cfg.rounds,(unsigned long)cfg.duration,(unsigned long)cfg.target,
    int(pom.phase),pom.stage,(unsigned long)remaining(true,now),int(duration.phase),(unsigned long)remaining(false,now),
    synced()?(unsigned long)time(nullptr):0UL,schedule.enabled);
  s+=buf;
  for(int i=0;i<schedule.count;i++){
    const Rule &r=schedule.rules[i];
    snprintf(buf,sizeof buf,"%s[%u,%u,%u]",i?",":"",r.minute,r.days,r.mode);s+=buf;
  }
  s+="]}";
}
void draw(){
  static uint64_t nextDraw=0;
  uint64_t now=nowMs();
  if(panel::tick && now<nextDraw)return;
  panel::tick=1;nextDraw=now+120;
  bool focus=panel::current.mode==panel::Pomodoro;
  const Timer &t=focus?pom:duration;
  uint32_t secs=remaining(focus,now);
  bool event=!focus&&config().target;
  char label[16];
  if(event&&!synced())strcpy(label,"SYNC");
  else if((event&&!secs)||(!event&&t.phase==Done))strcpy(label,"DONE");
  else if(event&&secs>=86400)snprintf(label,sizeof label,"%luD",(unsigned long)((secs+86399)/86400));
  else if(!focus&&secs>=3600)snprintf(label,sizeof label,"%02uh%02u",unsigned(secs/3600),unsigned(secs/60%60));
  else snprintf(label,sizeof label,"%02u:%02u",unsigned(secs/60),unsigned(secs%60));
  uint8_t frame[32]={};int x=0;
  if((event&&synced()&&secs)||(!event&&t.phase!=Done)){
    const char symbol=!event&&t.phase==Paused?'P':focus?(t.onBreak()?'B':'F'):'T';
    x=matrix.getGraphicObject()->getChar(symbol,6,frame)+2;
  }
  for(char *p=label;*p&&x<32;p++){
    if(*p>='0'&&*p<='9'){
      const uint8_t *g=numbers[*p-'0'];
      for(int i=1;i<=g[0]&&x<32;i++)frame[x++]=g[i];
    }else x+=matrix.getGraphicObject()->getChar(*p,32-x,frame+x);
    x++;
  }
  int pad=(33-x)/2;
  if(pad>0){memmove(frame+pad,frame,32-pad);memset(frame,0,pad);}
  matrix.getGraphicObject()->setBuffer(31,32,frame);
}
}
void panel::activateApp(uint8_t mode){
  using namespace apps;
  pom=Timer{};duration=Timer{};
  if(mode==Pomodoro)pom.start(nowMs(),config().focus*60);
  if(mode==Countdown && !config().target)duration.start(nowMs(),config().duration);
  if(mode==Weather)weather::page=0;
}
