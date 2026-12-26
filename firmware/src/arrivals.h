#pragma once
#include <ArduinoJson.h>
#include <stdint.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include <algorithm>

namespace arrivals {
constexpr int Capacity=40;
struct Service {
  char no[9];
  uint32_t eta[3];
  // Zero means arriving. Never present a departed bus as still due.
  int minutes(uint32_t now,int rank=0) const {
    for(uint32_t t:eta)if(t && t>=now && rank--==0)return (t-now)/60;
    return -1;
  }
};
struct Board {
  int count;
  Service lines[Capacity];
};

// The feed uses Singapore local time. The ESP's system timezone is UTC.
inline uint32_t epoch(const char *text){
  if(!text || strlen(text)!=25 || strcmp(text+19,"+08:00"))return 0;
  struct tm dt={};
  if(strptime(text,"%Y-%m-%dT%H:%M:%S",&dt)!=text+19 || dt.tm_year<120)return 0;
  time_t t=mktime(&dt);
  return t>28800?uint32_t(t-28800):0;
}

template<class StreamType>
const char *parse(StreamType &input,Board &board){
  board.count=0;
  StaticJsonDocument<512> filter;
  auto row=filter["services"][0].to<JsonObject>();
  row["no"]=true;
  const char *keys[]={"next","next2","next3"};
  for(auto key:keys)row[key]["time"]=true;
  DynamicJsonDocument doc(16384);
  if(deserializeJson(doc,input,DeserializationOption::Filter(filter)) ||
     !doc["services"].is<JsonArray>())return "Invalid response";
  for(JsonObject item:doc["services"].as<JsonArray>()){
    const char *no=item["no"];
    if(!no || !*no || strlen(no)>8 || strspn(no,"0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ")!=strlen(no))
      return "Invalid service";
    if(board.count==Capacity)return "Stop too large";
    Service &s=board.lines[board.count++];
    strcpy(s.no,no);
    for(int i=0;i<3;i++)s.eta[i]=epoch(item[keys[i]]["time"].as<const char*>());
  }
  std::sort(board.lines,board.lines+board.count,[](const Service &a,const Service &b){
    int x=atoi(a.no),y=atoi(b.no);
    return x==y?strcmp(a.no,b.no)<0:x<y;
  });
  return nullptr;
}
}
