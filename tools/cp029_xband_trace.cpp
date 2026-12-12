// Read-only I/O trace; no ROM modifications, external connection or video dump.
#include <snes/core/System.hpp>
#include <iostream>
#include <cstring>
#include <map>
int main(int argc,char**argv){
 if(argc!=4)return 2;snes::System s;std::string e;
 if(!s.loadCartridge(argv[1],e,true,argv[3])){std::cerr<<e<<'\n';return 3;}
 std::map<std::pair<std::string,unsigned>,unsigned> counts;
 const_cast<snes::Scheduler&>(s.scheduler()).setTimingCallback([&](const snes::TimingEvent& v){
  if(std::strncmp(v.kind,"XBAND_",6)!=0)return;
  auto& n=counts[{v.kind,v.address}];if(++n<=12)std::cout<<std::dec<<v.masterCycle<<' '<<v.kind<<" PC "<<std::hex<<v.programCounter<<" ADDR "<<v.address<<" VALUE "<<v.value<<'\n';
 });
 for(unsigned i=0;i<std::stoul(argv[2]);++i){if(!s.runFrame(false,1000000))return 4;s.clearPendingAudioSamples();}
 for(const auto& entry:counts)std::cout<<entry.first.first<<' '<<std::hex<<entry.first.second<<" COUNT "<<std::dec<<entry.second<<'\n';
 std::cout<<"FINAL_PC "<<std::hex<<unsigned(s.cpu().pbr())<<':'<<s.cpu().pc()<<" STOP "<<s.cpu().stopped()<<'\n';return 0;
}
