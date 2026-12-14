#include <snes/core/System.hpp>
#include <filesystem>
#include <fstream>
#include <chrono>
#include <vector>
#include <algorithm>
#include <iostream>
#include <stdexcept>
namespace fs=std::filesystem;
using namespace snes;
static void require(bool ok,const char* msg){if(!ok)throw std::runtime_error(msg);}
static void load(System& sys,const fs::path& dir,const std::vector<u8>& code){
    std::vector<u8> rom(65536,0xff);std::copy(code.begin(),code.end(),rom.begin());
    std::fill(rom.begin()+0x7fc0,rom.begin()+0x7fe0,0);const char title[]="SYNTHETIC IRQ MASK";std::copy(title,title+sizeof(title)-1,rom.begin()+0x7fc0);rom[0x7fd5]=0x20;rom[0x7fd7]=6;rom[0x7fdd]=0xff;rom[0x7fdc]=0xff;
    rom[0x7ffc]=0;rom[0x7ffd]=0x80;rom[0x7ffe]=0;rom[0x7fff]=0x90;rom[0x7fee]=0;rom[0x7fef]=0x90;rom[0x1000]=0x40;
    const auto path=dir/"irq.sfc";{std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(rom.data()),rom.size());}std::string e;require(sys.loadCartridge(path.string(),e,false,(dir/"save").string()),"load IRQ fixture");
}
static void assertIRQ(System& s){s.bus().write(0x4209,0);s.bus().write(0x420a,0);s.bus().write(0x4200,0x20);require(s.bus().irqPending(),"VIRQ must be asserted");}
static void step(System& s){require(s.stepInstruction(),"step fixture");}
static void clearMask(const fs::path& dir, std::vector<u8> code, unsigned pre, unsigned target, const char* msg){
    System s;load(s,dir,code);for(unsigned i=0;i<pre;++i)step(s);assertIRQ(s);
    require((s.cpu().p()&CPU65816::IrqDisable)!=0,"masked before instruction");step(s);
    require(s.cpu().pc()==target && !(s.cpu().p()&CPU65816::IrqDisable),"mask actually cleared");require(!s.cpu().latchedInstructionIrqPending(),msg);
    step(s);require(s.cpu().pc()==target+2 && (s.cpu().a()&255)==0x5a,"one subsequent opcode executes");require(s.cpu().latchedInstructionIrqPending(),"next instruction sees unmasked IRQ");step(s);require(s.cpu().pc()==0x9000,"IRQ vectors after next opcode");
}
static void setMask(const fs::path& dir, std::vector<u8> code, unsigned pre, unsigned target){
    System s;load(s,dir,code);for(unsigned i=0;i<pre;++i)step(s);assertIRQ(s);
    require(!(s.cpu().p()&CPU65816::IrqDisable),"unmasked before instruction");step(s);
    require(s.cpu().pc()==target && (s.cpu().p()&CPU65816::IrqDisable),"mask actually set");require(s.cpu().latchedInstructionIrqPending(),"setting I must preserve IRQ already sampled before update");step(s);require(s.cpu().pc()==0x9000,"sampled IRQ vectors despite newly set I");
}
// A native hardware interrupt can stack P directly into NMITIMEN. The
// write is real, but its pre-write IRQ sample is not the interrupt's last cycle.
static void mmioStackEntry(const fs::path& dir){
    System s;load(s,dir,{0x18,0xfb,0xc2,0x10,0xa2,0x03,0x42,0x9a,0x58,0xea,0xea});
    for(unsigned i=0;i<6;++i)step(s);
    require(s.cpu().s()==0x4203 && !(s.cpu().p()&CPU65816::IrqDisable),"native IRQ stack setup");
    assertIRQ(s);step(s);
    require(s.cpu().latchedInstructionIrqPending(),"IRQ sampled before entry");
    step(s);
    require(s.cpu().pc()==0x9000 && s.cpu().s()==0x41ff,"one native hardware entry");
    require((s.bus().nmitimen()&0x30)==0x20,"stacked P really wrote NMITIMEN");
    require((s.cpu().p()&CPU65816::IrqDisable)!=0,"entry sets I");
    require(!s.cpu().latchedInstructionIrqPending(),"MMIO stack write must not re-admit the IRQ during vector fetch");
    auto instructions=s.cpu().instructions();step(s);
    require(s.cpu().instructions()==instructions+1,"first handler opcode executes rather than a second IRQ entry");
}
// An IRQ first asserted during the operand bus slot must not be admitted
// at that instruction boundary; the following opcode performs its own poll.
static void lateBusIrq(const fs::path& dir){
    bool observed=false;
    for(unsigned start=370;start<=430;start+=2){
        System s;load(s,dir,{0x58,0xa9,0x5a,0xea,0xea});step(s);
        s.bus().write(0x4207,100);s.bus().write(0x4208,0);s.bus().write(0x4200,0x10);
        if(s.ppu().masterClock()>int(start))continue;
        s.bus().clockInternalMasterCycles(start-s.ppu().masterClock());
        if(s.bus().irqPending())continue;
        step(s);
        if(!s.bus().irqPending())continue;
        // In this interval the line can rise in either fetch. At the latest
        // onset (first start position producing a rise), it is in the last.
        require(s.cpu().pc()==0x8003 && (s.cpu().a()&255)==0x5a,"immediate read completes");
        require(!s.cpu().latchedInstructionIrqPending(),"late final-slot IRQ must wait for next poll");
        step(s);require(s.cpu().pc()==0x8004 && s.cpu().latchedInstructionIrqPending(),"next opcode samples asserted IRQ");
        step(s);require(s.cpu().pc()==0x9000,"late IRQ vectors after next opcode");
        observed=true;break;
    }
    require(observed,"fixture observes a late HIRQ assertion");
}
int main(){try{
    auto dir=fs::temp_directory_path()/("ciphersnes_irq_mask_"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));fs::create_directories(dir);struct Cleanup{fs::path p;~Cleanup(){std::error_code ec;fs::remove_all(p,ec);}}cleanup{dir};
    clearMask(dir,{0xc2,4,0xa9,0x5a,0xea},0,0x8002,"REP must poll old masked I");
    clearMask(dir,{0x58,0xa9,0x5a,0xea},0,0x8001,"CLI must poll old masked I");
    clearMask(dir,{0xa9,0x30,0x48,0x28,0xa9,0x5a,0xea},2,0x8004,"PLP must poll old masked I");
    setMask(dir,{0x58,0x78,0xea},1,0x8002);
    setMask(dir,{0x58,0xe2,4,0xea},1,0x8003);
    setMask(dir,{0xa9,0x34,0x48,0x58,0x28,0xea},3,0x8005);
    mmioStackEntry(dir);
    lateBusIrq(dir);
    std::cout<<"IRQ mask final-cycle polling passed\n";return 0;
}catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
