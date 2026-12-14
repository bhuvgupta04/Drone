#pragma once
#include <cmath>
#include <cstdint>
#include <algorithm>
namespace fc {
struct GeoPoint { double lat_deg=0, lon_deg=0; };
struct NavSolution { float distance_m=0, bearing_deg=0, north_m=0, east_m=0; bool valid=false; };
inline NavSolution navigate_to(GeoPoint here,GeoPoint home){
  constexpr double R=6371000.0, rad=3.141592653589793/180.0;
  const double lat1=here.lat_deg*rad,lat2=home.lat_deg*rad;
  const double dlat=(home.lat_deg-here.lat_deg)*rad,dlon=(home.lon_deg-here.lon_deg)*rad;
  const double north=dlat*R, east=dlon*R*std::cos((lat1+lat2)*0.5);
  const double dist=std::sqrt(north*north+east*east);
  double bearing=std::atan2(east,north)/rad; if(bearing<0)bearing+=360.0;
  return {static_cast<float>(dist),static_cast<float>(bearing),static_cast<float>(north),static_cast<float>(east),true};
}
enum class RthState:uint8_t{GPS_INVALID,HOME_UNSET,READY,REQUESTED,NAVIGATING,ARRIVED,ABORTED};
class RthManager {
 public:
  bool setHome(GeoPoint p,bool fix_ok,uint8_t sats,uint32_t now){
    if(!fix_ok||sats<8||!valid(p))return false;
    home_=p;home_set_=true;home_time_=now;return true;
  }
  RthState update(GeoPoint current,bool fix_ok,uint8_t sats,uint32_t fix_age_ms,
                  bool receiver_ok,bool battery_ok,uint32_t now){
    if(!fix_ok||sats<8||fix_age_ms>1000){state_=RthState::GPS_INVALID;return state_;}
    if(!home_set_){state_=RthState::HOME_UNSET;return state_;}
    if(!receiver_ok||!battery_ok){state_=RthState::ABORTED;return state_;}
    const auto nav=navigate_to(current,home_);
    if(!nav.valid){state_=RthState::ABORTED;return state_;}
    if(state_==RthState::REQUESTED||state_==RthState::NAVIGATING)
      state_=nav.distance_m<3.0f?RthState::ARRIVED:RthState::NAVIGATING;
    else state_=RthState::READY;
    last_update_=now;return state_;
  }
  bool request(){if(home_set_&&state_==RthState::READY){state_=RthState::REQUESTED;return true;}return false;}
  NavSolution solution(GeoPoint p)const{return home_set_?navigate_to(p,home_):NavSolution{};}
  RthState state()const{return state_;}
 private:
  static bool valid(GeoPoint p){return std::isfinite(p.lat_deg)&&std::isfinite(p.lon_deg)&&std::abs(p.lat_deg)<=90&&std::abs(p.lon_deg)<=180;}
  GeoPoint home_{};bool home_set_=false;uint32_t home_time_=0,last_update_=0;RthState state_=RthState::GPS_INVALID;
};
}
