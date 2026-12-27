#include "../src/mirror.h"
int main(){
 mirror::Viewer v{};
 constexpr size_t n=mirror::PacketSize;
 string a(n,'a'),b(n,'b'),c(n,'c');
 v.fresh=true;quota=100;
 v.push(a.data(),100);
 quota=-1;v.push(b.data(),110);assert(result==a);
 quota=100;v.push(b.data(),130);assert(result==a+b);
 v.push(b.data(),150);assert(result==a+b);
 quota=7;v.push(c.data(),160);
 quota=-1;v.push(b.data(),172);
 quota=100;v.push(a.data(),184);v.push(a.data(),196);
 assert(result==a+b+c+a);
 v.push(a.data(),1696);assert(result==a+b+c+a+a);
 quota=-1;v.push(c.data(),1708);quota=100;v.push(b.data(),1720);
 assert(result==a+b+c+a+a+b);
 quota=-1;v.push(a.data(),6800);assert(v.client.fd()==-1);
}
