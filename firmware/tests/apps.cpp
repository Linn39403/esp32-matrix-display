#include "../src/apps_core.h"
#include "../src/forecast.h"
#include <cassert>
#include <sstream>
#include <fstream>
using namespace apps;
int main(int argc,char **argv){
 Config c;assert(c.valid());
 c.focus=1;c.rest=2;c.rounds=3;
 Timer t;
 uint64_t base=4294967200ULL;
 t.start(base,60);assert(t.seconds(base+1)==60);
 assert(t.action("pause",base+29900,&c));
 assert(t.seconds(base+80000)==31 && t.phase==Paused);
 assert(t.action("resume",base+90000,&c));
 t.tick(base+120100,&c);assert(t.onBreak()&&t.seconds(base+120100)==120);
 t.tick(base+300100,&c);assert(t.onBreak()&&t.stage==3);
 assert(t.action("skip",base+301000,&c));assert(t.stage==4&&!t.onBreak());
 t.tick(base+361000,&c);assert(t.phase==Done);
 assert(t.action("reset",base+400000,&c));assert(t.phase==Ready);
 t.start(base,60);t.tick(base+1000000,&c);assert(t.phase==Done);
 t.start(base,MaxDuration);assert(!t.action("skip",base,nullptr));
 t.tick(base+MaxDuration*1000ULL,nullptr);assert(t.phase==Done);
 Schedule s;s.enabled=1;s.count=2;
 s.rules[0]={0,1,4};s.rules[1]={0,64,6};assert(s.valid());
 assert(s.match(4*1440-480)==4); // Monday midnight SGT
 assert(s.match(3*1440-480)==6);
 assert(s.match(4*1440-479)==-1);
 s.rules[1].days=3;assert(!s.valid());
 s.rules[1].days=2;s.rules[1].minute=1440;assert(!s.valid());
 s.enabled=0;assert(s.match(4*1440-480)==-1);
 weather::Forecast f;
 std::istringstream feed(R"({"current":{"time":1798294500,"temperature_2m":25.6,"relative_humidity_2m":95,"weather_code":55},"hourly":{"time":[1798293600,1798297200,1798300800],"precipitation_probability":[88,86,83]}})");
 assert(weather::parse(feed,f,1798294522)&&f.humidity==95&&f.rain(1798294522)==86);
 assert(f.rain(1798297200)==83 && !f.fresh(1798297200));
 std::istringstream bad("{\"current\":{\"temperature_2m\":null}}");assert(!weather::parse(bad,f,1798294522));
 if(argc==2){std::ifstream real(argv[1]);assert(weather::parse(real,f,1798294522));}
}
