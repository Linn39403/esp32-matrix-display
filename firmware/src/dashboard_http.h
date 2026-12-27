#pragma once
#include <lwip/sockets.h>
#include <web_assets.h>

// Keep slow TCP transfers out of the synchronous WebServer handler. A slot
// owns the client and either a flash asset or its own snapshot of JSON.
class DashboardServer : public WebServer {
public:
  using WebServer::WebServer;
  void handleClient() override {
    // An idle speculative browser connection can monopolize the accept
    // queue. Only yield it to a waiting client before any request bytes.
    if(_currentStatus==HC_WAIT_READ && millis()-_statusChange>=750 &&
       !_currentClient.available() && _server.hasClient()){
      _currentClient.stop();
      _currentStatus=HC_NONE;
    }
    WebServer::handleClient();
  }
};

namespace dashboard {
struct Reply {
  WiFiClient peer;
  String json;
  const uint8_t *asset=nullptr;
  char header[256];
  size_t headerSize=0,length=0,offset=0;
  uint32_t progress=0,started=0;

  void release(){
    peer.stop();
    json=static_cast<const char *>(nullptr);
    asset=nullptr;
  }
  void begin(const char *type,const uint8_t *data,size_t size,bool compressed){
    asset=data;length=size;offset=0;
    headerSize=snprintf(header,sizeof header,
      "HTTP/1.1 200 OK\r\nContent-Type: %s\r\nContent-Length: %u\r\n"
      "Cache-Control: no-store\r\nX-Frame-Options: DENY\r\n%sConnection: close\r\n\r\n",
      type,unsigned(size),compressed?"Content-Encoding: gzip\r\n":"");
    if(headerSize>=sizeof header){release();return;}
    started=progress=millis();
    // Let TCP coalesce the short header with the first body chunk.
    peer.setNoDelay(false);
  }
  void finishJSON(){
    begin("application/json",nullptr,json.length(),false);
  }
  void tick(uint32_t now){
    if(peer.fd()<0)return;
    if(now-progress>6000 || now-started>16000){release();return;}
    const uint8_t *body=asset?asset:reinterpret_cast<const uint8_t*>(json.c_str());
    const bool prefix=offset<headerSize;
    const uint8_t *data=prefix?reinterpret_cast<const uint8_t*>(header)+offset:body+(offset-headerSize);
    size_t left=(prefix?headerSize:headerSize+length)-offset;
    int n=::send(peer.fd(),data,std::min<size_t>(left,1440),MSG_DONTWAIT);
    if(n<0&&(errno==EAGAIN||errno==EWOULDBLOCK||errno==EINTR))return;
    if(n<=0){release();return;}
    offset+=size_t(n);progress=now;
    if(offset==headerSize+length)release();
  }
};
Reply slots[2];
uint32_t lastVisit=0;
wifi_ps_type_t priorSleep=WIFI_PS_NONE;
bool awake=false;
void visit(){
  lastVisit=millis();
  if(awake)return;
  priorSleep=WiFi.getSleep();
  if(priorSleep!=WIFI_PS_NONE)WiFi.setSleep(false);
  awake=true;
}
void tick(){
  const auto now=millis();
  for(auto &slot:slots)slot.tick(now);
  if(awake && now-lastVisit>30000){
    if(priorSleep!=WIFI_PS_NONE)WiFi.setSleep(priorSleep);
    awake=false;
  }
}
Reply *acquire(WebServer &http,size_t bytes=0){
  visit();
  for(auto &slot:slots){
    if(slot.peer.fd()>=0)continue;
    if(bytes&&!slot.json.reserve(bytes))break;
    slot.peer=http.client();
    return &slot;
  }
  http.send(503,"text/plain","Dashboard busy. Retry shortly.");
  return nullptr;
}
void asset(WebServer &http,const char *type,const char *plain,const uint8_t *gzip,size_t len){
  Reply *slot=acquire(http);
  if(!slot)return;
  const String enc=http.header("Accept-Encoding");
  bool compress=enc.indexOf("gzip")>=0 && enc.indexOf("gzip;q=0")<0;
  slot->begin(type,compress?gzip:reinterpret_cast<const uint8_t*>(plain),compress?len:strlen(plain),compress);
}
}
