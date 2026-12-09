// Original synthetic HG51B169 programs, independent of commercial ROMs.
#include "snes/core/EnhancementChip.hpp"
#include <iostream>
#include <stdexcept>
using namespace snes;
int main(){try{
    EnhancementChip chip;std::vector<u8> rom(65536),sram;bool dirty=false;
    chip.configure(EnhancementChip::CX4,0x20,0xf3,"SYNTHETIC",rom.size(),0);
    auto require=[](bool x,const char* e){if(!x)throw std::runtime_error(e);};
    auto wr=[&](u32 a,u8 v){require(chip.write(a,v,rom,sram,dirty),"write decode");};
    auto rd=[&](u32 a){u8 v=0;require(chip.read(a,rom,sram,v),"read decode");return v;};
    auto reg=[&](unsigned i){const u32 a=0x7f80+i*3;return u32(rd(a))|(u32(rd(a+1))<<8)|(u32(rd(a+2))<<16);};
    auto program=[&](unsigned off,std::initializer_list<u16> words){for(auto w:words){rom[off++]=u8(w);rom[off++]=u8(w>>8);}};
    // Arbitrary nonzero program base & page; signed multiply and 48-bit result.
    program(0x240,{0x6455,0x8401,0xe060,0x6051,0x9860,0x0000,0x6002,0xe061,0x6001,0xe062,0xfc00});
    wr(0x7f49,0x40);wr(0x7f4a,0x80);wr(0x7f4b,0);wr(0x7f4d,1);wr(0x7f4e,0);wr(0x7f4f,0);
    require(reg(0)==86&&reg(1)==0xffffaa&&reg(2)==0xffffff,"signed multiplication");require(rd(0x7f5e)==0,"STOP clears busy");
    // Call / return, immediate data ROM address and indirect data RAM writes.
    program(0x40,{0x6400,0x2808,0xe063,0x7402,0x6008,0xe064,0xfc00,0x0000,0x8407,0x3c00});
    wr(0x7f4d,0);wr(0x7f4f,0);require(reg(3)==7&&reg(4)==0x400000,"call and reciprocal table");
    program(0x60,{0x6056,0xe00c,0x6403,0xea00,0x6050,0xe00c,0x6403,0x6a00,0x600c,0xe065,0xfc00});
    wr(0x7f4f,0x10);require(rd(0x6003)==0x80&&rd(0x7003)==0x80,"RAM alias and byte write");require(reg(5)==0x800000,"RAM read buffer");
    // DMA follows the programmed source, count and destination rather than entry IDs.
    rom[0x400]=0x11;rom[0x401]=0x22;rom[0x402]=0x33;
    wr(0x7f40,0);wr(0x7f41,0x84);wr(0x7f42,0);wr(0x7f43,3);wr(0x7f44,0);wr(0x7f45,0x10);wr(0x7f46,0x70);wr(0x7f47,0);
    require(rd(0x6010)==0x11&&rd(0x6011)==0x22&&rd(0x6012)==0x33,"ROM-to-RAM DMA");
    program(0xa0,{0x0400});wr(0x7f4f,0x30);require(rd(0x7f5e)&0x40,"unsupported opcode must not report success");
    std::cout<<"CX4 synthetic program, constants, arithmetic, call, data ROM, RAM, DMA, STOP and fault fixtures passed\n";
    return 0;
}catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
