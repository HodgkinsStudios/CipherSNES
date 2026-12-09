#include "snes/core/Upd96050.hpp"
#include <iostream>
#include <cstdlib>
using namespace snes;
static void check(bool b,const char* why){if(!b){std::cerr<<why<<'\n';std::exit(1);}}
static u32 ld(u16 v,unsigned d){return 0xc00000|(u32(v)<<6)|d;}
static u32 op(unsigned alu,unsigned p,unsigned a,unsigned src,unsigned dst,unsigned dpl=0,unsigned dph=0,bool rp=false,bool ret=false){return (u32(ret)<<22)|(p<<20)|(alu<<16)|(a<<15)|(dpl<<13)|(dph<<9)|(u32(rp)<<8)|(src<<4)|dst;}
static u32 jp(unsigned c,unsigned address){return 0x800000|(c<<13)|((address&0x7ff)<<2)|((address>>11)&3);}
static void put(std::vector<u8>& f,unsigned pc,u32 v,bool big=false){for(unsigned i=0;i<3;++i)f[pc*3+i]=u8(v>>(8*(big?2-i:i)));}
int main(){
    std::vector<u8> f(Upd96050::FirmwareSize); Upd96050 cpu;
    check(!cpu.loadFirmware(std::vector<u8>(1)),"reject truncated firmware");
    put(f,0,ld(0x7ff,4));put(f,1,ld(0xabcd,15));put(f,2,op(0,0,0,15,6,1));
    put(f,3,jp(0xbe,3));put(f,4,ld(0x0400,7));put(f,5,ld(0x0042,6));
    put(f,6,jp(0xbe,6));put(f,7,ld(0xfffe,10));put(f,8,ld(3,13));
    put(f,9,ld(0,1));put(f,10,op(5,2,0,0,0));put(f,11,op(0,0,0,1,15));
    put(f,12,ld(0,2));put(f,13,op(5,3,1,0,0));put(f,14,op(0,0,0,2,15,1));
    put(f,15,ld(0x7ff,5));put(f,16,op(0,0,0,6,15,1,0,true));
    put(f,17,jp(0x141,0x21));put(f,0x2021,ld(0x55aa,15));put(f,0x2022,op(0,0,0,0,0,0,0,false,true));
    put(f,18,jp(0x1ff,0));f[0xc000+0x7ff*2]=0x34;f[0xc001+0x7ff*2]=0x12;
    check(cpu.loadFirmware(f),"load synthetic firmware");
    for(int i=0;i<3;++i)check(cpu.tick(),"initial instructions");
    check(cpu.ramRead(4094)==0xcd&&cpu.ramRead(4095)==0xab,"upper RAM word");
    check(cpu.hostReadStatus()==0x80,"DR request");
    check(cpu.tick()&&cpu.pc()==3,"wait branch");
    check(cpu.hostReadData()==0xcd&&cpu.hostReadStatus()==0x90,"low byte handshake");
    check(cpu.hostReadData()==0xab&&cpu.hostReadStatus()==0,"high byte handshake");
    for(int i=0;i<3;++i)check(cpu.tick(),"8 bit setup");
    check(cpu.hostReadStatus()==0x84&&cpu.hostReadData()==0x42&&cpu.hostReadStatus()==4,"8 bit handshake");
    for(int i=0;i<13;++i)check(cpu.tick(),"multiply and upper program call");
    check(cpu.pc()==0x2022,"high bank call");
    check(cpu.ramRead(0xfe0)==0xf4&&cpu.ramRead(0xfe1)==0xff,"signed product low word");
    check(cpu.ramRead(0xfe2)==0x34&&cpu.ramRead(0xfe3)==0x12,"upper data ROM word");
    check(cpu.ramRead(0xfe4)==0xaa&&cpu.ramRead(0xfe5)==0x55,"subroutine store");
    check(cpu.tick()&&cpu.pc()==18,"return");check(!cpu.tick()&&cpu.faulted(),"unknown branch fault");
    cpu.reset();check(cpu.ramRead(4094)==0xcd,"reset preserves RAM");
    std::vector<u8> big(Upd96050::FirmwareSize);put(big,0,ld(0x1234,6),true);
    check(cpu.loadFirmware(big,Upd96050::Endian::Big)&&cpu.tick()&&cpu.hostReadData()==0x34&&cpu.hostReadData()==0x12,"big-endian firmware");
    cpu.reset();check(cpu.advance(5,10,3)==1&&cpu.advance(5,10,3)==2,"fractional clock remainder");
    // Incoming host writes, no-flag read, and zero/carry branch.
    std::vector<u8> in(Upd96050::FirmwareSize);put(in,0,op(0,0,0,8,0));put(in,1,jp(0xbe,1));put(in,2,op(0,0,0,9,1));
    put(in,3,ld(1,3));put(in,4,op(5,1,0,3,0));put(in,5,jp(0x82,7));put(in,6,jp(0x1ff,0));put(in,7,jp(0x8a,9));put(in,8,jp(0x1ff,0));
    check(cpu.loadFirmware(in)&&cpu.tick(),"request incoming DR");cpu.hostWriteData(0xff);check(cpu.status()==0x9000,"incoming low status");cpu.hostWriteData(0xff);check(cpu.status()==0,"incoming high status");
    for(int i=0;i<6;++i)check(cpu.tick(),"incoming arithmetic/branch");check(cpu.pc()==9,"carry and zero branch");
    std::cout<<"PASS synthetic uPD96050 instruction/DR/RAM/clock tests\n";
}
