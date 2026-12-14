#pragma once
#include <array>
#include <cstdint>
namespace fc {
// CRSF channel frame decoder for standard 0x16 packed 11-bit channel payload.
// Feed bytes from a UART DMA/interrupt ring buffer; call frame() on each byte.
// This decoder does not arm motors or generate outputs.
class CrsfDecoder {
 public:
  bool feed(uint8_t b) {
    if (used_==0) { if (b==0xC8 || b==0xEA) buf_[used_++]=b; return false; }
    if (used_>=sizeof(buf_)) { used_=0; return false; }
    buf_[used_++]=b;
    if (used_==2) { expected_=static_cast<uint8_t>(buf_[1])+2; if(expected_>sizeof(buf_)||expected_<4){used_=0;return false;} }
    if(expected_ && used_==expected_) {
      const bool ok = buf_[2]==0x16 && buf_[1]>=24 && crc8(buf_.data()+2,expected_-3)==buf_[expected_-1];
      if(ok) decode();
      used_=0; expected_=0; return ok;
    }
    return false;
  }
  const std::array<uint16_t,16>& channels() const { return channels_; }
 private:
  static uint8_t crc8(const uint8_t* p,uint8_t n){
    uint8_t crc=0; while(n--){crc^=*p++; for(int i=0;i<8;i++) crc=(crc&0x80)?static_cast<uint8_t>((crc<<1)^0xD5):static_cast<uint8_t>(crc<<1);} return crc;
  }
  void decode(){
    const uint8_t* p=buf_.data()+3;
    for(int ch=0;ch<16;ch++){
      const int bit=ch*11, byte=bit/8, shift=bit%8;
      uint32_t v=static_cast<uint32_t>(p[byte]) | (static_cast<uint32_t>(p[byte+1])<<8) | (static_cast<uint32_t>(p[byte+2])<<16);
      channels_[ch]=static_cast<uint16_t>((v>>shift)&0x7FF);
    }
  }
  std::array<uint8_t,64> buf_{}; uint8_t used_=0,expected_=0;
  std::array<uint16_t,16> channels_{};
};
}
