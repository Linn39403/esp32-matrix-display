#pragma once
#include "matrix_frames.h"
#include "areas.h"

namespace panel {
Content current,pending; // Only the main loop stages writes.
void activateApp(uint8_t mode);
bool playing=false;
uint32_t tick=0, nextFrame=0, address=0;

void load(){
  if(!prefs.isKey("matrix1"))return;
  size_t size=prefs.getBytesLength("matrix1");
  memset(current.stop,0,sizeof current.stop);
  current.selection=Selection{};
  current.apps=apps::Config{};
  constexpr size_t previous=offsetof(Content,selection)+sizeof(Selection);
  static_assert(previous==3254,"Legacy record layout changed");
  if((size!=offsetof(Content,stop) && size!=offsetof(Content,selection) && size!=previous && size!=sizeof current) ||
     prefs.getBytes("matrix1",&current,size)!=size || !valid(current))current=Content{};
}
void hex(String &out,const uint8_t *p,size_t n){
  static const char digits[]="0123456789abcdef";
  for(size_t i=0;i<n;i++){out+=digits[p[i]>>4];out+=digits[p[i]&15];}
}
void readContent(){
  server.sendHeader("Cache-Control","no-store");
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200,"application/json","");
  String s;
  s.reserve(1800);
  s="{\"active\":";s+=int(current.mode);
  s+=",\"textFx\":";s+=int(current.textEffect);
  s+=",\"artFx\":";s+=int(current.artEffect);
  s+=",\"picture\":\"";hex(s,current.picture,Width);
  s+="\",\"message\":\"";server.sendContent(s);
  s="";hex(s,current.message,current.bytes);s+="\",\"strip\":\"";server.sendContent(s);
  for(size_t i=0;i<current.columns;i+=512){
    s="";hex(s,current.strip+i,std::min<size_t>(512,current.columns-i));server.sendContent(s);
  }
  // Get glyphs from the installed MAX72xx font so punctuation and case
  // render consistently without downloading a web font.
  s="\",\"font\":[";
  uint8_t glyph[8];
  for(int c=32;c<=126;c++){
    if(c>32)s+=',';
    s+='"';
    uint8_t n=matrix.getGraphicObject()->getChar(c,sizeof glyph,glyph);
    hex(s,glyph,n);s+='"';
    if(s.length()>1000){server.sendContent(s);s="";}
  }
  s+="],\"areas\":[";
  for(int i=0;i<apps::AreaCount;i++){
    if(i)s+=',';
    s+='"';s+=weather::areas[i].name;s+='"';
  }
  s+="]}";server.sendContent(s);server.sendContent("");
}
int option(const char *name,int limit){
  String v=server.arg(name);
  if(v.length()!=1 || v[0]<'0' || v[0]>'0'+limit)return -1;
  return v[0]-'0';
}
uint16_t getBytes(const char *name,uint8_t *dest,size_t cap){
  String v=server.arg(name);
  return decode(v.c_str(),v.length(),dest,cap);
}
bool storeContent(const Content &next){
  if(!memcmp(&next,&current,sizeof current))return true;
  if(prefs.putBytes("matrix1",&next,sizeof next)!=sizeof next)return false;
  current=next;
  return true;
}
bool number(const char *name,uint32_t lo,uint32_t hi,uint32_t &result){
  String v=server.arg(name);
  if(!v.length() || v.length()>10)return false;
  uint64_t n=0;
  for(size_t i=0;i<v.length();i++){
    char c=v[i];
    if(c<'0'||c>'9')return false;
    n=n*10+c-'0';
  }
  if(n<lo||n>hi)return false;
  result=n;return true;
}
void saveContent(){
  if(!localWrite())return server.send(403,"text/plain","Use the device IP.");
  if(testingWifi || updater::reboot || updater::allowed || updater::handle)
    return server.send(409,"text/plain","Device busy. Try again shortly.");
  const int mode=option("active",Countdown),effect=option("effect",Blink);
  if(mode<0 || ((mode==Text || mode==Art) && effect<0))
    return server.send(400,"text/plain","Choose a display mode and effect.");
  // Keep the previous message and sketch when switching modes. Avoid a
  // multi-kilobyte temporary on the Arduino loop stack during HTTP handling.
  pending=current;
  pending.mode=mode;
  uint32_t a=0,b=0,c=0;
  if(mode==Weather){
    if(!number("area",0,apps::AreaCount-1,a))return server.send(400,"text/plain","Choose a Singapore area.");
    pending.apps.area=a;
  }else if(mode==Pomodoro){
    if(!number("focus",1,99,a)||!number("rest",1,60,b)||!number("rounds",1,12,c))
      return server.send(400,"text/plain","Check focus, break and round limits.");
    pending.apps.focus=a;pending.apps.rest=b;pending.apps.rounds=c;
  }else if(mode==Countdown){
    if(!number("target",0,2147483647,a))return server.send(400,"text/plain","Check the countdown target.");
    if(a){
      if(!synced()||a<=uint32_t(time(nullptr)))return server.send(400,"text/plain","Choose a future time once the clock syncs.");
    }else{
      if(!number("duration",1,apps::MaxDuration,b))return server.send(400,"text/plain","Set a duration of 1 second to 99:59:59.");
      pending.apps.duration=b;
    }
    pending.apps.target=a;
  }else if(mode==Buses){
    String code=server.arg("stop");
    if(code.length()!=5 || !stopCode(code.c_str()))
      return server.send(400,"text/plain","Enter a five-digit bus stop code.");
    bool changed=strcmp(current.stop,code.c_str())!=0;
    if(server.hasArg("services")){
      String list=server.arg("services");
      if(!pending.selection.parse(list.c_str(),list.length()))
        return server.send(400,"text/plain","Choose at least one valid bus service.");
      if(changed && !pending.selection.all())
        return server.send(409,"text/plain","Load the new stop before selecting services.");
    }else if(changed)pending.selection=Selection{};
    memcpy(pending.stop,code.c_str(),6);
  }else if(mode==Text){
    pending.textEffect=effect;
    pending.bytes=getBytes("message",pending.message,MaxBytes);
    pending.columns=getBytes("strip",pending.strip,MaxColumns);
  }else if(mode==Art){
    pending.artEffect=effect;
    if(getBytes("picture",pending.picture,Width)!=Width)
      return server.send(400,"text/plain","Invalid drawing.");
  }
  if(!valid(pending))return server.send(400,"text/plain","Check the content length and effect.");
  if(!storeContent(pending))return server.send(500,"text/plain","Could not save. Previous display kept.");
  activateApp(mode);
  address=online()?uint32_t(WiFi.localIP()):uint32_t(WiFi.softAPIP());
  restartScreen=true;
  server.send(200,"text/plain",sleeping?"Saved. Display is off.":"Saved to the matrix.");
}
void begin(){
  playing=true;tick=0;nextFrame=millis();
}
void animate(){
  const uint32_t now=millis();
  if(int32_t(now-nextFrame)<0)return;
  bool text=current.mode==Text;
  uint8_t frame[Width];
  uint8_t fx=text?current.textEffect:current.artEffect;
  render(text?current.strip:current.picture,text?current.columns:Width,fx,tick++,frame);
  // MD_MAX72XX numbers columns right-to-left and decrements in setBuffer.
  matrix.getGraphicObject()->setBuffer(Width-1,Width,frame);
  nextFrame=now+(fx==Blink?650:fx==Still?1000:stepMs());
}
} // namespace panel
