#include "../src/reconnect.h"
#include <cassert>
int main(){
  ReconnectGate gate;
  assert(!gate.due(120000,false));
  assert(!gate.due(120001,true));
  assert(!gate.due(120501,false)); // short interruption
  assert(!gate.due(150500,true));
  assert(!gate.due(180499,true));
  assert(gate.due(180500,true));
  assert(!gate.due(180501,true));
  assert(gate.due(210500,true));
  gate.reset(); // explicit join
  assert(!gate.due(240501,true));
  assert(!gate.due(270501,false)); // USB onboarding or connected
  assert(!gate.due(0xfffffff0u,true));
  assert(!gate.due(0xfffffff0u+29999u,true));
  assert(gate.due(0xfffffff0u+30000u,true));
}
