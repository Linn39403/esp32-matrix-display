#pragma once
#include <stdint.h>
#include <stdio.h>
#include <string.h>

namespace apps {
constexpr int AreaCount=47;
constexpr unsigned MaxDuration=359999; // 99:59:59
struct Config {
  uint8_t area=11,focus=25,rest=5,rounds=4;
  uint32_t duration=300,target=0; // target zero selects a duration. UTC epoch otherwise.
  bool valid() const {
    return area<AreaCount && focus && focus<=99 && rest && rest<=60 && rounds && rounds<=12 &&
      duration && duration<=MaxDuration && (!target || (target>=1700000000 && target<=2147483647));
  }
};
enum Phase : uint8_t {Ready,Running,Paused,Done};
struct Timer {
  Phase phase=Ready;
  uint8_t stage=0;
  uint64_t end=0;
  uint32_t left=0;
  bool onBreak() const {return stage%2;}
  void start(uint64_t now,uint32_t seconds){
    phase=Running;stage=0;left=0;end=now+seconds*1000ULL;
  }
  void advance(uint64_t base,const Config *pom){
    if(!pom || stage+1>=pom->rounds*2-1){phase=Done;return;}
    ++stage;
    end=base+(onBreak()?pom->rest:pom->focus)*60000ULL;
  }
  void tick(uint64_t now,const Config *pom){
    while(phase==Running && now>=end)advance(end,pom);
  }
  uint32_t seconds(uint64_t now) const {
    if(phase==Paused)return (left+999)/1000;
    return phase==Running && now<end?(end-now+999)/1000:0;
  }
  bool action(const char *op,uint64_t now,const Config *pom){
    tick(now,pom);
    if(!strcmp(op,"reset")){*this=Timer{};return true;}
    if(phase==Running && !strcmp(op,"pause")){
      left=end-now;phase=Paused;return true;
    }
    if(phase==Paused && !strcmp(op,"resume")){
      end=now+left;phase=Running;return true;
    }
    if(pom && phase==Running && !strcmp(op,"skip")){advance(now,pom);return true;}
    return false;
  }
};
struct Rule { uint16_t minute;uint8_t days,mode; };
struct Schedule {
  static constexpr int Limit=12;
  Rule rules[Limit]={};
  uint8_t count=0,enabled=0;
  bool valid() const {
    if(count>Limit || enabled>1 || (enabled && !count))return false;
    for(int i=0;i<count;i++){
      const Rule &r=rules[i];
      if(r.minute>=1440 || !r.days || r.days>127 || r.mode>6)return false;
      for(int j=0;j<i;j++)if(rules[j].minute==r.minute && (rules[j].days&r.days))return false;
    }
    return true;
  }
  int match(uint32_t utcMinute) const {
    if(!enabled)return -1;
    uint32_t local=utcMinute+480;
    unsigned day=1u<<((local/1440+3)%7); // Monday bit 0, Unix epoch was Thursday
    for(int i=0;i<count;i++)
      if((rules[i].days&day) && rules[i].minute==local%1440)return rules[i].mode;
    return -1;
  }
};
}
