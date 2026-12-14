#include <snes/core/System.hpp>
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
using namespace snes;
namespace fs=std::filesystem;
static void check(bool ok,const char* msg){if(!ok)throw std::runtime_error(msg);}
int main(){try{
 auto dir=fs::temp_directory_path()/ ("ciphersnes_sa1_bus_"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));fs::create_directories(dir);
 struct Cleanup{fs::path p;~Cleanup(){std::error_code e;fs::remove_all(p,e);}} cleanup{dir};
 std::vector<u8> rom(32768,0xff);rom[0]=0x80;rom[1]=0xfe;
 std::fill_n(rom.begin()+0x7fc0,32,0);const std::string title="SYNTHETIC SA1 BUS";std::copy(title.begin(),title.end(),rom.begin()+0x7fc0);
 rom[0x7fd5]=0x23;rom[0x7fd6]=0x35;rom[0x7fd7]=5;rom[0x7fd8]=3;rom[0x7fd9]=1;rom[0x7fdc]=rom[0x7fdd]=0xff;rom[0x7ffc]=0;rom[0x7ffd]=0x80;
 {std::ofstream f(dir/"test.sfc",std::ios::binary);f.write(reinterpret_cast<const char*>(rom.data()),rom.size());check(bool(f),"write fixture");}
 System s;std::string error;check(s.loadCartridge((dir/"test.sfc").string(),error,true,(dir/"save").string()),"load SA1 fixture");check(s.cartridge().enhancement()==Cartridge::EnhancementSA1,"SA1 selected");
 for(unsigned bank:{0u,0x3fu,0x80u,0xbfu}){
  for(unsigned reg:{0x2200u,0x2254u,0x2301u,0x2306u,0x230eu,0x23ffu}){
   for(u8 seed:{u8(0x5a),u8(0xc3)}){
    check(s.cartridge().read((bank<<16)|reg,seed)==seed,"SA1 host-only cartridge reads must preserve MDR");
    s.bus().write(0x7e0100,seed);check(s.bus().read((bank<<16)|reg)==seed,"SA1 host-only bus reads must preserve MDR");
   }
  }
  s.bus().write(0x7e0100,0x5a);check(s.bus().read((bank<<16)|0x2300u)==0,"SFR must still drive the S-CPU data bus");
 }
 check(s.cartridge().read(0x008000,0x5a)==0x80,"SA1 program ROM still drives bus");
 std::cout<<"PASS SA1 host register open bus\n";return 0;
 }catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
