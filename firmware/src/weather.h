#pragma once
#include "areas.h"
#include "forecast.h"
namespace weather {
Forecast incoming,live;
int area=-1;
uint8_t page=0;
uint32_t generation=0,due=0;
const char *error=nullptr;
bool active(){return panel::current.mode==panel::Weather;}
void sync(uint32_t now){
  int next=active()?int(panel::current.apps.area):-1;
  if(next==area)return;
  area=next;generation++;live=Forecast{};error=nullptr;page=0;due=now;
}
// Only the existing FreeRTOS fetch worker touches incoming until it queues a result.
const char *fetch(uint8_t id){
  WiFiClientSecure client;client.setCACert(busRoot);client.setHandshakeTimeout(10);
  HTTPClient http;http.useHTTP10(true);http.setTimeout(8000);
  String url="https://api.open-meteo.com/v1/forecast?";
  url+=areas[id].coords;
  url+="&current=temperature_2m,relative_humidity_2m,weather_code&hourly=precipitation_probability&forecast_hours=3&timeformat=unixtime";
  if(!http.begin(client,url))return "Connection failed";
  http.addHeader("Accept-Encoding","identity");
  int code=http.GET();
  const char *err=code==200?(parse(http.getStream(),incoming,time(nullptr))?nullptr:"No fresh data"):
    code==429?"Rate limited":code<0?"Connection failed":"Unavailable";
  http.end();
  return err;
}
void accept(uint32_t job,const char *failure,uint32_t now){
  if(job!=generation)return;
  error=failure;
  if(!failure)live=incoming;
  due=now+(failure&&strcmp(failure,"Rate limited")?180000:900000);
}
const char *status(){
  if(!online())return "Offline";
  if(!synced())return "Syncing clock";
  if(error)return error;
  return !live.stamp?"Loading":live.fresh(time(nullptr))?"Updated":"Expired";
}
void state(String &s){
  s+=",\"weather\":{\"area\":";s+=int(panel::current.apps.area);
  if(active()){
    uint32_t now=time(nullptr);
    s+=",\"status\":\"";s+=status();s+='"';
    if(live.fresh(now)){
      s+=",\"time\":";s+=live.stamp;s+=",\"temp\":";s+=String(live.temp,1);
      s+=",\"humidity\":";s+=live.humidity;s+=",\"rain\":";s+=live.rain(now);
      s+=",\"condition\":\"";s+=live.condition();s+='"';
    }
  }
  s+='}';
}
void show(){
  uint32_t now=time(nullptr);
  if(!live.fresh(now))snprintf(banner,sizeof banner,"%s",status());
  else{
    int rain=live.rain(now);
    page%=rain<0?3:4;
    switch(page){
      case 0:snprintf(banner,sizeof banner,"%.1fC",live.temp);break;
      case 1:snprintf(banner,sizeof banner,"%s",live.condition());break;
      case 2:snprintf(banner,sizeof banner,"RH %d%%",live.humidity);break;
      default:snprintf(banner,sizeof banner,"Rain %d%%",rain);break;
    }
    page=(page+1)%(rain<0?3:4);
  }
  if(matrix.getTextColumns(banner)<=32)matrix.displayText(banner,PA_CENTER,stepMs()/2,2600,PA_SCROLL_UP,PA_SCROLL_UP);
  else matrix.displayScroll(banner,PA_LEFT,PA_SCROLL_LEFT,stepMs());
}
}
