#pragma once
#include <algorithm>
#include <cmath>
namespace fc {
class PID {
 public:
  PID(float kp,float ki,float kd,float out_limit,float i_limit)
    : kp_(kp),ki_(ki),kd_(kd),out_limit_(out_limit),i_limit_(i_limit) {}
  void reset(){integral_=0;previous_=0;has_previous_=false;}
  float update(float setpoint,float measurement,float dt){
    if(!(dt>0.0f && dt<=0.02f)) return 0.0f;
    const float error=setpoint-measurement;
    integral_=std::clamp(integral_+error*dt,-i_limit_,i_limit_);
    const float derivative=has_previous_?-(measurement-previous_)/dt:0.0f;
    previous_=measurement; has_previous_=true;
    return std::clamp(kp_*error+ki_*integral_+kd_*derivative,-out_limit_,out_limit_);
  }
 private:
  float kp_,ki_,kd_,out_limit_,i_limit_,integral_=0,previous_=0;
  bool has_previous_=false;
};
}
