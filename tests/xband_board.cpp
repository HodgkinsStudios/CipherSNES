// Entirely synthetic BIOS and modem transactions, no commercial ROM or firmware.
#include <snes/core/System.hpp>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
namespace fs=std::filesystem;
using namespace snes;
static void require(bool b,const char* why){if(!b)throw std::runtime_error(why);}
int main(){
 const auto dir=fs::temp_directory_path()/('x'+std::string("band-")+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
 try{
  fs::create_directory(dir);const auto path=dir/"synthetic.sfc";
  std::vector<u8> rom(0x100000,0xea);constexpr unsigned h=0xffc0;
  for(unsigned i=0;i<21;i++)rom[h+i]=' ';
  rom[h-16]='6';rom[h-15]='9';rom[h-14]='X';rom[h-13]='B';rom[h-12]='N';rom[h-11]='D';
  rom[h+0x15]=0x31;rom[h+0x16]=2;rom[h+0x17]=10;rom[h+0x18]=6;rom[h+0x19]=1;rom[h+0x1a]=0x33;
  rom[h+0x1c]=0x34;rom[h+0x1d]=0x12;rom[h+0x1e]=0xcb;rom[h+0x1f]=0xed;rom[h+0x3c]=0;rom[h+0x3d]=0x80;
  rom[0x8000]=0x80;rom[0x8001]=0xfe;rom[0x10000]=0x73;
  {std::ofstream f(path,std::ios::binary);f.write(reinterpret_cast<char*>(rom.data()),rom.size());require(bool(f),"fixture write");}
  System s;std::string err;
  require(!s.loadCartridge(path.string(),err,false),"experimental consent required");
  require(s.loadCartridge(path.string(),err,true),err.c_str());
  require(s.cartridge().enhancement()==Cartridge::EnhancementXBand,"header board identity");
  require(s.cpu().pc()==0x8000&&s.bus().read(0xd10000)==0x73&&s.bus().read(0x510000)==0x73,"BIOS decode and reset");
  s.bus().write(0xe01234,0x56);require(s.bus().read(0x601234)==0x56,"SRAM mirror");
  require(s.cartridge().read(0x206123,0x9a)==0x9a,"no generic HiROM SRAM alias");
  require(s.cartridge().read(0xfbc181,0x4c)==0x4c,"odd host address undriven");
  require(s.cartridge().read(0xfbc000,0x12)==0x12,"unknown ASIC undriven");
  require(s.cartridge().read(0xfbc108,0)==2,"absent card");
  require((s.cartridge().read(0xfbc168,0)&4)==4,"GPIO input pull high");
  s.bus().write(0xfbc16a,4);s.bus().write(0xfbc168,0);require((s.bus().read(0xfbc168)&4)==0,"GPIO output latch");
  s.bus().write(0xfbc188,0x40);require(s.bus().read(0xfbc16a)==4,"modem reset does not reset ASIC GPIO");
  require(s.bus().read(0xfbc1bc)==8,"TX empty; no carrier/RX");
  auto w=[&](unsigned r,u8 v){s.cartridge().write(0xfbc180+2*r,v);};
  auto r=[&](unsigned reg){return s.cartridge().read(0xfbc180+2*reg,0);};
  auto transaction=[&](unsigned addr,unsigned data,u16 ctrl,u16 val,bool put){
    if(put){w(data,u8(val));w(data+1,u8(val>>8));}
    w(addr,u8(ctrl));w(addr+1,u8(ctrl>>8));require(r(addr+1)&0x80,"ACC busy");
    s.bus().stepMasterCycles(XBandBoard::AccessClocks-1);require(r(addr+1)&0x80,"ACC stays busy before completion");
    s.bus().stepMasterCycles(1);require(!(r(addr+1)&0x80),"ACC completes");
    if(!put)require((r(data)|(u16(r(data+1))<<8))==val,"RAM readback");
  };
  transaction(0x1c,0x18,0x8207,0x1234,true);transaction(0x1c,0x18,0x8007,0x1234,false);
  transaction(0x1a,0x16,0x8207,0x5678,true);transaction(0x1a,0x16,0x8007,0x5678,false);
  transaction(0x1c,0x18,0x8a07,0xabcd,true);transaction(0x1c,0x18,0x8807,0xabcd,false);
  transaction(0x1c,0x18,0x8007,0x1234,false);
  w(0x1f,1);require(r(0x1f)&1,"NEWC pending");s.bus().stepMasterCycles(XBandBoard::AccessClocks);require(!(r(0x1f)&1),"NEWC completes");
  w(4,0x40);require(r(0x19)==0,"no invented firmware self-test result");
  s.reset();require(s.bus().read(0xe01234)==0x56,"battery retained across reset");
  std::vector<u8> state;require(!s.saveStateToMemory(state,err)&&state.empty(),"incomplete board state rejected");
  require(s.saveBatteryRam(err),"save SRAM");s.unloadCartridge();require(fs::file_size(dir/"synthetic.srm")==65536,"exact battery size");
  require(s.loadCartridge(path.string(),err,true)&&s.bus().read(0xe01234)==0x56,"battery reload");
  s.unloadCartridge();fs::remove_all(dir);std::cout<<"PASS synthetic XBAND decoder, SRAM, modem handshake, open bus, GPIO, reset and state gating\n";return 0;
 }catch(const std::exception& e){fs::remove_all(dir);std::cerr<<e.what()<<'\n';return 1;}
}
