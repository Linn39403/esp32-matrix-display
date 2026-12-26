#pragma once
#include <ArduinoJson.h>
#include <stdint.h>
#include <math.h>
namespace weather {
struct Forecast {
  uint32_t stamp=0,hour[3]={};
  float temp=0;
  int humidity=0,code=0,chance[3]={-1,-1,-1};
  bool fresh(uint32_t now) const {return stamp && stamp<=now+120 && now<stamp+2700;}
  int rain(uint32_t now) const {
    for(int i=0;i<3;i++)if(hour[i]>now && hour[i]<=now+3600)return chance[i];
    return -1;
  }
  const char *condition() const {
    if(code==0)return "Clear";
    if(code==1)return "Mostly clear";
    if(code==2)return "Partly cloudy";
    if(code==3)return "Cloudy";
    if(code==45||code==48)return "Fog";
    if(code>=51&&code<=57)return "Drizzle";
    if(code>=61&&code<=67)return "Rain";
    if(code>=80&&code<=82)return "Showers";
    if(code>=95&&code<=99)return "Thunderstorms";
    return "Other";
  }
};
template<typename StreamType>
bool parse(StreamType &stream,Forecast &f,uint32_t now){
  StaticJsonDocument<1536> doc;
  if(deserializeJson(doc,stream))return false;
  auto c=doc["current"];
  if(!c["time"].is<uint32_t>() || !c["temperature_2m"].is<float>() ||
     !c["relative_humidity_2m"].is<int>() || !c["weather_code"].is<int>())return false;
  f=Forecast{};
  f.stamp=c["time"];f.temp=c["temperature_2m"];f.humidity=c["relative_humidity_2m"];f.code=c["weather_code"];
  if(!f.fresh(now)||!isfinite(f.temp)||f.temp<0||f.temp>60||f.humidity<0||f.humidity>100||f.code<0||f.code>99)return false;
  for(int i=0;i<3;i++){
    f.hour[i]=doc["hourly"]["time"][i]|0u;
    int p=doc["hourly"]["precipitation_probability"][i]|-1;
    f.chance[i]=(p>=0&&p<=100)?p:-1;
  }
  return true;
}
}
