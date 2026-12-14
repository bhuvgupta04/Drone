#pragma once
#include <cmath>
#include <algorithm>

namespace fc {
struct Vec3 { float x=0, y=0, z=0; };
struct Quaternion { float w=1, x=0, y=0, z=0; };

// Mahony-style quaternion attitude estimator. Inputs: gyro rad/s, accel in g.
// Call at a fixed, measured sample interval. Reject invalid/near-zero acceleration.
class AttitudeEstimator {
 public:
  void reset() { q_ = {}; ix_=iy_=iz_=0; }
  void update(Vec3 gyro, Vec3 accel, float dt) {
    if (!(dt > 0.0f && dt <= 0.02f)) return;
    const float an=std::sqrt(accel.x*accel.x+accel.y*accel.y+accel.z*accel.z);
    if (an > 0.5f && an < 1.5f) {
      accel.x/=an; accel.y/=an; accel.z/=an;
      const float vx=2*(q_.x*q_.z-q_.w*q_.y);
      const float vy=2*(q_.w*q_.x+q_.y*q_.z);
      const float vz=q_.w*q_.w-q_.x*q_.x-q_.y*q_.y+q_.z*q_.z;
      const float ex=accel.y*vz-accel.z*vy;
      const float ey=accel.z*vx-accel.x*vz;
      const float ez=accel.x*vy-accel.y*vx;
      constexpr float kp=1.8f, ki=0.03f;
      ix_=std::clamp(ix_+ki*ex*dt,-0.2f,0.2f);
      iy_=std::clamp(iy_+ki*ey*dt,-0.2f,0.2f);
      iz_=std::clamp(iz_+ki*ez*dt,-0.2f,0.2f);
      gyro.x+=kp*ex+ix_; gyro.y+=kp*ey+iy_; gyro.z+=kp*ez+iz_;
    }
    const float qw=q_.w, qx=q_.x, qy=q_.y, qz=q_.z;
    q_.w += 0.5f*(-qx*gyro.x-qy*gyro.y-qz*gyro.z)*dt;
    q_.x += 0.5f*( qw*gyro.x+qy*gyro.z-qz*gyro.y)*dt;
    q_.y += 0.5f*( qw*gyro.y-qx*gyro.z+qz*gyro.x)*dt;
    q_.z += 0.5f*( qw*gyro.z+qx*gyro.y-qy*gyro.x)*dt;
    const float qn=std::sqrt(q_.w*q_.w+q_.x*q_.x+q_.y*q_.y+q_.z*q_.z);
    if (qn > 0.0f) { q_.w/=qn; q_.x/=qn; q_.y/=qn; q_.z/=qn; }
  }
  Quaternion quaternion() const { return q_; }
 private:
  Quaternion q_{}; float ix_=0,iy_=0,iz_=0;
};
}
