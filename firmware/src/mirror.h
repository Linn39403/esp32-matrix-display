#pragma once
#include <lwip/sockets.h>

// One in-progress SSE message per socket. Never queue a history of animation
// frames. A slow viewer skips ahead once the partial message is complete.
namespace mirror {
constexpr size_t Width=panel::Width;
constexpr size_t PayloadSize=2+2*Width;
constexpr size_t PacketSize=5+PayloadSize+2;
struct Viewer {
  WiFiClient client;
  uint32_t sent=0,progress=0;
  size_t offset=0;
  bool fresh=false;
  char packet[PacketSize];
  void push(const char *latest,uint32_t now){
    if(!offset){
      if(!fresh && now-sent<1500 && !memcmp(packet,latest,PacketSize))return;
      memcpy(packet,latest,PacketSize);
      fresh=true; // Not delivered until send accepts the entire packet.
    }
    int n=::send(client.fd(),packet+offset,PacketSize-offset,MSG_DONTWAIT);
    if(n<0&&(errno==EAGAIN||errno==EWOULDBLOCK||errno==EINTR)){
      if(now-progress>5000)client.stop();
      return;
    }
    if(n<=0){client.stop();return;}
    offset+=size_t(n);
    progress=now;
    if(offset==PacketSize){
      fresh=false;
      offset=0;
      sent=now;
    }
  }
};
Viewer viewers[2];
uint32_t checked=0;

// The snapshot and live stream use the same 66 bytes, without a terminator.
void encode(char *out){
  uint8_t frame[Width]={};
  if(!sleeping)matrix.getGraphicObject()->getBuffer(Width-1,Width,frame);
  out[0]='0'+panel::current.mode;out[1]=sleeping?'2':dimmed?'1':'0';
  static const char hex[]="0123456789abcdef";
  for(size_t i=0;i<Width;i++){
    out[2+i*2]=hex[frame[i]>>4];
    out[3+i*2]=hex[frame[i]&15];
  }
}

void open(){
  for(auto &v:viewers){
    if(v.client.fd()>=0)continue;
    v.client=server.client();
    v.client.setNoDelay(true);
    static const char header[]="HTTP/1.1 200 OK\r\nContent-Type: text/event-stream\r\n"
        "Cache-Control: no-store\r\nConnection: close\r\n\r\n";
    if(::send(v.client.fd(),header,sizeof header-1,MSG_DONTWAIT)!=int(sizeof header-1)){
      v.client.stop();return;
    }
    v.fresh=true;v.offset=0;v.progress=millis();
    return;
  }
  server.send(503,"text/plain","Live view busy");
}
void tick(){
  const uint32_t now=millis();
  if(now-checked<12)return;
  checked=now;
  bool needed=false;
  for(auto &v:viewers){
    if(v.client.fd()<0)continue;
    char byte;
    if(updater::reboot || ::recv(v.client.fd(),&byte,1,MSG_DONTWAIT)>=0 ||
       (errno!=EAGAIN && errno!=EWOULDBLOCK && errno!=EINTR)){v.client.stop();continue;}
    needed=true;
  }
  if(!needed)return;
  char msg[PacketSize]={'d','a','t','a',':'};
  encode(msg+5);
  msg[PacketSize-2]=msg[PacketSize-1]='\n';
  for(auto &v:viewers)if(v.client.fd()>=0)v.push(msg,now);
}
}
