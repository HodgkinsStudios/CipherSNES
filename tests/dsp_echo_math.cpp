#include <snes/core/DSP.hpp>
#include <array>
#include <iostream>
#include <stdexcept>
using namespace snes;
static void check(bool b,const char* msg){if(!b)throw std::runtime_error(msg);}
static void put(std::array<u8,65536>& ram,unsigned a,int x){ram[a]=u8(x);ram[a+1]=u8(unsigned(x)>>8);}
static int get(const std::array<u8,65536>& ram,unsigned a){unsigned x=ram[a]|(unsigned(ram[a+1])<<8);return x>=32768?int(x)-65536:int(x);}
int main(){try{
 std::array<u8,65536> ram{}; DSP d;d.connectRam(ram.data());
 d.writeRegister(0x6d,0x20);d.writeRegister(0x6c,0x20);d.writeRegister(0x2c,64);d.writeRegister(0x3c,64);
 // FIR7 samples the newest stereo input. FIR0 samples the oldest.
 d.writeRegister(0x7f,64);put(ram,0x2000,1000);put(ram,0x2002,-2000);d.stepSample();
 check(d.lastOutputLeft()==250&&d.lastOutputRight()==-500,"FIR7 must select newest stereo sample");
 d.writeRegister(0x7f,0);d.writeRegister(0x0f,64);put(ram,0x2000,0);put(ram,0x2002,0);
 for(int i=0;i<6;++i){d.stepSample();check(d.lastOutputLeft()==0&&d.lastOutputRight()==0,"FIR0 selected input early");}
 d.stepSample();check(d.lastOutputLeft()==250&&d.lastOutputRight()==-500,"FIR0 must select seven-sample-old input");
 // Feedback truncates to signed 16 bits before addition; echo writes are even.
 d.reset();d.writeRegister(0x6d,0x20);d.writeRegister(0x7f,64);d.writeRegister(0x0d,64);d.writeRegister(0x6c,0);
 put(ram,0x2000,12);put(ram,0x2002,-12);d.stepSample();
 check(get(ram,0x2000)==2&&get(ram,0x2002)==-4,"echo feedback must clear low bit after saturation");
 d.reset();d.writeRegister(0x6d,0x20);d.writeRegister(0x7f,127);d.writeRegister(0x0d,128);d.writeRegister(0x2c,128);d.writeRegister(0x6c,0);
 d.writeRegister(0x6f,127);d.writeRegister(0x6c,0x20);put(ram,0x2000,-32768);d.stepSample();d.writeRegister(0x6c,0);d.stepSample();
 check(get(ram,0x2000)==-32768&&d.lastOutputLeft()==-32768,"negative full-scale product wraps to signed 16 bits");
 std::cout<<"PASS DSP echo arithmetic\n";return 0;
 }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
