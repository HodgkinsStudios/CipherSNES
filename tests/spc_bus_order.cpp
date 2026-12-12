#include <snes/core/APU.hpp>
#include <algorithm>
#include <cstdint>
#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <vector>
namespace {
using snes::APU;
using snes::u8;
using snes::u16;
using Kind=APU::BusKind;
struct Phase { Kind kind; u16 addr; };
void require(bool value, const char* msg) { if(!value) throw std::runtime_error(msg); }
void setup(APU& a, std::initializer_list<u8> code) {
    std::vector<u8> ipl(64,0); std::copy(code.begin(), code.end(), ipl.begin());
    require(a.loadIpl(ipl),"fixture IPL"); a.reset();
    a.enableBusTrace(true,64);
}
void phases(APU& a, std::initializer_list<Phase> expected, unsigned cycleCount) {
    a.stepCycles(cycleCount);
    const auto trace=a.busTrace();
    require(a.spc700().instructions()==1,"exactly one SPC instruction");
    require(a.spc700().cycles()==cycleCount,"instruction clock count unchanged");
    std::vector<Phase> observed;
    for(auto& t:trace) if(t.kind!=Kind::Idle) observed.push_back({t.kind,t.address});
    require(observed.size()==expected.size(),"SPC phase count");
    unsigned i=0;
    for(auto p:expected) { require(p.kind==observed[i].kind&&p.addr==observed[i].addr,"SPC bus access order"); ++i; }
}
}
int main(){try{
    // Every dp,dp ALU instruction reads source before fetching destination.
    // Include real input port as source and output port as destination;
    // the two latches remain distinct even at the same mapped address.
    for(u8 opcode:{0x09,0x29,0x49,0x69,0x89,0xa9}) {
        APU a; setup(a,{opcode,0xf4,0xf5}); a.writeCpuPort(0,0x12);a.writeCpuPort(1,0x34);
        if(opcode==0x69) {
            phases(a,{{Kind::Opcode,0xffc0},{Kind::Operand,0xffc1},{Kind::Read,0x00f4},{Kind::Operand,0xffc2},{Kind::Read,0x00f5}},6);
            require(a.readCpuPort(1)==0,"CMP cannot write output latch");
        } else {
            phases(a,{{Kind::Opcode,0xffc0},{Kind::Operand,0xffc1},{Kind::Read,0x00f4},{Kind::Operand,0xffc2},{Kind::Read,0x00f5},{Kind::Write,0x00f5}},6);
            const u8 expected=opcode==0x09?0x36:opcode==0x29?0x10:opcode==0x49?0x26:opcode==0x89?0x46:0x21;
            require(a.readCpuPort(1)==expected,"ALU result preserved");
        }
    }
    { APU a; setup(a,{0xfa,0xf4,0xf5});a.writeCpuPort(0,0x71);
      phases(a,{{Kind::Opcode,0xffc0},{Kind::Operand,0xffc1},{Kind::Read,0x00f4},{Kind::Operand,0xffc2},{Kind::Write,0x00f5}},5);
      require(a.readCpuPort(1)==0x71,"MOV source value"); }
    // Both word operations alternate read/write low, then read/write high.
    // Carry and borrow must propagate between the two bytes.
    for(u8 opcode:{0x1a,0x3a}) {
        APU a;setup(a,{opcode,0x40});a.writeSpcMemory(0x40,opcode==0x3a?0xff:0);a.writeSpcMemory(0x41,0x12);
        phases(a,{{Kind::Opcode,0xffc0},{Kind::Operand,0xffc1},{Kind::Read,0x40},{Kind::Write,0x40},{Kind::Read,0x41},{Kind::Write,0x41}},6);
        require(a.rawRamByte(0x40)==(opcode==0x3a?0:0xff)&&a.rawRamByte(0x41)==(opcode==0x3a?0x13:0x11),"word carry/borrow");
        require((a.spc700().psw()&0x82)==0,"word N/Z from final 16-bit value");
    }
    std::cout<<"SPC700 direct-direct and word read/modify/write phases passed\n";return 0;
}catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
