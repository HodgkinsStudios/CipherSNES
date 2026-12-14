#include <snes/core/CPU65816.hpp>
#include <snes/core/CPU65816Bus.hpp>
#include <array>
#include <vector>
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace snes;
struct TraceBus : CPU65816Bus {
 std::array<u8,65536> ram{}; std::vector<unsigned> trace;
 u8 read(u32 a) override {trace.push_back(a);return ram[a&65535];}
 void write(u32 a,u8 v) override {trace.push_back(a|0x1000000);ram[a&65535]=v;}
 void idle() override {trace.push_back(0x2000000);}
};
static void check(bool v,const char* m){if(!v)throw std::runtime_error(m);}
static void run(bool native,bool nmi){
 TraceBus b;CPU65816 c;c.connectBus(&b);b.ram[0xfffd]=0x80;
 const unsigned vec=nmi?(native?0xffea:0xfffa):(native?0xffee:0xfffe);
 b.ram[vec]=0;b.ram[vec+1]=0x90;b.ram[0x9000]=0x40;
 b.ram[0x8000]=0x18;b.ram[0x8001]=0xfb;b.ram[0x8002]=0x58;b.ram[0x8003]=0xea;
 c.reset();if(native){c.step();c.step();}else{b.ram[0x8000]=0x58;}
 c.step();const unsigned pc=c.pc(),sp=c.s();const u8 p=c.p();b.trace.clear();
 if(nmi)c.requestNmi();else c.setIrqLine(true);
 unsigned cycles=c.step();std::vector<unsigned> expected={pc,0x2000000};
 for(unsigned i=0;i<(native?4u:3u);++i)expected.push_back(0x1000000|(sp-i));
 expected.push_back(vec);expected.push_back(vec+1);
 check(b.trace==expected,"hardware interrupt must read discarded opcode, idle, push, then fetch vector");
 check(cycles==expected.size()&&c.pc()==0x9000,"interrupt entry cycle count/vector");
 check(b.ram[sp-(native?1:0)]==u8(pc>>8)&&b.ram[sp-(native?2:1)]==u8(pc),"interrupt pushed unincremented PC");
 check(b.ram[sp-(native?3:2)]==(native?p:u8((p&~0x10)|0x20)),"interrupt pushed status");
 c.setIrqLine(false);b.trace.clear();cycles=c.step();expected={0x9000,0x2000000,0x2000000};
 for(unsigned i=(native?3u:2u);;--i){expected.push_back(sp-i);if(!i)break;}
 check(b.trace==expected&&cycles==expected.size(),"RTI must idle before stack pulls");
 check(c.pc()==pc&&c.s()==sp&&c.p()==p,"RTI restores PC/stack/status");
}
// The implied instruction's last cycle can read the next program byte
// without incrementing PC, independently of the subsequent entry read.
static void impliedRead(bool nmi,bool masked,bool asserted){
 TraceBus b;CPU65816 c;c.connectBus(&b);b.ram[0xfffd]=0x80;
 b.ram[0x8000]=masked?0x78:0x58;b.ram[0x8001]=0x18;
 c.reset();c.step();c.setInstructionIrqPollEnabled(true);c.setInstructionNmiPollEnabled(true);
 c.latchInstructionIrqPoll(false);c.latchInstructionNmiPoll(false);
 if(asserted){if(nmi)c.requestNmi();else c.setIrqLine(true);}
 b.trace.clear();const unsigned cycles=c.step();
 const bool read=asserted&&(nmi||!masked);
 std::vector<unsigned> expected={0x8001};if(read)expected.push_back(0x8002);
 check(b.trace==expected,"implied final cycle must read next PC only for eligible pending interrupt");
 check(cycles==2&&c.pc()==0x8002,"discarded read does not increment PC or add an instruction cycle");
}
int main(){try{for(bool native:{false,true})for(bool nmi:{false,true})run(native,nmi);for(bool nmi:{false,true})for(bool masked:{false,true})for(bool asserted:{false,true})impliedRead(nmi,masked,asserted);std::cout<<"IRQ/NMI entry and RTI phases passed\n";return 0;}catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
