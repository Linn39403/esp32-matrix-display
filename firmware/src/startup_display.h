#pragma once
#include <stdint.h>

// Called only when the LEDs are enabled. Never announce an AP or trial IP.
struct StartupDisplay {
  enum Action { Wait, Announce, Resume, Continue };
  uint32_t started=0,last=0;
  bool pending=true;
  Action poll(uint32_t now,bool configured,bool testing,bool connected,uint32_t station,bool requested){
    const uint32_t ip=configured && connected && !testing ? station : 0;
    if(ip && ip!=last){
      pending=false;
      last=ip;
      return Announce;
    }
    if(!pending)return Continue;
    if(configured && !requested && now-started<8000)return Wait;
    pending=false;
    return Resume;
  }
};
