// Run on a workstation with g++ -std=c++11 tests/frames.cpp -o /tmp/frames && /tmp/frames
#include "../src/matrix_frames.h"
#include <initializer_list>
#include <cassert>
using namespace panel;
int main(){
  Content c;
  assert(valid(c));
  c.mode=Text;
  assert(!valid(c));
  c.bytes=decode("4142",4,c.message,MaxBytes);
  c.columns=decode("0180ff",6,c.strip,MaxColumns);
  assert(c.bytes==2 && c.columns==3 && c.strip[0]==1 && c.strip[1]==128 && valid(c));
  assert(!decode("0",1,c.strip,MaxColumns));
  assert(!decode("xx",2,c.strip,MaxColumns));
  assert(!decode("1122",4,c.strip,1));
  uint8_t f[Width];
  render(c.strip,3,Still,0,f);
  assert(f[14]==1 && f[15]==128 && f[16]==255);
  render(c.strip,3,Left,0,f);
  assert(f[31]==1 && f[30]==0);
  render(c.strip,3,Right,0,f);
  assert(f[0]==255 && f[1]==0);
  render(c.strip,3,Blink,1,f);
  assert(!lit(f,Width));
  render(c.strip,3,Bounce,29,f);
  assert(f[29]==1 && f[31]==255);
  c.columns=MaxColumns;
  c.textEffect=Still;
  assert(!valid(c));
  c.textEffect=Bounce;
  assert(valid(c));
  c.strip[MaxColumns-1]=81;
  render(c.strip,MaxColumns,Bounce,MaxColumns-Width,f);
  assert(f[31]==81);
  for(int n:{1,31,32,33,2048})
    for(int fx=Still;fx<=Blink;fx++)
      for(unsigned j=0;j<5000;j++)render(c.strip,n,fx,j,f);
  c.mode=Art;
  assert(!valid(c));
  c.picture[0]=0x80;
  assert(valid(c));
  render(c.picture,Width,Still,0,f);
  assert(!memcmp(c.picture,f,Width));
  c.mode=123;
  assert(!valid(c));
}
