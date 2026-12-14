#pragma once
#include "gps_rth.hpp"
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>

namespace fc {
// Small allocation-free NMEA GGA parser. Feed one complete '$...*HH' line.
// Only GGA position/fix/satellite fields are used. Checksum is mandatory.
struct GgaFix { GeoPoint position{}; uint8_t satellites=0; bool valid=false; };
class NmeaGgaParser {
 public:
  bool parse(const char* line,GgaFix& out) const {
    if(!line || line[0]!='$') return false;
    const char* star=std::strchr(line,'*');
    if(!star || std::strlen(star)<3) return false;
    uint8_t sum=0; for(const char* p=line+1;p<star;p++) sum^=static_cast<uint8_t>(*p);
    char hex[3]={star[1],star[2],0};
    if(static_cast<uint8_t>(std::strtoul(hex,nullptr,16))!=sum) return false;
    char copy[128]; const size_t n=static_cast<size_t>(star-line);
    if(n>=sizeof(copy)) return false;
    std::memcpy(copy,line,n); copy[n]=0;
    char* fields[16]{}; int count=0; char* save=nullptr;
    for(char* tok=std::strtok_r(copy,",",&save);tok && count<16;tok=std::strtok_r(nullptr,",",&save)) fields[count++]=tok;
    if(count<8 || std::strstr(fields[0],"GGA")==nullptr) return false;
    const int quality=std::atoi(fields[6]);
    const int sats=std::atoi(fields[7]);
    if(quality<=0 || sats<4) { out.valid=false; return true; }
    double lat=0,lon=0;
    if(!coordinate(fields[2],fields[3],lat)||!coordinate(fields[4],fields[5],lon)) return false;
    out.position={lat,lon}; out.satellites=static_cast<uint8_t>(sats>255?255:sats); out.valid=true;
    return true;
  }
 private:
  static bool coordinate(const char* value,const char* hemi,double& degrees){
    if(!value||!hemi||!*value||!*hemi) return false;
    const double raw=std::strtod(value,nullptr);
    const double whole=std::floor(raw/100.0);
    const double minutes=raw-whole*100.0;
    if(minutes<0||minutes>=60) return false;
    degrees=whole+minutes/60.0;
    if(hemi[0]=='S'||hemi[0]=='W') degrees=-degrees;
    else if(hemi[0]!='N'&&hemi[0]!='E') return false;
    return std::isfinite(degrees);
  }
};
}
