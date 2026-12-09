// Original MMIO tests for the shared manual/automatic controller lines.
#include <snes/core/Bus.hpp>
#include <snes/core/Controller.hpp>
#include <iostream>
#include <stdexcept>
using namespace snes;
static void require(bool b,const char* msg){if(!b)throw std::runtime_error(msg);}
int main(){try{
 Bus b;Controller a,c,d,e,f;b.connect(nullptr,nullptr,nullptr,nullptr,nullptr,&a,&c,&d,&e,&f);
 a.setButton(Controller::B,true);a.setButton(Controller::R,true);c.setButton(Controller::Y,true);
 b.write(0x4200,1);b.notifyVBlankStart();require(b.read(0x4212)&1,"busy at start");
 b.stepMasterCycles(4223);require(b.read(0x4212)&1,"busy until last clock");b.stepMasterCycles(1);
 require(!(b.read(0x4212)&1),"busy clears");require(b.read16(0x4218)==0x8010,"joy1 serial word");require(b.read16(0x421a)==0x4000,"joy2 serial word");
 require((b.read(0x4016)&1)==1 && (b.read(0x4017)&1)==1,"automatic read clocks past all pad bits");
 b.write(0x4016,1);b.write(0x4016,0);require((b.read(0x4016)&1)==1 && (b.read(0x4016)&1)==0,"manual latch restarts packet");
 // Mouse manual continuation after first 16 automatic bits: Y sign and 7-bit magnitude.
 a.setDevice(Controller::Mouse);a.moveMouse(5,-3);b.notifyVBlankStart();b.stepMasterCycles(4224);
 require(b.read16(0x4218)==1,"mouse signature");unsigned tail=0;for(unsigned i=0;i<16;++i)tail=(tail<<1)|(b.read(0x4016)&1);require(tail==0x8305,"mouse continuation");
 // MP5 identification and WRIO-controlled second pair.
 b.setMultitapPort2(true);b.write(0x4016,1);require((b.read(0x4017)&3)==2,"multitap signature");b.write(0x4016,0);
 e.setButton(Controller::A,true);f.setButton(Controller::Start,true);d.setButton(Controller::X,true);
 b.write(0x4201,0);b.notifyVBlankStart();b.stepMasterCycles(1000);b.stepMasterCycles(3224);
 require(b.read16(0x421a)==0x0080 && b.read16(0x421e)==0x1000,"multitap low pair");
 b.write(0x4201,0x80);b.notifyVBlankStart();b.stepMasterCycles(4224);
 require(b.read16(0x421a)==0x4000 && b.read16(0x421e)==0x0040,"multitap high pair");
 c.setDevice(Controller::Disconnected);b.setMultitapPort2(false);b.notifyVBlankStart();b.stepMasterCycles(4224);require(b.read16(0x421a)==0 && (b.read(0x4017)&3)==0,"disconnected data lines");
 std::cout<<"Automatic serial clocks, manual relatch, mouse continuation, multitap identification and both pairs, disconnected port passed\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
