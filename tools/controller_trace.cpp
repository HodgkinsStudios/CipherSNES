// Text-only controller MMIO trace; no game-specific behavior or video captures.
#include <snes/core/System.hpp>
#include <iostream>
#include <cstring>
int main(int argc,char**argv){if(argc!=4)return 2;snes::System s;std::string e;if(!s.loadCartridge(argv[1],e,true,argv[3])){std::cerr<<e<<'\n';return 3;}
unsigned count=0;const_cast<snes::Scheduler&>(s.scheduler()).setTimingCallback([&](const snes::TimingEvent& v){if(count>=10000)return;if(std::strncmp(v.kind,"MMIO_",5)!=0)return;auto a=v.address&0xffff;if(a!=0x4016 && a!=0x4017 && a!=0x4200 && a!=0x4201 && !(a>=0x4218 && a<=0x421f))return;++count;std::cout<<std::dec<<v.masterCycle<<' '<<v.scanline<<':'<<v.horizontalClock<<' '<<v.kind<<" PC "<<std::hex<<v.programCounter<<" ADDR "<<v.address<<" VALUE "<<v.value<<'\n';});
for(unsigned i=0;i<std::stoul(argv[2]);i++){if(!s.runFrame(false,1000000))return 4;s.clearPendingAudioSamples();}std::cout<<"FINAL_PC "<<std::hex<<unsigned(s.cpu().pbr())<<':'<<s.cpu().pc()<<" EVENTS "<<std::dec<<count<<'\n';return 0;}
