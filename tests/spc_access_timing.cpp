#include <snes/core/APU.hpp>
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <vector>
using namespace snes;
using K=APU::BusKind;
static void check(bool v,const char* m){if(!v)throw std::runtime_error(m);}
static void init(APU& a,std::initializer_list<u8> code){std::vector<u8> rom(64);std::copy(code.begin(),code.end(),rom.begin());check(a.loadIpl(rom),"test IPL");a.reset();}
static void phase(APU& a,unsigned clocks,K k,u16 addr,unsigned end){auto t=a.busTrace();for(auto& e:t)if(e.kind==k&&e.address==addr){check(e.after==clocks+end,"wrong access clock");return;}throw std::runtime_error("missing bus access");}
static void indexed(std::initializer_list<u8> code,unsigned cycles,unsigned readEnd,unsigned writeEnd){APU a;init(a,code);a.stepCycles(4); // MOV X,#1 and MOV Y,#1
 a.writeSpcMemory(0x40,0x00);a.writeSpcMemory(0x41,0xf4);a.writeSpcMemory(0x42,0);a.writeSpcMemory(0x43,0);a.writeCpuPort(0,0x12);a.writeCpuPort(1,0x34);a.enableBusTrace(true);auto start=a.cycles();a.stepCycles(cycles);check(a.cycles()==start+cycles,"total clocks");phase(a,start,K::Read,0xf5,readEnd);if(writeEnd)phase(a,start,K::Write,0xf5,writeEnd);}
int main(){try{
 // AF must not read T2OUT. A timer value seeded by reset survives the store.
 {APU a;init(a,{0xcd,0xff,0xe8,0x55,0xaf});a.stepCycles(4);a.enableBusTrace(true);auto start=a.cycles();a.stepCycles(4);check(a.readSpcMemory(0xff)==0x0f,"AF erroneously cleared timer output");check(a.spc700().x()==0,"AF X wraps");check(a.cycles()==start+4,"AF total clocks");phase(a,start,K::Write,0xff,4);for(auto&e:a.busTrace())check(!(e.kind==K::Read&&e.address==0xff),"AF destination read");}
 indexed({0xcd,1,0x8d,1,0xf4,0xf4},4,4,0);
 indexed({0xcd,1,0x8d,1,0xf5,0xf4,0},5,5,0);
 indexed({0xcd,1,0x8d,1,0xd4,0xf4},5,4,5);
 indexed({0xcd,1,0x8d,1,0xd6,0xf4,0},6,5,6);
 indexed({0xcd,1,0x8d,1,0xf7,0x41},6,6,0);
 indexed({0xcd,1,0x8d,1,0xd7,0x41},7,6,7);
 // (X),(Y) must read Y first then X, after an internal phase.
 {APU a;init(a,{0xcd,0xf5,0x8d,0xf4,0x19});a.stepCycles(4);a.writeCpuPort(0,0x12);a.writeCpuPort(1,0x34);a.enableBusTrace(true);auto start=a.cycles();a.stepCycles(5);phase(a,start,K::Read,0xf4,3);phase(a,start,K::Read,0xf5,4);phase(a,start,K::Write,0xf5,5);check(a.readCpuPort(1)==0x36,"OR result");}
 // MOVW samples the high byte after the interposed internal cycle.
 {APU a;init(a,{0xba,0xf4});a.writeCpuPort(0,0x12);a.writeCpuPort(1,0x34);a.enableBusTrace(true);a.stepCycles(5);phase(a,0,K::Read,0xf4,3);phase(a,0,K::Read,0xf5,5);check(a.spc700().a()==0x12&&a.spc700().y()==0x34,"MOVW result");}
 std::cout<<"SPC700 indexed access edges, auto-increment store, indirect ALU and word read passed\n";return 0;
}catch(std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
