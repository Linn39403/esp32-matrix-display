#pragma once
#include <stdint.h>
#include "apps_core.h"
#include <stddef.h>
#include <string.h>

// The browser and the display share this wire format. Column 0 is the
// leftmost column, and bit 0 lights the top row. One byte per column.
namespace panel {
constexpr uint16_t Width=32, MaxColumns=2048, MaxBytes=800;
enum Mode : uint8_t { Stocks, Text, Art, Buses, Weather, Pomodoro, Countdown };
enum Effect : uint8_t { Still, Left, Right, Bounce, Blink };

// Store service numbers, never positions in the live feed. An empty array
// means all services, including any that appear later.
struct Selection {
  static constexpr unsigned Limit=40;
  char ids[Limit][9]={};
  bool all() const {return !ids[0][0];}
  bool includes(const char *no) const {
    if(all())return true;
    for(const auto &id:ids){
      if(!id[0])break;
      if(!strcmp(id,no))return true;
    }
    return false;
  }
  bool valid() const {
    bool ended=false;
    for(unsigned i=0;i<Limit;i++){
      const char *id=ids[i];
      if(!*id){ended=true;continue;}
      if(ended || id[8] || strspn(id,"0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ")!=strlen(id))return false;
      for(unsigned j=0;j<i;j++)if(!strcmp(ids[j],id))return false;
    }
    return true;
  }
  bool parse(const char *value,size_t n){
    memset(ids,0,sizeof ids);
    if(n==1 && value[0]=='*')return true;
    if(!n || n>=sizeof ids || strlen(value)!=n)return false;
    for(unsigned i=0;i<Limit;i++){
      size_t len=strcspn(value,",");
      if(!len || len>=sizeof ids[i])return false;
      memcpy(ids[i],value,len);
      if(!value[len])return valid();
      value+=len+1;
    }
    return false;
  }
};

struct Content {
  uint8_t mode=Stocks, textEffect=Left, artEffect=Still, format=1;
  uint16_t bytes=0, columns=0;
  uint8_t message[MaxBytes]={}, strip[MaxColumns]={}, picture[Width]={};
  char stop[6]={};
  Selection selection;
  apps::Config apps;
};

inline bool stopCode(const char *p){
  for(int i=0;i<5;i++)if(p[i]<'0'||p[i]>'9')return false;
  return !p[5];
}

inline int nibble(char c){
  if(c>='0' && c<='9')return c-'0';
  if(c>='a' && c<='f')return c-'a'+10;
  if(c>='A' && c<='F')return c-'A'+10;
  return -1;
}
inline uint16_t decode(const char *p,size_t n,uint8_t *dest,size_t cap){
  if(!n || n%2 || n>2*cap)return 0;
  for(size_t j=0;j<n;j+=2){
    int a=nibble(p[j]),b=nibble(p[j+1]);
    if(a<0 || b<0)return 0;
    dest[j/2]=uint8_t((a<<4)|b);
  }
  memset(dest+n/2,0,cap-n/2);
  return n/2;
}
inline bool lit(const uint8_t *p,uint16_t n){
  for(uint16_t i=0;i<n;i++)if(p[i])return true;
  return false;
}
inline bool valid(const Content &c){
  if(c.format!=1 || !c.apps.valid() || c.mode>Countdown || c.textEffect>Blink || c.artEffect>Blink ||
     c.bytes>MaxBytes || c.columns>MaxColumns)return false;
  if((c.mode==Buses || c.stop[0]) && !stopCode(c.stop))return false;
  if(!c.selection.valid() || (!c.stop[0] && !c.selection.all()))return false;
  if(c.mode==Text){
    if(!c.bytes || !lit(c.strip,c.columns))return false;
    if(c.columns>Width && (c.textEffect==Still || c.textEffect==Blink))return false;
  }
  return c.mode!=Art || lit(c.picture,Width);
}

// Render one step without allocating, delaying, or touching the network.
inline void render(const uint8_t *src,int n,uint8_t effect,uint32_t tick,uint8_t *frame){
  int start=(Width-n)/2;
  const int cycle=n+Width;
  if(effect==Left)start=Width-1-int(tick%cycle);
  if(effect==Right)start=1-n+int(tick%cycle);
  if(effect==Bounce && n!=Width){
    int travel=n>Width?n-Width:Width-n;
    int pos=tick%(2*travel);
    if(pos>travel)pos=2*travel-pos;
    start=n>Width?-pos:pos;
  }
  for(int x=0;x<Width;x++){
    int i=x-start;
    frame[x]=(effect==Blink && (tick&1)) || i<0 || i>=n ? 0 : src[i];
  }
}
} // namespace panel
