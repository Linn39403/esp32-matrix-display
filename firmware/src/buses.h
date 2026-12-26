#pragma once
#include "arrivals.h"
#include "bus_root.h"

namespace buses {
// Only the worker writes incoming. The single outstanding job and the
// result queue transfer ownership before the main loop copies the snapshot.
static_assert(panel::Selection::Limit==arrivals::Capacity,"Service limits must match");
arrivals::Board incoming={}, live={};
arrivals::Service announced={};
uint32_t generation=0,lastGood=0,nextFetch=0;
char stop[6]={};
const char *error=nullptr;
bool haveData=false;
unsigned slide=0;
bool intro=true;
const uint8_t icon[]={7,62,235,43,43,43,235,62};

// Narrow ARR glyphs keep the whole ETA visible even for services like 63M.
const uint8_t shortA[]={3,126,9,126},shortR[]={3,127,9,118};

const char *fetch(const char *code){
  WiFiClientSecure client;
  client.setCACert(busRoot);
  client.setHandshakeTimeout(10);
  HTTPClient http;
  http.useHTTP10(true);
  http.setTimeout(8000);
  if(!http.begin(client,String("https://arrivelah2.busrouter.sg/?id=")+code))return "Connection failed";
  http.addHeader("Accept-Encoding","identity");
  int status=http.GET();
  const char *err=status==200?arrivals::parse(http.getStream(),incoming):
                  status==429?"Rate limited":status<0?"Connection failed":"Feed unavailable";
  http.end();
  return err;
}

bool active(){return panel::current.mode==panel::Buses;}
void resetRotation(){slide=0;intro=true;}
void syncStop(uint32_t now){
  const char *desired=active()?panel::current.stop:"";
  if(haveData && now-lastGood>=90000){haveData=false;live.count=0;error="Data expired";}
  if(!strcmp(stop,desired))return;
  strcpy(stop,desired);
  ++generation;
  error=nullptr;haveData=false;nextFetch=now;live.count=0;
  resetRotation();
}
void accept(uint32_t job,const char *failure,uint32_t now){
  if(job!=generation)return;
  error=failure;
  if(failure){nextFetch=now+60000;return;}
  live=incoming;lastGood=now;haveData=true;
}
const char *status(){
  if(!online())return "Offline";
  if(!synced())return "Syncing clock";
  if(!haveData)return error?error:"Loading";
  if(error)return "Retrying";
  return live.count?"Live":"No services";
}
void state(String &s){
  s+=",\"stop\":\"";s+=panel::current.stop;s+='"';
  const auto &selection=panel::current.selection;
  s+=",\"services\":\"";
  if(selection.all())s+='*';
  else for(const auto &id:selection.ids){
    if(!id[0])break;
    if(&id!=&selection.ids[0])s+=',';
    s+=id;
  }
  s+='"';
  if(!active())return;
  s+=",\"busStatus\":\"";s+=status();s+="\",\"buses\":[";
  uint32_t now=time(nullptr);
  if(haveData && online() && synced())for(int i=0;i<live.count;i++){
    auto &line=live.lines[i];
    if(i)s+=',';
    s+="[\"";s+=line.no;s+='"';
    for(int k=0;k<3;k++){s+=',';s+=line.minutes(now,k);}
    s+=']';
  }
  s+=']';
}
void show(){
  if(!online() || !synced() || !haveData || !live.count){
    snprintf(banner,sizeof banner,"%s",status());
    resetRotation();
  }else if(intro){
    // Keep the matching ETA paired with this service across feed refreshes.
    slide%=live.count;
    unsigned scanned=0;
    while(scanned<unsigned(live.count) && !panel::current.selection.includes(live.lines[slide].no)){
      slide=(slide+1)%live.count;
      ++scanned;
    }
    if(scanned==unsigned(live.count)){
      snprintf(banner,sizeof banner,"No match");
    }else{
      announced=live.lines[slide];
      snprintf(banner,sizeof banner,"\1 %s",announced.no);
      slide=(slide+1)%live.count;
      intro=false;
    }
  }else{
    int m=announced.minutes(time(nullptr));
    if(m>0)snprintf(banner,sizeof banner,"%s %dm",announced.no,m);
    else snprintf(banner,sizeof banner,"%s %s",announced.no,m==0?"ARR":"--");
    if(matrix.getTextColumns(banner)>32){
      if(m>0)snprintf(banner,sizeof banner,"%s %d'",announced.no,m);
      else if(m==0)snprintf(banner,sizeof banner,"%s \2\3\3",announced.no);
    }
    intro=true;
  }
  if(matrix.getTextColumns(banner)<=32)
    matrix.displayText(banner,PA_CENTER,stepMs()/2,intro?3000:1100,PA_SCROLL_UP,PA_SCROLL_UP);
  else matrix.displayScroll(banner,PA_LEFT,PA_SCROLL_LEFT,stepMs());
}
}
