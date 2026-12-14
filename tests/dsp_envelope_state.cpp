// Synthetic ordinary and assembled PowerFest DSP state round-trip; optional
// write-legacy / read-legacy modes permit cross-build migration verification.
#include <snes/core/System.hpp>
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
namespace fs=std::filesystem;
using namespace snes;
static void check(bool ok,const char* msg){if(!ok)throw std::runtime_error(msg);}
static std::vector<u8> rom(size_t size){
 std::vector<u8> r(size,0xff);r[0]=0x80;r[1]=0xfe;std::fill_n(r.begin()+0x7fc0,32,0);
 const std::string title="SYNTH DSP STATE";std::copy(title.begin(),title.end(),r.begin()+0x7fc0);r[0x7fd5]=0x20;r[0x7fd7]=5;r[0x7fd9]=1;r[0x7fdc]=r[0x7fdd]=0xff;r[0x7ffc]=0;r[0x7ffd]=0x80;return r;
}
static void load(System& s,bool event,const fs::path& dir){std::string e;check(event?s.loadPowerFest({rom(0x40000),rom(0x80000),rom(0x80000),rom(0x100000)},e):s.loadCartridge((dir/"fixture.sfc").string(),e,false,(dir/"save").string()),"load synthetic fixture");}
static void prepare(System& s){auto& d=s.apu().dsp();d.reset();d.writeRegister(0x6c,0x20);d.writeRegister(0x07,0x5f);d.writeRegister(0x4c,1);d.stepSample();d.stepSample();d.writeRegister(0x07,0xfe);d.stepSample();check(d.voice(0).envelope==1520,"prepare rate phase");}
static void advance(System& s,int expected){auto& d=s.apu().dsp();d.stepSample();check(d.voice(0).envelope==expected,"restored bent gain candidate mismatch");}
int main(int argc,char** argv){try{
 const std::string mode=argc==3?argv[1]:"roundtrip";check(argc==1||(argc==3&&(mode=="write-legacy"||mode=="read-legacy")),"usage: [write-legacy|read-legacy directory]");
 const auto dir=mode=="roundtrip"?fs::temp_directory_path()/("ciphersnes_dsp_state_"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count())):fs::path(argv[2]);fs::create_directories(dir);
 struct Cleanup{fs::path p;bool enabled;~Cleanup(){if(enabled){std::error_code e;fs::remove_all(p,e);}}} cleanup{dir,mode=="roundtrip"};
 {auto r=rom(32768);std::ofstream f(dir/"fixture.sfc",std::ios::binary);f.write(reinterpret_cast<const char*>(r.data()),r.size());check(bool(f),"write fixture");}
 for(bool event:{false,true}){
  std::string err;System s;load(s,event,dir);const auto state=dir/(event?"v25.state":"v24.state");
  if(mode=="write-legacy"){prepare(s);check(s.saveState(state.string(),err),"save legacy state");continue;}
  if(mode=="read-legacy"){check(s.loadState(state.string(),err),"load legacy state");advance(s,1552);continue;}
  prepare(s);const auto envx=s.apu().dsp().readRegister(8);const auto outx=s.apu().dsp().readRegister(9);std::vector<u8> regular,transient;check(s.saveStateToMemory(regular,err)&&s.saveTransientStateToMemory(transient,err),"save both state kinds");advance(s,1528);
  for(bool t:{false,true}){System target;load(target,event,dir);check(t?target.loadTransientStateFromMemory(transient,err):target.loadStateFromMemory(regular,err),"restore candidate state");check(target.apu().dsp().readRegister(8)==envx&&target.apu().dsp().readRegister(9)==outx,"restore published DSP register latches");advance(target,1528);}
 }
 std::cout<<"PASS DSP envelope state "<<mode<<" (v24 and v25)\n";return 0;
 }catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
