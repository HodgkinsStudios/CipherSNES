// Synthetic MX15001 board fixtures. No game or firmware data is embedded.
#include <snes/core/System.hpp>
#include <CipherSNES/Core.hpp>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <limits>
namespace fs=std::filesystem;
using Board=snes::PowerFestBoard;
using Port=Board::Port;
static void require(bool value,const char* message){if(!value)throw std::runtime_error(message);}
static Board::Chips fixture(){
    Board::Chips chips;
    const std::array<unsigned,4> counts{{8,16,16,32}};
    for(unsigned i=0;i<4;++i){
        chips[i].resize(counts[i]*0x8000);
        for(unsigned j=0;j<counts[i];++j)
            std::fill_n(chips[i].begin()+j*0x8000,0x8000,snes::u8(i*0x40+j));
    }
    chips[0][0]=0x80; chips[0][1]=0xfe; // original BRA -2 loop
    chips[0][0x7ffc]=0;chips[0][0x7ffd]=0x80;
    return chips;
}
static void testBoard(){
    Board b;require(b.decode(0x106000)==Port::Unmapped,"unloaded board does not decode");
    require(b.load(fixture(),3),"load four chips");
    require(b.selected()==0&&b.read(0x106000)==0&&b.secondsRemaining()==0,"initial board status");
    require(b.read(0x008002)==0&&b.read(0x018002)==1&&b.read(0x208002)==0,"scoring LoROM paging and fixed menu");
    require(b.decode(0x006000)==Port::DspData&&b.decode(0x8f7fff)==Port::DspStatus,"DSP data and status aliases");
    require(b.decode(0x206001)==Port::Unmapped&&b.decode(0x106001)==Port::Unmapped,"control register address boundary");
    require(b.decode(0x406000)==Port::Unmapped&&b.decode(0x7e8000)==Port::Unmapped,"reserved banks not mapped");
    b.write(0x306412,0x5a);require(b.read(0xbf6412)==0x5a&&b.read(0x3f6412)==0x5a,"shared 8 KiB RAM mirrors");
    b.write(0x206000,9);
    require(b.selected()==1&&b.secondsRemaining()==180&&b.read(0x008002)==0x40,"Lost Levels selected and timer started");
    require(b.read(0x018002)==0x41&&b.read(0x108002)==0x40&&b.read(0x208002)==0,"selected LoROM paging and scoring window");
    b.write(0x206000,0x0c);
    require(b.selected()==2&&b.read(0x008002)==0x81&&b.read(0x018002)==0x83&&b.read(0xc00002)==0x80&&b.read(0xc08002)==0x81,"Kart HiROM paging");
    b.write(0x206000,0x0a);
    require(b.selected()==3&&b.read(0x008002)==0xc0&&b.read(0x1f8002)==0xdf&&b.read(0x208002)==0,"baseball LoROM paging");
    require(b.read(0x306412)==0x5a&&b.secondsRemaining()==180,"RAM and timer survive game selection");
    b.write(0x206000,0xff);require(b.selected()==3,"unknown command does not select a chip");
    b.step(unsigned(Board::ClockHz));require(b.secondsRemaining()==179&&b.read(0x106000)==0,"clock advancement");
    // 179 remaining seconds fit in an unsigned master-clock delta.
    b.step(unsigned(179*Board::ClockHz-1));require(b.read(0x106000)==0&&b.secondsRemaining()==1,"timer not early");
    b.step(1);require(b.read(0x106000)==2&&b.secondsRemaining()==0,"timer timeout bit");
    b.write(0x206000,0);require(b.selected()==0&&b.read(0x106000)==2,"return to scoring preserves expired status");
    b.reset();require(b.selected()==0&&b.secondsRemaining()==0&&b.read(0x106000)==0&&b.read(0x306412)==0x5a,"reset resets mapper/timer, not shared RAM");
    auto bad=fixture();bad[3].pop_back();require(!b.load(std::move(bad)),"reject missing bytes");
    require(b.selected()==0&&b.read(0x306412)==0x5a,"failed board load preserves state");
}
static void write(const fs::path& p,const std::vector<snes::u8>& bytes){
    std::ofstream f(p,std::ios::binary);f.write(reinterpret_cast<const char*>(bytes.data()),bytes.size());require(bool(f),"fixture write");
}
static void testLoader(const fs::path& dir){
    const auto chips=fixture();
    const std::array<std::string,4> names{{"menu chip.sfc","lost chip.sfc","kart chip.sfc","baseball chip.sfc"}};
    for(unsigned i=0;i<4;++i)write(dir/names[i],chips[i]);
    const auto path=dir/"event.pf94";
    {std::ofstream f(path);f<<"CIPHERSNES_POWERFEST94_V1\n";for(auto& n:names)f<<n<<'\n';}
    snes::System s;std::string err;
    require(!s.loadCartridge(path.string(),err,false),"event is explicitly experimental");
    require(s.loadCartridge(path.string(),err,true),"manifest load through ordinary API");
    require(s.cartridge().enhancement()==snes::Cartridge::EnhancementPowerFest&&s.cpu().pc()==0x8000,"event configuration and reset vector");
    std::vector<snes::u8> expected;for(auto& chip:chips)expected.insert(expected.end(),chip.begin(),chip.end());
    require(s.cartridge().rom()==expected,"identity includes all four chip images");
    require(s.runFrame(true,250000),"execute original synthetic program");
    s.bus().write(0x306000,0x79);require(s.bus().read(0xb06000)==0x79,"board RAM through live CPU bus");
    for(auto v:{0,0,0x40,0,0x40})s.bus().write(0x006000,v);
    require(s.bus().read(0x007000)==0x80&&s.bus().read(0x006000)==0&&s.bus().read(0x007000)==0x80&&s.bus().read(0x006000)==0x20,"DSP math through event-specific ports");
    const auto bad=dir/"bad.pf94";{std::ofstream f(bad);f<<"CIPHERSNES_POWERFEST94_V1\nmenu chip.sfc\n";}
    require(!s.loadCartridge(bad.string(),err,true)&&s.cartridge().powerFestBoard()!=nullptr&&s.bus().read(0x306000)==0x79,"incomplete manifest must preserve live cartridge");
    // Capture active timer, shared RAM and partially consumed DSP result.
    s.bus().write(0x206000,9);s.bus().write(0x206000,0x0c);
    s.bus().stepMasterCycles(1234);
    for(auto v:{0,0,0x40,0,0x40})s.bus().write(0x006000,v);
    require(s.bus().read(0x006000)==0,"DSP low byte before snapshot");
    std::vector<snes::u8> state;
    require(s.saveStateToMemory(state,err)&&state.size()>8192&&state[8]==25,"event-only v25 snapshot");
    const auto savedSeconds=s.cartridge().powerFestBoard()->secondsRemaining();
    const auto savedPc=s.cpu().pc();
    auto disk=dir/"state.bin";require(s.saveState(disk.string(),err),"disk state save");
    s.bus().write(0x206000,0x0a);s.bus().write(0x306000,0x11);
    s.bus().stepMasterCycles(unsigned(Board::ClockHz));
    require(s.loadStateFromMemory(state,err),err.c_str());
    require(s.cartridge().powerFestBoard()->selected()==2&&s.cartridge().powerFestBoard()->secondsRemaining()==savedSeconds&&s.cpu().pc()==savedPc,"restore selected chip and time");
    require(s.bus().read(0x306000)==0x79&&s.bus().read(0x006000)==0x20,"restore shared RAM and DSP high byte");
    require(s.loadState(disk.string(),err)&&s.cartridge().powerFestBoard()->selected()==2,"disk restore");
    // Equal replay from memory and disk after deterministic bus activity.
    auto advance=[&](){s.bus().stepMasterCycles(10000);s.bus().write(0x306012,0xa7);s.bus().write(0x206000,0x0a);return s.cartridge().powerFestBoard()->secondsRemaining();};
    unsigned first=advance();std::vector<snes::u8> afterA,afterB;
    require(s.saveStateToMemory(afterA,err),"post-step snapshot");
    require(s.loadStateFromMemory(state,err)&&advance()==first&&s.saveStateToMemory(afterB,err)&&afterA==afterB,"byte-identical deterministic replay");
    auto corrupt=state;corrupt[25]^=1;require(!s.loadStateFromMemory(corrupt,err)&&s.cartridge().powerFestBoard()->selected()==3,"corrupt CRC rejected before mutation");
    // A different baseball chip must reject the entire tournament snapshot.
    snes::System other;auto different=chips;different[3][3]^=1;
    require(other.loadPowerFest(std::move(different),err)&&!other.loadStateFromMemory(state,err)&&other.cartridge().powerFestBoard()->selected()==0,"identity covers all four chips");
    // Preserve precise expired timer status, not just rounded seconds.
    require(s.loadStateFromMemory(state,err),"reload active state");
    for(unsigned i=0;i<3;++i)s.cartridge().step(unsigned(120*Board::ClockHz));
    require(s.cartridge().powerFestBoard()->secondsRemaining()==0&&s.cartridge().read(0x106000)==2,"natural expiry after restoration");
    std::vector<snes::u8> expired;require(s.saveStateToMemory(expired,err),"expired state");
    s.reset();require(s.loadStateFromMemory(expired,err)&&s.cartridge().read(0x106000)==2&&s.cartridge().powerFestBoard()->secondsRemaining()==0,"expired status restored");
    s.reset();require(s.bus().read(0x306000)==0x79,"console reset retains event RAM");
    s.unloadCartridge();require(!s.cartridge().powerFestBoard(),"unload clears experimental board");
    snes::Core core;
    require(core.loadRom(path.string(),(dir/"saves").string(),err),"public desktop core loads manifest");
    require(core.runFrame(250000)>0&&core.loaded()&&!core.faulted(),"public desktop core runs event frame");
    require(core.snapshot(state,err)&&!state.empty(),"desktop persistent snapshot");
    require(core.runFrame(250000)>0&&core.restore(state,err),"desktop persistent restore");
    std::vector<snes::u8> transient;require(core.transientSnapshot(transient,err),"rewind-style transient snapshot");
    require(core.runFrame(250000)>0&&core.transientRestore(transient,err),"rewind-style transient restore");
}
int main(){try{
    auto dir=fs::temp_directory_path()/ ("ciphersnes_event_"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    fs::create_directories(dir);struct Cleanup{fs::path p;~Cleanup(){std::error_code e;fs::remove_all(p,e);}}cleanup{dir};
    testBoard();testLoader(dir);std::cout<<"PowerFest board and explicit manifest fixtures passed\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
