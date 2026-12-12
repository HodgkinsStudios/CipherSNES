// Synthetic regression for reconstructing derived PPU state after restores.
// The CPU executes an inert BRA loop; it never rewrites INIDISP.
#include <snes/core/System.hpp>
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
namespace fs=std::filesystem;
using namespace snes;
static void check(bool ok,const char* message){if(!ok)throw std::runtime_error(message);}
static std::vector<u8> loopRom(size_t size){
 std::vector<u8> rom(size,0xff);rom[0]=0x80;rom[1]=0xfe;
 std::fill_n(rom.begin()+0x7fc0,32,0);
 const std::string title="SYNTHETIC STATE TEST";std::copy(title.begin(),title.end(),rom.begin()+0x7fc0);
 rom[0x7fd5]=0x20;rom[0x7fd7]=5;rom[0x7fd9]=1;rom[0x7fdc]=rom[0x7fdd]=0xff;
 rom[0x7ffc]=0;rom[0x7ffd]=0x80;return rom;
}
static PowerFestBoard::Chips eventChips(){return {loopRom(0x40000),loopRom(0x80000),loopRom(0x80000),loopRom(0x100000)};}
static void frame(System& s){check(s.runFrame(true,250000),"frame execution");s.clearPendingAudioSamples();}
static u32 pixel(const System& s){const auto& p=s.ppu();return p.frameBuffer()[100*p.outputWidth()+100]&0xffffff;}
static void setLevel(System& s,u8 level){s.ppu().writeRegister(0x2100,level);frame(s);frame(s);}
static void test(bool event,const fs::path& dir){
 std::string err;auto path=(dir/"state.sfc").string();
 auto load=[&](System& s){check(event?s.loadPowerFest(eventChips(),err):s.loadCartridge(path,err),"load synthetic cartridge");};
 System source;load(source);
 auto& p=source.ppu();p.writeRegister(0x2121,0);p.writeRegister(0x2122,31);p.writeRegister(0x2122,0);
 setLevel(source,15);check(pixel(source)==0xff0000,"source bright red");
 std::vector<u8> bright,dim,brightTransient,dimTransient;
 check(source.saveStateToMemory(bright,err)&&source.saveTransientStateToMemory(brightTransient,err),"save bright state");
 setLevel(source,3);check(pixel(source)==0x330000,"source dim red");
 check(source.saveStateToMemory(dim,err)&&source.saveTransientStateToMemory(dimTransient,err),"save dim state");
 for(bool transient:{false,true}){
  System target;load(target);auto restore=[&](const std::vector<u8>& bytes){check(transient?target.loadTransientStateFromMemory(bytes,err):target.loadStateFromMemory(bytes,err),"restore state");frame(target);frame(target);};
  restore(transient?brightTransient:bright);check(pixel(target)==0xff0000,"fresh restore of bright state must render red");
  restore(transient?dimTransient:dim);check(pixel(target)==0x330000,"restore dim state must rebuild LUT");
  restore(transient?brightTransient:bright);check(pixel(target)==0xff0000,"restore bright state from dim must rebuild LUT");
 }
}
int main(){try{
 const auto dir=fs::temp_directory_path()/("ciphersnes_state_ppu_"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));fs::create_directories(dir);
 struct Cleanup{fs::path d;~Cleanup(){std::error_code ec;fs::remove_all(d,ec);}} cleanup{dir};
 {auto rom=loopRom(32768);std::ofstream f(dir/"state.sfc",std::ios::binary);f.write(reinterpret_cast<const char*>(rom.data()),rom.size());check(bool(f),"write fixture");}
 test(false,dir);test(true,dir);std::cout<<"Ordinary and PowerFest persistent/transient brightness restore PASS\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
