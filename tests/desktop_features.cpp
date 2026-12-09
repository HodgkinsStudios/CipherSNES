// Original synthetic cartridge: state/cheat/desktop helper regression, no game ROMs.
#include <CipherSNES/Core.hpp>
#include "../src/desktop/CheatCodes.hpp"
#include "../src/desktop/DesktopUi.hpp"
#include <filesystem>
#include <chrono>
#include <iostream>
#include <stdexcept>
namespace fs=std::filesystem;
using namespace snesui;
void require(bool ok,const char* message){if(!ok)throw std::runtime_error(message);}
std::vector<uint8_t> rom(){std::vector<uint8_t> b(32768,0xea); // read WRAM and ROM into backdrop color each loop
    const uint8_t code[]={0xa9,0x0f,0x8d,0x00,0x21,0xa9,0,0x8d,0x21,0x21,0xaf,0x00,0x00,0x7e,0x8d,0x22,0x21,0xaf,0x00,0x90,0x00,0x8d,0x22,0x21,0x80,0xea};
    std::copy(std::begin(code),std::end(code),b.begin());b[0x1000]=0;
    std::string t="CipherSNES UI TEST   ";std::copy(t.begin(),t.end(),b.begin()+0x7fc0);b[0x7fd5]=0x20;b[0x7fd6]=0;b[0x7fd7]=5;b[0x7fd8]=0;b[0x7fd9]=1;b[0x7fdc]=b[0x7fdd]=0xff;b[0x7fde]=b[0x7fdf]=0;b[0x7ffc]=0;b[0x7ffd]=0x80;return b;}
void run(snes::Core& c,int n){for(int i=0;i<n;++i){auto old=c.frameCount();c.runFrame(250000,true);require(c.frameCount()>old&&!c.faulted(),"frame failed");c.discardAudio();}}
uint32_t pixel(snes::Core& c){auto v=c.video();require(v.pixels&&v.width>=256&&v.height>=224,"no video");return v.pixels[100*v.width+100]&0xffffff;}
int main(){try{
    auto dir=fs::temp_directory_path()/ ("ciphersnes-desktop-test-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));fs::create_directories(dir);struct Cleanup{fs::path d;~Cleanup(){std::error_code e;fs::remove_all(d,e);}} cleanup{dir};
    auto b=rom();auto path=dir/"original.sfc";require(desktop::writeBinary(path.string(),b),"write ROM");snes::Core c;std::string e;require(c.loadRom(path.string(),dir.string(),e),"load ROM");auto id=c.romSha256();require(id.size()==64,"ROM identity");run(c,3);uint32_t normal=pixel(c);std::vector<uint8_t> state;require(c.snapshot(state,e),"snapshot");auto f=c.frameCount();
    require(c.writeWramCheat(0x7e0000,31),"WRAM cheat");require(!c.writeWramCheat(0x002100,31),"MMIO cheat rejected");run(c,3);auto red=pixel(c);require(red!=normal,"WRAM effect");
    c.setReadPatches({{0x009000,0x7c}});run(c,3);auto patched=pixel(c);require(patched!=red,"read patch effect");c.setReadPatches({});run(c,3);require(pixel(c)==red,"read patch removal");require(c.romSha256()==id,"ROM unchanged");
    require(c.restore(state,e),"restore state");require(c.frameCount()==f,"frame restore");run(c,3);require(pixel(c)==normal,"restore result");auto bad=state;bad[0]^=1;auto before=c.frameCount();require(!c.restore(bad,e)&&c.frameCount()==before,"corrupt state rejected");
    std::vector<uint8_t> tmp;require(c.transientSnapshot(tmp,e),"transient snapshot");before=c.frameCount();run(c,3);require(c.transientRestore(tmp,e)&&c.frameCount()==before,"transient restore");
    // Known code permutation independently checked against expected address bits.
    Cheat code;require(decodeGenie("DDDD-DDDD",code)&&code.address==0&&code.value==0,"zero Genie");require(decodeGenie("FFDD-DDDF",code)&&code.address==0x400&&code.value==0x11,"Genie wiring");for(uint32_t a:{0u,1u,0x008000u,0x123456u,0x7e0000u,0xffffffu})for(unsigned v:{0u,1u,127u,255u}){auto s=encodeGenie(a,v);require(decodeGenie(s,code)&&code.address==a&&code.value==v,"Genie roundtrip");}require(!decodeGenie("ZZZZ-ZZZZ",code),"reject invalid Genie");require(decodePar("7E0123:FF",code)&&code.address==0x7e0123&&code.value==255,"PAR decode");require(!decodePar("002100FF",code),"PAR reject I/O");
    c.setVoiceMask(0);c.setVoiceMask(255);c.setDevice(0,snes::Core::Device::Mouse);c.mouse(0,2,-3,true,false);c.setDevice(0,snes::Core::Device::Joypad);c.setDevice(1,snes::Core::Device::SuperScope);c.lightGun(1,100,100,false,true,false,false);c.setDevice(1,snes::Core::Device::Joypad);run(c,1);
    auto v=c.video();require(desktop::writePng((dir/"synthetic.png").string(),v.pixels,v.width,v.height),"PNG writer");desktop::AviWriter avi;require(avi.open((dir/"synthetic.avi").string(),v.width,v.height,60099,32000,1000,2),"AVI open");avi.addFrame(v.pixels);std::array<int16_t,1066> pcm{};avi.addAudio(pcm.data(),pcm.size());avi.close();auto aviBytes=desktop::readBinary((dir/"synthetic.avi").string());require(aviBytes.size()>v.width*v.height*4&&std::string(aviBytes.begin(),aviBytes.begin()+4)=="RIFF","AVI header");
    std::cout<<"Desktop adapter state, cheat, peripheral and capture regression PASS\n";return 0;
}catch(const std::exception& e){std::cerr<<"FAIL: "<<e.what()<<'\n';return 1;}}
