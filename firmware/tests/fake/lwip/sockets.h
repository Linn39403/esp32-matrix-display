#pragma once
#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <algorithm>
#include <cassert>
using namespace std;
constexpr int MSG_DONTWAIT=0;
int quota;
string result;
int send(int,const void *p,size_t n,int){
 if(quota<0){errno=EAGAIN;return -1;}
 int len=min(int(n),quota);result.append((const char *)p,len);return len;
}
int recv(int,void*,int,int){errno=EWOULDBLOCK;return -1;}
struct WiFiClient {int socket=1;int fd(){return socket;} void stop(){socket=-1;} void setNoDelay(bool){}};
struct Server {WiFiClient client(){return WiFiClient{};} void send(int,const char*,const char*){}} server;
namespace panel{constexpr int Width=32;struct Content{int mode=0;} current;}
namespace updater{bool reboot=false;}
bool sleeping=false,dimmed=false;
struct Matrix {Matrix* getGraphicObject(){return this;} void getBuffer(int start,int count,uint8_t *data){assert(start==31 && count==32);data[0]=0x81;data[31]=0x3f;}} matrix;
uint32_t millis(){return 100;}
