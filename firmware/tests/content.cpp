#include <cstdint>
#include <array>
#include <map>
#include <cassert>
#include <cstring>
#include <iostream>
#include <string>
using namespace std;
struct String: string {
  using string::string;
  using string::operator+=;
  String& operator+=(int n){ append(to_string(n));return *this; }
};
bool testingWifi=false, sleeping=false,restartScreen=false, trusted=true;
namespace updater{bool reboot=false,allowed=false,handle=false;}
bool online(){return true;}
bool synced(){return true;}
#include <ctime>
bool localWrite(){return trusted;}
uint32_t millis(){return 0;}
uint16_t stepMs(){return 85;}
constexpr int CONTENT_LENGTH_UNKNOWN=0;
struct Network{int localIP(){return 5;} int softAPIP(){return 3;}} WiFi;
struct Nvs{
 string memory;
 int writes=0;
 bool fail=false;
 bool isKey(const char*){return !memory.empty();}
 size_t getBytesLength(const char*){return memory.size();}
 size_t putBytes(const char*,const void*p,size_t n){
  if(fail)return 0;
  memory.assign((const char*)p,n);writes++;return n;
 }
 size_t getBytes(const char*,void*p,size_t n){
  assert(memory.size()==n);memcpy(p,memory.data(),n);return n;
 }
} prefs;
struct Matrix{
 uint8_t pixels[32]={};
 Matrix* getGraphicObject(){return this;}
 int getChar(int c,int,uint8_t *dest){*dest=c;return 1;}
 void setBuffer(int start,int n,uint8_t *p){assert(start==31 && n==32);memcpy(pixels,p,n);}
} matrix;
struct Http{
 map<string,String> args;
 int code;
 string output;
 bool hasArg(const char *k){return args.count(k);}
 String arg(const char *k){return args[k];}
 void send(int status,const char*,const char *body){code=status;output=body;}
 void sendHeader(const char*,const char*){}
 void setContentLength(int){}
 void sendContent(const String &s){output+=s;}
} server;
#include "../src/content.h"
void panel::activateApp(uint8_t){}
int main(){
 panel::load();assert(!panel::current.mode);
 server.args={{"active","1"},{"effect","0"},{"strip","0180"},{"message","4142"}};
 trusted=false;panel::saveContent();assert(server.code==403);
 trusted=true;panel::saveContent();assert(server.code==200&&prefs.writes==1&&restartScreen);
 panel::saveContent();assert(prefs.writes==1);
 panel::begin();panel::animate();
 assert(matrix.pixels[15]==1&&matrix.pixels[16]==128);
 panel::current=panel::Content{};panel::load();assert(panel::current.mode==1);
 server.args["strip"]="zz";panel::saveContent();assert(server.code==400&&panel::current.mode==1);
 server.args["strip"]=String(66,'1');panel::saveContent();assert(server.code==400);
 server.args={{"active","2"},{"effect","0"},{"picture",String(64,'f')}};
 prefs.fail=true;panel::saveContent();assert(server.code==500&&panel::current.mode==1);
 prefs.fail=false;panel::saveContent();assert(server.code==200&&panel::current.mode==2);
 panel::begin();panel::animate();for(auto b:matrix.pixels)assert(b==255);
 prefs.memory.resize(offsetof(panel::Content,stop));
 panel::current=panel::Content{};panel::load();
 assert(panel::current.mode==2 && !panel::current.stop[0]);
 for(const char *bad:{"","1234","123456","3e203"," 1234"}){
   server.args={{"active","3"},{"stop",bad}};panel::saveContent();
   assert(server.code==400 && panel::current.mode==2);
 }
 server.args={{"active","3"},{"stop","01012"}};panel::saveContent();
 assert(server.code==200);
 panel::current=panel::Content{};panel::load();
 assert(panel::current.mode==3 && !strcmp(panel::current.stop,"01012"));
 assert(panel::current.picture[0]==255 && panel::current.bytes==2);
 static_assert(offsetof(panel::Content,stop)==2888,"Legacy content moved");
 static_assert(offsetof(panel::Content,selection)==2894,"Legacy stop moved");
 prefs.memory.resize(offsetof(panel::Content,selection));
 panel::current=panel::Content{};panel::load();
 assert(panel::current.selection.all()&&!strcmp(panel::current.stop,"01012"));
 int initial=prefs.writes;
 for(const char *bad:{"","63,","63,,137","1,1","63,63","ABCDEFGHI","*A","<","63 1"}){
   server.args["services"]=bad;panel::saveContent();
   assert(server.code==400&&prefs.writes==initial&&panel::current.selection.all());
 }
 server.args["services"]="63M,137";panel::saveContent();
 assert(server.code==200 && prefs.writes==initial+1);
 panel::current=panel::Content{};panel::load();
 auto &selection=panel::current.selection;
 assert(selection.includes("63M")&&!selection.includes("63")&&selection.includes("137"));
 server.args={{"active","0"}};panel::saveContent();
 assert(!selection.all());
 server.args={{"active","3"},{"stop","01012"}};panel::saveContent();
 assert(!selection.all());
 server.args["stop"]="12345";server.args["services"]="63M";
 panel::saveContent();assert(server.code==409&&!strcmp(panel::current.stop,"01012"));
 server.args["services"]="*";
 prefs.fail=true;panel::saveContent();assert(server.code==500&&!selection.all());
 prefs.fail=false;panel::saveContent();assert(server.code==200&&selection.all());
 assert(selection.includes("15")&&selection.includes("63M"));
 String maxIDs;
 for(int i=0;i<40;i++){if(i)maxIDs+=',';maxIDs+=10000000+i;}
 server.args["services"]=maxIDs;panel::saveContent();
 assert(server.code==200 && selection.includes("10000039"));
 server.args["services"]+=",5";panel::saveContent();assert(server.code==400);
 server.args={{"active","3"},{"stop","01012"}};panel::saveContent();
 assert(selection.all() && panel::current.picture[0]==255 && panel::current.bytes==2);
 server.args["services"]="63M";panel::saveContent();assert(server.code==200);
 prefs.memory.resize(3254);panel::current=panel::Content{};panel::load();
 assert(panel::current.mode==3 && !selection.all() && selection.includes("63M") && panel::current.apps.focus==25);
 server.args={{"active","4"},{"area","47"}};panel::saveContent();assert(server.code==400);
 server.args["area"]="46";panel::saveContent();assert(server.code==200 && panel::current.apps.area==46);
 server.args={{"active","5"},{"focus","1"},{"rest","5"},{"rounds","4"}};
 prefs.fail=true;panel::saveContent();assert(server.code==500&&panel::current.mode==4);prefs.fail=false;
 panel::saveContent();assert(server.code==200 && panel::current.apps.focus==1);
 server.args={{"active","6"},{"target","0"},{"duration","0"}};panel::saveContent();assert(server.code==400);
 server.args["duration"]="30";panel::saveContent();assert(server.code==200);
 server.args["target"]="123";panel::saveContent();assert(server.code==400);
 server.args["target"]="2147483647";panel::saveContent();assert(server.code==200);
 panel::current=panel::Content{};panel::load();
 assert(panel::current.apps.target==2147483647 && panel::current.apps.duration==30 && selection.includes("63M"));
 server.args={{"active","0"}};panel::saveContent();assert(server.code==200);
 {String out;panel::encodeContent(out);cout<<out<<endl;}
 server.args={{"active","1"},{"effect","1"},{"strip",String(4096,'f')},{"message",String(1600,'a')}};
 panel::saveContent();assert(server.code==200);
 {String out;panel::encodeContent(out);cout<<out<<endl;}
}
