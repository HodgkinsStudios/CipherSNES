#include <snes/core/APU.hpp>
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <vector>
using namespace snes;
using K=APU::BusKind;
static void require(bool ok,const char* msg){if(!ok)throw std::runtime_error(msg);}
static void init(APU& a,std::initializer_list<u8> code){std::vector<u8> rom(64);std::copy(code.begin(),code.end(),rom.begin());require(a.loadIpl(rom),"IPL");a.reset();a.enableBusTrace(true);}
static unsigned count(APU& a,K k,u16 addr){unsigned n=0;for(const auto& e:a.busTrace())if(e.kind==k&&e.address==addr)++n;return n;}
static void edge(APU& a,K k,u16 addr,u64 end){for(const auto& e:a.busTrace())if(e.kind==k&&e.address==addr&&e.after==end)return;throw std::runtime_error("missing expected access edge");}
int main(){try{
 // NOT1 uses the original timer output, not a second (cleared) read.
 {APU a;init(a,{0xea,0xff,0x00});a.stepCycles(5);require(count(a,K::Read,0xff)==1,"NOT1 duplicated timer read");edge(a,K::Write,0xff,5);for(auto&e:a.busTrace())if(e.kind==K::Write&&e.address==0xff)require(e.value==0x0e,"NOT1 wrong sampled value");require(a.cycles()==5,"NOT1 clocks");}
 {APU a;init(a,{0xca,0xff,0x00});a.stepCycles(6);require(count(a,K::Read,0xff)==1,"MOV1 duplicated read");edge(a,K::Write,0xff,6);for(auto&e:a.busTrace())if(e.kind==K::Write&&e.address==0xff)require(e.value==0x0e,"MOV1 wrong sampled value");}
 for(u8 op:{u8(0x4a),u8(0x6a)}){APU a;init(a,{op,0x20,0});a.stepCycles(4);require(a.cycles()==4,"AND1 cycle count");}
 for(u8 op:{u8(0x0e),u8(0x4e)}){APU a;init(a,{op,0xff,0});a.stepCycles(6);require(count(a,K::Read,0xff)==2,"TSET/TCLR missing second read");edge(a,K::Read,0xff,5);edge(a,K::Write,0xff,6);}
 {APU a;init(a,{0x03,0x20,0x01});a.stepCycles(5);edge(a,K::Operand,0xffc2,5);require(a.spc700().pc()==0xffc3,"BBS not taken");}
 {APU a;init(a,{0x2e,0x20,0x01});a.stepCycles(5);edge(a,K::Operand,0xffc2,5);}
 {APU a;init(a,{0x3f,0xd0,0xff});a.stepCycles(8);edge(a,K::Write,0x1ef,5);edge(a,K::Write,0x1ee,6);require(a.spc700().pc()==0xffd0,"CALL target");}
 {APU a;init(a,{0x2d,0xae});a.stepCycles(4);edge(a,K::Read,0xffc1,2);edge(a,K::Write,0x1ef,3);a.stepCycles(4);edge(a,K::Read,0x1ef,8);}
 {APU a;init(a,{0xf7,0x40});a.writeSpcMemory(0x40,0xf4);a.writeSpcMemory(0x41,0);a.stepCycles(6);edge(a,K::Read,0x40,4);edge(a,K::Read,0x41,5);edge(a,K::Read,0xf4,6);}
 std::cout<<"SPC700 bit, branch, stack and pointer access phases passed\n";return 0;
}catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
