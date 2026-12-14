#include "../include/pid.hpp"
#include "../include/attitude.hpp"
#include "../include/gps_rth.hpp"
#include "../include/nmea_gga.hpp"
#include <cassert>
#include <cmath>
int main(){
  fc::PID p(1.0f,0.0f,0.0f,10.0f,1.0f);
  assert(std::abs(p.update(2,0,0.01f)-2.0f)<0.001f);
  assert(p.update(2,0,0.0f)==0.0f);
  fc::AttitudeEstimator a;
  for(int i=0;i<100;i++) a.update({0,0,0},{0,0,1},0.005f);
  const auto q=a.quaternion();
  assert(std::abs(q.w-1.0f)<0.01f);
  const auto n=fc::navigate_to({0,0},{0,0.001});
  assert(n.valid && n.distance_m>100 && n.distance_m<120);
  fc::NmeaGgaParser parser; fc::GgaFix fix;
  assert(parser.parse("$GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,*47",fix));
  assert(fix.valid && fix.satellites==8);
  assert(std::abs(fix.position.lat_deg-48.1173)<0.0001);
  assert(std::abs(fix.position.lon_deg-11.5166667)<0.0001);
  assert(!parser.parse("$GPGGA,broken",fix));
  return 0;
}
