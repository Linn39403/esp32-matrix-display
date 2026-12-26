#include "../src/arrivals.h"
#include <cassert>
#include <sstream>
#include <iostream>
#include <fstream>

int main(int argc,char **argv){
  setenv("TZ","UTC0",1);tzset();
  using namespace arrivals;
  Board b{};
  std::istringstream input(R"({"services":[
    {"no":"137","next":{"time":"2026-01-01T08:01:00+08:00"},"next2":null},
    {"no":"63M","next":null},
    {"no":"63","next":{"time":"2026-01-01T07:59:59+08:00"},
    "next2":{"time":"2026-01-01T08:00:59+08:00"},
    "next3":{"time":"2026-01-01T08:12:05+08:00"}}]})");
  assert(!parse(input,b) && b.count==3);
  assert(!strcmp(b.lines[0].no,"63")&&!strcmp(b.lines[1].no,"63M")&&!strcmp(b.lines[2].no,"137"));
  uint32_t now=1767225600;
  assert(b.lines[0].minutes(now)==0 && b.lines[0].minutes(now,1)==12 && b.lines[0].minutes(now,2)==-1);
  assert(b.lines[0].minutes(now+60)==11 && b.lines[1].minutes(now)==-1 && b.lines[2].minutes(now)==1);
  for(const char *bad:{"{}","{","{\"services\":[{\"no\":\"?\"}]}"}){
    std::istringstream stream(bad);assert(parse(stream,b));
  }
  std::istringstream empty("{\"services\":[]}");assert(!parse(empty,b)&&!b.count);
  if(argc==2){
    std::ifstream stream(argv[1]);assert(!parse(stream,b));
    for(int i=0;i<b.count;i++){
      auto &s=b.lines[i];
      std::cout<<s.no<<' '<<s.eta[0]<<' '<<s.eta[1]<<' '<<s.eta[2]<<'\n';
    }
  }
}
