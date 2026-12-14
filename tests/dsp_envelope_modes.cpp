#include <snes/core/DSP.hpp>
#include <array>
#include <iostream>
#include <stdexcept>
using namespace snes;
static void check(bool b,const char* msg){if(!b)throw std::runtime_error(msg);}
int main(){try{
 std::array<u8,65536> ram{}; DSP d; d.connectRam(ram.data());d.writeRegister(0x6c,0x20);
 // GAIN linear increase at every sample must still overflow ATTACK into DECAY.
 d.writeRegister(0x07,0xdf);d.writeRegister(0x4c,1);
 for(int i=0;i<64;++i)d.stepSample();
 check(d.voice(0).envelope==2047&&d.voice(0).envelopeState==1,"GAIN overflow must transition attack to decay");
 // In decay state even a direct GAIN value can reach the sustain band.
 d.writeRegister(0x07,0x40);d.stepSample();
 check(d.voice(0).envelope==1024&&d.voice(0).envelopeState==1,"GAIN sustain comparison uses GAIN upper bits");
 d.writeRegister(0x07,0x20);d.stepSample();
 // GAIN 0x20 -> 0x200, high envelope bits 2 vs GAIN upper bits 1, remains decay.
 check(d.voice(0).envelope==512&&d.voice(0).envelopeState==1,"GAIN must not spuriously enter sustain");
 d.writeRegister(0x05,0x80);d.writeRegister(0x06,0x20);d.stepSample();
 check(d.voice(0).envelopeState==2,"decay-to-sustain compares tentative envelope even on non-rate sample");
 // ENVX reflects the envelope applied to this sample, rather than the
 // next envelope calculation. Noise at rate zero provides a fixed input.
 DSP latch;latch.connectRam(ram.data());latch.writeRegister(0x6c,0x20);
 latch.writeRegister(0x3d,1);latch.writeRegister(0x07,0x40);latch.writeRegister(0x4c,1);
 latch.writeRegister(0x08,0x5a);latch.writeRegister(0x09,0x33);
 check(latch.readRegister(0x08)==0x5a&&latch.readRegister(0x09)==0x33,"DSP output register writes must be readable until next publication");
 latch.stepSample();
 check(latch.voice(0).envelope==1024,"direct GAIN must calculate next envelope");
 check(latch.readRegister(0x08)==0&&latch.readRegister(0x09)==0,"first output uses preceding zero envelope");
 latch.writeRegister(0x07,0x20);latch.stepSample();
 check(latch.voice(0).envelope==512&&latch.readRegister(0x08)==0x40,"ENVX must publish previous envelope");
 check(latch.readRegister(0x09)==0xe0,"OUTX must use previous envelope for noise sample");
 latch.stepSample();
 check(latch.readRegister(0x08)==0x20&&latch.readRegister(0x09)==0xf0,"next output uses updated envelope");
 latch.writeRegister(0x18,0x7f);latch.writeRegister(0x19,0x7f);latch.stepSample();
 check(latch.readRegister(0x18)==0&&latch.readRegister(0x19)==0,"inactive voice publishes zero output");
 std::cout<<"PASS DSP envelope mode transitions\n";return 0;
 }catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
