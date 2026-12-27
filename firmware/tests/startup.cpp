#include <cassert>
#include "../src/startup_display.h"

int main(){
  using S=StartupDisplay;
  constexpr uint32_t a=0x01020304,b=0x02020304;
  S dhcp;
  assert(dhcp.poll(0,true,false,false,0,false)==S::Wait);
  assert(dhcp.poll(1000,true,false,true,0,false)==S::Wait);
  assert(dhcp.poll(1150,true,false,false,a,false)==S::Wait && !dhcp.last);
  assert(dhcp.poll(1200,true,false,true,a,false)==S::Announce && dhcp.last==a);
  assert(dhcp.poll(1210,true,false,true,a,false)==S::Continue);
  assert(dhcp.poll(1220,true,false,true,a,true)==S::Continue);
  assert(dhcp.poll(1300,true,false,false,0,false)==S::Continue);
  assert(dhcp.poll(1400,true,false,true,a,false)==S::Continue);
  assert(dhcp.poll(1500,true,false,true,b,false)==S::Announce && dhcp.last==b);
  S fresh;
  assert(fresh.poll(0,false,false,false,0,false)==S::Resume);
  assert(fresh.poll(20,false,true,true,a,false)==S::Continue && !fresh.last);
  assert(fresh.poll(25,true,false,true,a,true)==S::Announce);
  assert(fresh.poll(27,true,true,true,b,false)==S::Continue && fresh.last==a);
  S local;
  local.started=UINT32_MAX-2000U;
  assert(local.poll(local.started+7999,true,false,false,0,false)==S::Wait);
  assert(local.poll(local.started+8000,true,false,false,0,false)==S::Resume);
  assert(local.poll(8500,true,false,false,0,false)==S::Continue);
  assert(local.poll(9000,true,false,true,b,false)==S::Announce);
  S manual;
  assert(manual.poll(1,true,false,false,0,true)==S::Resume);
  assert(manual.poll(2,true,false,true,a,false)==S::Announce);
  S awake;
  assert(awake.poll(0,true,false,true,a,false)==S::Announce);
  assert(awake.poll(1,true,false,true,a,false)==S::Continue);
}
