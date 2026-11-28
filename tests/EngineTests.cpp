#include "Engine.hpp"
#include <array>
#include <cmath>
#include <vector>
int main(){
 g3x::Engine e;e.prepare(48000,512,2);
 std::array<float,g3x::paramCount> p{};p[g3x::rateHz]=1;p[g3x::mix]=0.0F;
 e.setParameters(p);std::vector<float>a(48000),b(48000);
 a[0]=1;b[0]=1;float* ch[]{a.data(),b.data()};
 e.process(ch,2,48000);
 if(a[0]!=1||b[0]!=1)return 1;
 e.reset();p[g3x::mix]=1;p[g3x::feedback]=0.9F;
 for(int mode=0;mode<3;++mode){
  p[g3x::mode]=static_cast<float>(mode);e.setParameters(p);
  a.assign(48000,0);b.assign(48000,0);a[0]=1;b[0]=1;
  ch[0]=a.data();ch[1]=b.data();e.process(ch,2,48000);
  for(float x:a)if(!std::isfinite(x))return 2;
  for(float x:b)if(!std::isfinite(x))return 3;
 }
 return 0;
}
