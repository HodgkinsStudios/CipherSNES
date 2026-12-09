// CP011: original synthetic fixtures (no external ROM bytes).
#include <snes/core/CPU65816.hpp>
#include <snes/core/CPU65816Bus.hpp>
#include <snes/core/Cartridge.hpp>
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
    std::fill(r.begin(),r.end(),0xff);require(!load(r,c),"erased cartridge rejected");
    r.assign(8192,0);r[0x1cf3]=0x78;r[0x1ffc]=0xf3;r[0x1ffd]=0xfc;require(load(r,c)&&c.resetVector()==0xfcf3&&c.header().inferredMapping,"short mirrored boot ROM");
}
int main(){try{
    const auto dir=fs::temp_directory_path()/("ciphersnes_cp011_"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));fs::create_directories(dir);
    struct Cleanup{fs::path dir;~Cleanup(){std::error_code ec;fs::remove_all(dir,ec);}}cleanup{dir};testCpu();testLoader(dir);std::cout<<"CPU operand-phase and cartridge detection fixtures passed\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
