// Synthetic firmware and cartridge only: never a commercial dump.
#include <snes/core/System.hpp>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
namespace fs=std::filesystem;
using namespace snes;
static void require(bool b,const char* why){if(!b)throw std::runtime_error(why);}
static void write(const fs::path& p,const std::vector<u8>& bytes){
    std::ofstream f(p,std::ios::binary);f.write(reinterpret_cast<const char*>(bytes.data()),bytes.size());require(bool(f),"fixture write");
}
static void put(std::vector<u8>& f,unsigned pc,u32 v){for(unsigned i=0;i<3;++i)f[pc*3+i]=u8(v>>(8*i));}
static u32 ld(u16 v,unsigned dst){return 0xc00000|(u32(v)<<6)|dst;}
static u32 jp(unsigned c,unsigned a){return 0x800000|(c<<13)|((a&0x7ff)<<2)|((a>>11)&3);}
int main(){
    const auto dir=fs::temp_directory_path()/("ciphersnes-st010-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    try{
        fs::create_directory(dir); const auto path=dir/"synthetic.sfc"; const auto side=path.string()+".st010.rom";
        std::vector<u8> rom(0x100000,0xea);
        rom[0]=0x80;rom[1]=0xfe; // BRA -2
        const unsigned h=0x7fc0;
        for(unsigned i=0;i<21;++i)rom[h+i]=' ';
        rom[h-1]=1;rom[h+20]=0;rom[h+0x15]=0x30;rom[h+0x16]=0xf6;
        rom[h+0x17]=10;rom[h+0x18]=0;rom[h+0x19]=1;
        rom[h+0x1c]=0x34;rom[h+0x1d]=0x12;rom[h+0x1e]=0xcb;rom[h+0x1f]=0xed;
        rom[h+0x3c]=0;rom[h+0x3d]=0x80;
        rom[0x8000]=0x37;
        write(path,rom);
        System s;std::string error;
        require(!s.loadCartridge(path.string(),error,true)&&error.find("53248")!=std::string::npos,"missing firmware rejected explicitly");
        write(side,{0});require(!s.loadCartridge(path.string(),error,true),"truncated firmware rejected");
        std::vector<u8> firmware(Upd96050::FirmwareSize);
        put(firmware,0,ld(0x1234,6)); // DR request
        put(firmware,1,jp(0xbe,1));  // wait for host
        put(firmware,2,ld(0x7ff,4));put(firmware,3,ld(0xabcd,15));put(firmware,4,jp(0x100,4));
        write(side,firmware);
        require(!s.loadCartridge(path.string(),error,false),"experimental opt-in required");
        require(s.loadCartridge(path.string(),error,true),error.c_str());
        require(s.cartridge().st010()&&s.cartridge().enhancementCapability()==Cartridge::CapabilityExperimentalBootOnly,"board explicitly enabled");
        require(s.cpu().pc()==0x8000&&s.bus().read(0x018000)==0x37,"normal ROM mapping and vector");
        require(s.cartridge().read(0x604000)==0xff&&s.cartridge().read(0x700000)==0xff,"no generic LoROM low mirror or SRAM alias");
        // Reset only the DSP before testing its clock ratio; CPU reset vector reads
        // and timed bus accesses otherwise advance the connected scheduler.
        s.cartridge().reset();
        s.bus().stepMasterCycles(2);
        require(s.cartridge().enhancementOperations()==1,"11 MHz DSP clocked via bus");
        require(s.bus().read(0xe70001)==0x80,"mirrored SR");
        require(s.bus().read(0x603ffe)==0x34&&s.bus().read(0x600001)==0x90,"DR low then DRS");
        require(s.bus().read(0xe00000)==0x12&&s.bus().read(0x600001)==0,"DR high clears request");
        s.bus().stepMasterCycles(20);
        require(s.bus().read(0x680ffe)==0xcd&&s.bus().read(0xef7fff)==0xab,"firmware-written RAM and mirror");
        s.bus().write(0xef6123,0x56);require(s.bus().read(0x680123)==0x56,"CPU RAM aliases");
        s.reset();require(s.cartridge().enhancementOperations()<16&&s.bus().read(0x680123)==0x56,"reset preserves battery RAM and restarts DSP");
        std::vector<u8> state;require(!s.saveStateToMemory(state,error)&&state.empty(),"unsupported state rejected");
        const auto statePath=dir/"existing.state";{std::ofstream f(statePath);f<<"sentinel";}
        require(!s.saveState(statePath.string(),error)&&fs::file_size(statePath)==8,"state rejection preserves existing file");
        require(s.saveBatteryRam(error),"save DSP RAM");
        s.unloadCartridge();require(fs::file_size(dir/"synthetic.srm")==4096,"exact DSP battery file size");
        require(s.loadCartridge(path.string(),error,true)&&s.bus().read(0x680123)==0x56&&s.bus().read(0x680ffe)==0xcd,"battery reload includes DSP and CPU writes");
        // Failed replacement must leave current game and RAM intact.
        write(side,{0});require(!s.loadCartridge(path.string(),error,true)&&s.bus().read(0x680123)==0x56,"transactional failed replacement");
        s.unloadCartridge();fs::remove_all(dir);
        std::cout<<"PASS synthetic ST010 board: firmware gating, mapping, clock, host handshake, reset, battery and state rejection\n";return 0;
    }catch(const std::exception& e){fs::remove_all(dir);std::cerr<<e.what()<<'\n';return 1;}
}
