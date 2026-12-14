#include <snes/core/CPU65816.hpp>
#include <snes/core/CPU65816Bus.hpp>
#include <array>
#include <vector>
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace snes;
struct TestBus : CPU65816Bus {
    std::array<u8,65536> ram{}; std::vector<unsigned> trace;
    u8 read(u32 a) override { trace.push_back(a); return ram[a&65535]; }
    void write(u32 a,u8 v) override { trace.push_back(a|0x1000000); ram[a&65535]=v; }
    void idle() override { trace.push_back(0x2000000); }
};
static void check(bool ok,const char* msg){if(!ok)throw std::runtime_error(msg);}
int main(){try{
    TestBus b; CPU65816 c; c.connectBus(&b); b.ram[0xfffd]=0x80;
    // Native mode, 16-bit X/Y, M=8, X=1, Y=2, S=$01ff.
    const u8 prog[]={0x18,0xfb,0xc2,0x10,0xa2,1,0,0xa0,2,0,0xa9,0x5a,
        0x9d,0xff,0x20,0x99,0xfe,0x20,0x91,0x10,0xa3,0x10,0xb3,0x20,
        0xee,0x00,0x30,0xc2,0x20,0xee,0x00,0x30,0x0c,0x00,0x30,
        0xfe,0xff,0x2f};
    std::copy(std::begin(prog),std::end(prog),b.ram.begin()+0x8000);
    b.ram[0x10]=0xfe;b.ram[0x11]=0x20; b.ram[0x120]=0xfe;b.ram[0x121]=0x20;
    c.reset(); for(int i=0;i<6;++i)c.step();
    // Reset stack is $01ff. Stack-indirect pointer is seeded below.
    auto run=[&](unsigned cycles,std::vector<unsigned> expect,const char* msg){b.trace.clear();unsigned n=c.step();check(n==cycles&&b.trace==expect,msg);};
    run(5,{0x800c,0x800d,0x800e,0x2000000,0x1002100},"STA abs,X with X16 must have exactly one index idle");
    run(5,{0x800f,0x8010,0x8011,0x2000000,0x1002100},"STA abs,Y with Y16 must have exactly one index idle");
    run(6,{0x8012,0x8013,0x10,0x11,0x2000000,0x1002100},"STA (dp),Y with Y16 must have exactly one index idle");
    unsigned sp=c.s(); unsigned ptr=(sp+0x20)&65535; b.ram[ptr]=0xfe;b.ram[(ptr+1)&65535]=0x20;
    run(4,{0x8014,0x8015,0x2000000,(sp+0x10)&65535},"stack-relative read idle before operand");
    run(7,{0x8016,0x8017,0x2000000,ptr,(ptr+1)&65535,0x2000000,0x2100},"stack-indirect,Y pointer and index phases");
    run(6,{0x8018,0x8019,0x801a,0x3000,0x2000000,0x1003000},"INC abs 8-bit internal cycle before write");
    c.step();
    run(8,{0x801d,0x801e,0x801f,0x3000,0x3001,0x2000000,0x1003001,0x1003000},"INC abs 16-bit high-byte-first write and 8 cycles");
    run(8,{0x8020,0x8021,0x8022,0x3000,0x3001,0x2000000,0x1003001,0x1003000},"TSB abs 16-bit high-byte-first write");
    run(9,{0x8023,0x8024,0x8025,0x2000000,0x3000,0x3001,0x2000000,0x1003001,0x1003000},"INC abs,X 16-bit index and RMW phases");
    std::cout<<"CPU memory phases passed\n";return 0;
}catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
