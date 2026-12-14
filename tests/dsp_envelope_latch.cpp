#include <snes/core/DSP.hpp>
#include <array>
#include <iostream>
#include <stdexcept>
using namespace snes;
static void check(bool ok,const char* msg){if(!ok)throw std::runtime_error(msg);}
int main(){try{
 std::array<u8,65536> ram{}; DSP d; d.connectRam(ram.data());d.writeRegister(0x6c,0x20);d.writeRegister(0x07,0x5f);d.writeRegister(0x4c,1);
 d.stepSample();d.stepSample(); // counter 30718; direct level 1520
 check(d.voice(0).envelope==1520,"direct gain level");
 d.writeRegister(0x07,0xfe); // bent increase, every second sample
 d.stepSample(); // not rate eligible; hidden candidate 1552
 check(d.voice(0).envelope==1520,"non-triggering sample must not commit");
 d.stepSample(); // eligible, previous hidden candidate crosses knee
 check(d.voice(0).envelope==1528,"bent increase must use the previous tentative envelope, not visible envelope");
 d.reset();d.writeRegister(0x6c,0x20);d.writeRegister(0x07,0x9f);d.writeRegister(0x4c,1);d.stepSample();
 check(d.voice(0).envelope==0,"negative candidate clamps to zero");
 d.writeRegister(0x07,0xff);d.stepSample();
 check(d.voice(0).envelope==8,"negative hidden candidate is unsigned for the bent knee comparison");
 std::cout<<"PASS DSP hidden envelope latch\n";return 0;
 }catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
