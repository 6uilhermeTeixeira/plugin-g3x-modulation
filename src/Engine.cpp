#include "Engine.hpp"
#include <algorithm>
#include <cmath>
namespace g3x {
namespace { constexpr double pi=3.14159265358979323846; }
void Engine::prepare(double sampleRate,int,int){
 rate_=std::isfinite(sampleRate)?std::clamp(sampleRate,8000.0,192000.0):48000.0;
 const auto size=static_cast<std::size_t>(rate_*0.08)+4;
 for(auto& line:ring_)line.assign(size,0.0F);
 modeFadeLength_=std::max(1,static_cast<int>(rate_*0.02));
 reset();
}
void Engine::reset() noexcept{
 for(auto& line:ring_)std::fill(line.begin(),line.end(),0.0F);
 feedbackState_.fill(0.0F);
 for(auto& ch:apInput_)ch.fill(0.0F);
 for(auto& ch:apOutput_)ch.fill(0.0F);
 cursor_=0;phase_=0;currentMode_=-1;previousMode_=0;modeFadeRemaining_=0;
}
void Engine::setTempo(double bpm) noexcept{
 if(std::isfinite(bpm)&&bpm>=20&&bpm<=400)bpm_=bpm;
}
float Engine::read(int ch,double delay) const noexcept{
 const auto& line=ring_[static_cast<std::size_t>(ch)];
 if(line.empty())return 0;
 double pos=static_cast<double>(cursor_)-std::clamp(delay,1.0,static_cast<double>(line.size()-2));
 if(pos<0)pos+=line.size();
 const auto i=static_cast<std::size_t>(pos);
 const float t=static_cast<float>(pos-i);
 return line[i]+(line[(i+1)%line.size()]-line[i])*t;
}
void Engine::process(float* const* ch,int count,int samples) noexcept{
 if(!ch||samples<=0||ring_[0].empty())return;
 count=std::clamp(count,0,2);
 const int modeValue=std::clamp(static_cast<int>(params_[mode]),0,2);
 if(currentMode_<0)currentMode_=modeValue;
 else if(modeValue!=currentMode_){
  previousMode_=currentMode_;
  currentMode_=modeValue;
  modeFadeRemaining_=modeFadeLength_;
 }
 const float depthValue=std::clamp(params_[depth],0.0F,1.0F);
 const float feedbackValue=std::clamp(params_[feedback],-0.9F,0.9F);
 const float wetMix=std::clamp(params_[mix],0.0F,1.0F);
 const float widthValue=std::clamp(params_[width],0.0F,2.0F);
 const float out=std::pow(10.0F,std::clamp(params_[outputDb],-12.0F,12.0F)/20.0F);
 const std::array<double,5> beats{4.0,2.0,1.0,0.5,0.25};
 const int divisionValue=std::clamp(static_cast<int>(params_[division]),0,4);
 const double rateHz=params_[sync]>0.5F
   ? bpm_/(60.0*beats[divisionValue]) : std::clamp(static_cast<double>(params_[g3x::rateHz]),0.02,10.0);
 for(int i=0;i<samples;++i){
  for(int c=0;c<count;++c){
   if(!ch[c])continue;
   const float dry=std::isfinite(ch[c][i])?ch[c][i]:0.0F;
   const double lfo=std::sin(phase_+(c==1?widthValue*pi*0.5:0.0));
   std::array<float,3> modes{};
   const double chorusDelay=rate_*0.014+rate_*0.007*depthValue*lfo;
   const double flangeDelay=rate_*0.003+rate_*0.002*depthValue*lfo;
   modes[0]=read(c,chorusDelay);
   modes[1]=read(c,flangeDelay);
   float phaseInput=dry+feedbackState_[c]*feedbackValue;
   const float coefficient=static_cast<float>(0.2+0.6*(0.5+0.5*lfo)*depthValue);
   for(int stage=0;stage<4;++stage){
    const float next=-coefficient*phaseInput+apInput_[c][stage]
      +coefficient*apOutput_[c][stage];
    apInput_[c][stage]=phaseInput;
    apOutput_[c][stage]=next;
    phaseInput=next;
   }
   modes[2]=phaseInput;
   feedbackState_[c]=modes[2];

   float wet=modes[currentMode_];
   if(modeFadeRemaining_>0){
    const float blend=1.0F-static_cast<float>(modeFadeRemaining_)
      /static_cast<float>(modeFadeLength_);
    wet=modes[previousMode_]*(1.0F-blend)+wet*blend;
   }
   ring_[c][cursor_]=dry+wet*feedbackValue;
   const float result=params_[bypass]>0.5F?dry:(dry*(1.0F-wetMix)+wet*wetMix)*out;
   ch[c][i]=std::isfinite(result)?result:0;
  }
  if(modeFadeRemaining_>0)--modeFadeRemaining_;
  phase_+=2*pi*rateHz/rate_;
  if(phase_>=2*pi)phase_-=2*pi;
  cursor_=(cursor_+1)%ring_[0].size();
 }
}
}
