#pragma once
#include <stdint.h>

// Let the SDK finish automatic association and DHCP. WiFi.reconnect()
// disconnects first, so reserve it for a continuous outage.
struct ReconnectGate {
  static constexpr uint32_t Interval = 30000;
  uint32_t since = 0;
  bool tracking = false;
  void reset(){tracking=false;}
  bool due(uint32_t now,bool offline){
    if(!offline){reset();return false;}
    if(!tracking){tracking=true;since=now;return false;}
    if(uint32_t(now-since)<Interval)return false;
    since=now;
    return true;
  }
};
