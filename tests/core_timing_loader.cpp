// CP011: original synthetic fixtures (no external ROM bytes).
#include <snes/core/CPU65816.hpp>
#include <snes/core/CPU65816Bus.hpp>
#include <snes/core/Cartridge.hpp>
#include <snes/core/System.hpp>
#include <array>
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>
namespace fs=std::filesystem;
static void require(bool ok,const char* msg){if(!ok)throw std::runtime_error(msg);}
struct RecordingBus:snes::CPU65816Bus{
    std::array<snes::u8,65536> m{};
    std::vector<unsigned> events;
    snes::u8 read(snes::u32 a) override{events.push_back(a);return m[a&65535];}
    void write(snes::u32 a,snes::u8 v) override{events.push_back(a|0x1000000u);m[a&65535]=v;}
    void idle() override{events.push_back(0x2000000u);}
};
static void testCpu(){
    RecordingBus b;snes::CPU65816 c;c.connectBus(&b);b.m[0xfffc]=0;b.m[0xfffd]=0x80;
    // Native mode, 16-bit index, direct page $4200, stack $4215.
    const snes::u8 prog[]={0x18,0xfb,0xc2,0x10,0xf4,0x00,0x42,0x2b,0xa2,0x15,0x42,0x9a,0xa2,0,0,0xb5,0x16,0x68,0xbe,0x15,0x42};
    std::copy(std::begin(prog),std::end(prog),b.m.begin()+0x8000);b.m[0x4216]=0x5a;b.m[0x4217]=0x12;
    c.reset();for(int i=0;i<8;++i)c.step();
    b.events.clear();require(c.step()==4,"LDA dp,X total cycles");
    require(b.events==std::vector<unsigned>{0x800f,0x8010,0x2000000,0x4216},"LDA dp,X idle before operand");
    b.events.clear();require(c.step()==4,"PLA total cycles");
    require(b.events==std::vector<unsigned>{0x8011,0x2000000,0x2000000,0x4216},"PLA idle before stack read");
    b.events.clear();require(c.step()==6,"LDX abs,Y 16-bit total cycles");
    require(b.events==std::vector<unsigned>{0x8012,0x8013,0x8014,0x2000000,0x4215,0x4216},"LDX abs,Y idle before operand");
}
// A late IRQ/NMI may wake WAI even though the prior instruction poll was
// negative. No opcode after WAI may execute before an eligible interrupt.
static void testWaiWake(){
    RecordingBus b;snes::CPU65816 c;c.connectBus(&b);
    b.m[0xfffc]=0;b.m[0xfffd]=0x80;
    b.m[0xfffe]=0;b.m[0xffff]=0x90;b.m[0xfffa]=0;b.m[0xfffb]=0xa0;
    b.m[0x8000]=0x58; // CLI
    b.m[0x8001]=0xcb; // WAI
    b.m[0x8002]=0xe8; // INX, must not execute before IRQ/NMI
    b.m[0x9000]=0x40; // RTI
    b.m[0xa000]=0x40;
    c.reset();c.setInstructionIrqPollEnabled(true);c.setInstructionNmiPollEnabled(true);
    c.step();c.step();require(c.waiting()&&c.pc()==0x8002,"WAI entered");
    auto instructions=c.instructions();c.step();require(c.waiting()&&c.instructions()==instructions,"WAI idles without fetch");
    c.latchInstructionIrqPoll(false);c.setIrqLine(true);
    c.step();require(c.pc()==0x9000&&c.x()==0&&c.instructions()==instructions,"late IRQ vectors before following opcode");
    require(c.lastInterruptSourcePc()==0x8002,"IRQ stacks post-WAI address");
    c.setIrqLine(false);c.step();require(c.pc()==0x8002,"RTI returns to post-WAI opcode");
    c.step();require(c.x()==1,"post-WAI opcode runs after RTI");
    c.reset();c.step();c.step();c.latchInstructionNmiPoll(false);c.requestNmi();
    c.step();require(c.pc()==0xa000&&c.x()==0,"late NMI vectors before following opcode");
    c.reset();b.m[0x8000]=0x78; // SEI, masked IRQ still releases WAI
    c.step();c.step();c.setIrqLine(true);c.step();
    require(c.pc()==0x8003&&c.x()==1&&!c.waiting(),"masked IRQ wakes without vectoring");
    c.reset();b.m[0x8000]=0x58;c.step();c.step();c.setIrqLine(true);c.requestNmi();
    c.step();require(c.pc()==0xa000,"NMI has priority on simultaneous wake");
}
static void header(std::vector<snes::u8>& r,std::size_t off,snes::u8 mode,snes::u8 type,snes::u16 vector){
    std::fill(r.begin()+off,r.begin()+off+32,0);
    const std::string title="SYNTHETIC ROM HEADER";std::copy(title.begin(),title.end(),r.begin()+off);
    r[off+21]=mode;r[off+22]=type;r[off+23]=6;r[off+25]=1;r[off+28]=0xff;r[off+29]=0xff;
    r[off+60]=vector&255;r[off+61]=vector>>8;
}
static void testLoader(const fs::path& dir){
    auto load=[&](const std::vector<snes::u8>& r,snes::Cartridge& c){const auto p=dir/"test.sfc";{std::ofstream f(p,std::ios::binary);f.write(reinterpret_cast<const char*>(r.data()),r.size());}std::string e;return c.loadFromFile(p.string(),e,(dir/"save").string());};
    std::vector<snes::u8> r(65536,0xff);r[0]=0x78;r[1]=0x80;r[2]=0xfe;
    header(r,0x7fc0,0x20,0,0x8000);r[0x7fdc]=0;r[0x7fdd]=0; // checksum deliberately missing
    header(r,0xffc0,0x21,0xf6,0xffff); // attractive but erased reset vector
    snes::Cartridge c;require(load(r,c),"valid reset beats bogus header");require(c.header().mapping==snes::Cartridge::MappingLoROM&&!c.header().inferredMapping,"valid LoROM header selected");
    std::fill(r.begin()+0x7fc0,r.begin()+0x7fe0,0xff);require(load(r,c),"erased LoROM metadata");require(c.header().inferredMapping&&c.enhancement()==snes::Cartridge::EnhancementNone&&c.sram().empty()&&c.rom()==r,"inferred plain mapping without patching ROM");
    std::fill(r.begin(),r.end(),0);r[0x8000]=0x18;r[0x8001]=0xfb;r[0xfffc]=0;r[0xfffd]=0x80;
    require(load(r,c),"headerless HiROM");require(c.header().mapping==snes::Cartridge::MappingHiROM&&c.header().inferredMapping,"HiROM reset inferred");
    header(r,0xffc0,0x21,0xf6,0x8000);require(!load(r,c),"real unsupported header still rejected");
    // Prototype header has no valid checksum and a short title. The competing
    // header is ordinary data with a plausible vector but an invalid mode.
    r.assign(65536,0xff);r[3]=0x78;r[4]=0x80;r[5]=0xfe;
    header(r,0x7fc0,0x20,0,0x8003);
    std::fill(r.begin()+0x7fc0,r.begin()+0x7fc0+21,' ');
    r[0x7fc0]='P';r[0x7fc1]='R';r[0x7fc2]='O';
    r[0x7fdc]=0;r[0x7fdd]=0;
    header(r,0xffc0,0x53,0,0xff09);r[0xffdc]=0;r[0xffdd]=0;r[0xff09]=0x20;
    require(load(r,c)&&c.header().mapping==snes::Cartridge::MappingLoROM&&c.resetVector()==0x8003&&!c.wasInterleaved()&&c.rom()==r,"credible prototype reset beats accidental header data");
    // A filled metadata area with coherent interrupt vectors is stronger
    // evidence than a misplaced checksum-valid-looking header in program data.
    r.assign(65536,0xff);r[0]=0x78;r[0x1000]=0x40;
    std::fill(r.begin()+0x7fc0,r.begin()+0x7fe0,0);
    for(unsigned v:{0x24u,0x26u,0x28u,0x2au,0x2eu,0x34u,0x3au,0x3eu}){
        r[0x7fc0+v]=0;r[0x7fc1+v]=0x90;
    }
    r[0x7ffc]=0;r[0x7ffd]=0x80;
    header(r,0xffc0,0x21,0,0x8011);r[0x8011]=0xcc;
    require(load(r,c)&&c.header().mapping==snes::Cartridge::MappingLoROM&&c.resetVector()==0x8000&&c.rom()==r,"coherent vectors beat misplaced header");
    // Valid metadata declares a plain battery-RAM board, but the capacity
    // exponent is impossible. Infer the minimum physical SRAM board only.
    r.assign(65536,0xff);r[0]=0x78;r[1]=0x80;r[2]=0xfe;
    header(r,0x7fc0,0x20,2,0x8000);r[0x7fd8]=0x53;
    require(load(r,c)&&c.header().ramSizeCode==0x53&&c.header().inferredRamSize&&c.sram().size()==2048&&c.rom()==r,"plain RAM board with invalid capacity");
    c.write(0x700292,0x5a);require(c.read(0x700292)==0x5a&&c.read(0x700a92)==0x5a,"inferred SRAM writable and physically mirrored");
    r[0x7fd8]=3;require(load(r,c)&&!c.header().inferredRamSize&&c.sram().size()==8192,"valid RAM capacity unchanged");
    r[0x7fd6]=0;r[0x7fd8]=0x53;require(load(r,c)&&!c.header().inferredRamSize&&c.sram().empty(),"ROM-only board cannot infer SRAM");
    r[0x7fd6]=2;r[0x7fdc]=0;r[0x7fdd]=0;require(load(r,c)&&!c.header().inferredRamSize&&c.sram().empty(),"uncertain checksum pair cannot infer SRAM");
    std::fill(r.begin(),r.end(),0xff);require(!load(r,c),"erased cartridge rejected");
    r.assign(8192,0);r[0x1cf3]=0x78;r[0x1ffc]=0xf3;r[0x1ffd]=0xfc;require(load(r,c)&&c.resetVector()==0xfcf3&&c.header().inferredMapping,"short mirrored boot ROM");
}
// CP024: a loaded cartridge must not drive the CPU's write-only MMIO window.
static void testCpuRegisterOpenBus(const fs::path& dir){
    std::vector<snes::u8> rom(65536,0xff); header(rom,0x7fc0,0x20,0,0x8000);
    const snes::u8 prog[]={0x78,0xad,0x0b,0x42,0x4a,0xb0,0xfa,0xea};
    std::copy(std::begin(prog),std::end(prog),rom.begin());
    auto path=dir/"openbus.sfc";{std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<const char*>(rom.data()),rom.size());}
    snes::System s;std::string e;require(s.loadCartridge(path.string(),e,false,(dir/"save").string()),"load synthetic MDR ROM");
    require(s.stepInstruction()&&s.stepInstruction(),"execute LDA MDMAEN");
    require((s.cpu().a()&255)==0x42,"read MDMAEN retains high operand byte on CPU bus");
    require(s.stepInstruction()&&s.stepInstruction()&&s.cpu().pc()==0x8007,"open-bus poll falls through after LSR/BCS");
    for(unsigned bank:{0x00u,0x3fu,0x80u,0xbfu})for(unsigned reg=0x4200;reg<=0x420f;reg++){
        s.bus().write(0x7e0100,0xa6); require(s.bus().read((bank<<16)|reg)==0xa6,"write-only CPU register mirror returns MDR");
    }
    s.bus().write(0x7e0100,0x5a);require(s.bus().read(0x40420b)==0xff,"non-system bank retains cartridge decoding");
    // CP032: PPU1 has a distinct read latch; most write-only ports are undriven.
    s.bus().write(0x211b,0x12);s.bus().write(0x211b,0x00);
    s.bus().write(0x211c,0x00);s.bus().write(0x211c,0x03);
    require(s.bus().read(0x2134)==0x36,"Mode7 multiplication read seed");
    s.bus().write(0x2100,0x8f);
    for(unsigned bank:{0x00u,0x3fu,0x80u,0xbfu})for(unsigned reg=0x2100;reg<=0x2133;reg++){
        const unsigned n=reg&15u;
        const bool ppu1=reg<0x2130&&((n>=4&&n<=6)||(n>=8&&n<=10));
        s.bus().write(0x7e0100,0xa6);
        require(s.bus().read((bank<<16)|reg)==(ppu1?0x36:0xa6),"PPU write-only port selects correct open bus");
    }
    s.bus().write(0x7e0100,0xa6);require(s.bus().read(0x2137)==0xa6,"SLHV is undriven on CPU bus");
    require(s.bus().read(0x2104)==0x36,"SLHV does not update PPU1 read latch");

}
// CP026: actual DSP board windows and independent, non-destructive status.
static void testDspBoardWindows(){
    snes::EnhancementChip chip;std::vector<snes::u8> rom(0x180000),ram(8192);bool dirty=false;snes::u8 v=0;
    auto responds=[&](snes::u32 a){return chip.read(a,rom,ram,v);};
    chip.configure(snes::EnhancementChip::DSP,0x30,5,"SYNTHETIC",rom.size(),ram.size());
    require(!responds(0x208000)&&!responds(0xbfffff)&&!responds(0x206000),"large DSP1 LoROM leaves program ROM and SRAM windows alone");
    require(responds(0x600000)&&responds(0x6f7fff)&&responds(0xe00000)&&!responds(0x608000),"large DSP1 DR/SR mirrors and boundary");
    auto wr=[&](snes::u32 a,snes::u8 d){require(chip.write(a,d,rom,ram,dirty),"DSP register decode");};
    // 0x4000 * 0x4000 >> 15 = 0x2000, low byte first. Status reads/writes
    // must not consume result bytes or corrupt the next command.
    for(auto b:{0,0,0x40,0,0x40})wr(0x600000,b);
    require(responds(0x604000)&&(v&0x80),"DSP ready status");wr(0xe04000,0xff);
    require(responds(0xe00000)&&v==0,"DSP multiplication low byte");
    require(responds(0x604000)&&(v&0x80),"DSP non-destructive status");
    require(responds(0x600000)&&v==0x20,"DSP multiplication high byte");
    chip.configure(snes::EnhancementChip::DSP,0x20,3,"SYNTHETIC",0x100000,0);
    require(responds(0x208000)&&responds(0x308000)&&responds(0xbfffff)&&!responds(0x600000),"small DSP1 legacy mapping preserved");
    chip.configure(snes::EnhancementChip::DSP,0x21,3,"SYNTHETIC",0x100000,0);
    require(responds(0x006000)&&responds(0x9f7fff)&&!responds(0x206000)&&!responds(0xa06000)&&!responds(0x308000)&&!responds(0x1f8000),"HiROM DSP1 DR/SR only in documented windows");
    for(auto b:{0,0,0x40,0,0x40})wr(0x806000,b);
    require(responds(0x007000)&&(v&0x80),"HiROM DSP status ready");wr(0x9f7000,0xff);
    require(responds(0x1f6000)&&v==0,"HiROM DSP data low byte");
    require(responds(0x807fff)&&(v&0x80),"HiROM DSP status preserves data");
    require(responds(0x806000)&&v==0x20,"HiROM DSP data high byte");
    chip.configure(snes::EnhancementChip::DSP,0x20,5,"DUNGEON MASTER",0x80000,32768);
    require(responds(0x208000)&&responds(0xa0c000)&&responds(0x006000),"DSP2 legacy mapping preserved");
}
// HDMA reads all data before any line-counter table access. A discarded
// descriptor read still drives MDR, and $80 decrements to $7f (no repeat).
struct HdmaRecordingBus : snes::Bus {
 std::vector<unsigned> trace,phase;
 unsigned elapsed=0;bool recordPhase=false;
 void timestamp(){if(recordPhase){elapsed+=consumeAccessMasterCycles();phase.push_back(elapsed);}}
 snes::u8 read(snes::u32 a) override {timestamp();trace.push_back(a);return Bus::read(a);}
 void write(snes::u32 a,snes::u8 v) override {timestamp();trace.push_back(a|0x1000000);Bus::write(a,v);}
};
static void testHdmaAdvance(){
 using namespace snes;Memory m;DMA d;HdmaRecordingBus b;b.connect(&m,nullptr,nullptr,nullptr,&d,nullptr,nullptr);
 auto setup=[&](unsigned c,u16 a){unsigned reg=c*16;d.writeRegister(reg,0);d.writeRegister(reg+1,0xff);d.writeRegister(reg+2,a&255);d.writeRegister(reg+3,a>>8);d.writeRegister(reg+4,0x7e);};
 setup(0,0x100);setup(1,0x200);
 m.writeWRAM(0x100,0x80);m.writeWRAM(0x101,0x11);m.writeWRAM(0x102,0x5a);
 m.writeWRAM(0x200,0x83);m.writeWRAM(0x201,0x22);m.writeWRAM(0x202,0x33);m.writeWRAM(0x203,0xa5);
 d.setHdmaEnable(3);b.beginDmaBusOwnership();d.initializeHdma();b.endDmaBusOwnership();
 b.trace.clear();b.beginCpuInstruction();b.recordPhase=true;d.runHdmaScanline();
 require(b.trace==std::vector<unsigned>{0x7e0101,0x10021ff,0x7e0201,0x10021ff,0x7e0102,0x7e0202},"HDMA data pass before all descriptor reads");
 require(d.readRegister(0x0a)==0x7f&&d.readRegister(0x1a)==0x82,"HDMA full eight-bit line-counter decrement");
 require(d.readRegister(8)==2&&d.readRegister(0x18)==2&&b.openBus()==0x33,"discarded HDMA descriptor read drives MDR without advancing table");
 require(b.phase==std::vector<unsigned>{22,26,30,34,38,46},"HDMA samples read midway through eight-clock slot and writes at end");
 require(b.elapsed+b.consumeAccessMasterCycles()==50,"HDMA data/descriptor slot totals unchanged");b.recordPhase=false;
 b.trace.clear();d.runHdmaScanline();
 require(b.trace==std::vector<unsigned>{0x7e0202,0x10021ff,0x7e0102,0x7e0203},"HDMA $80 must not repeat after first line");
 require(d.readRegister(0x0a)==0x7e&&d.readRegister(8)==2&&b.openBus()==0xa5,"HDMA non-repeat still samples descriptor address");
}
int main(){try{
    const auto dir=fs::temp_directory_path()/("ciphersnes_cp011_"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));fs::create_directories(dir);
    struct Cleanup{fs::path dir;~Cleanup(){std::error_code ec;fs::remove_all(dir,ec);}}cleanup{dir};testCpu();testWaiWake();testLoader(dir);testCpuRegisterOpenBus(dir);testDspBoardWindows();testHdmaAdvance();std::cout<<"CPU operand-phase and cartridge detection fixtures passed\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
