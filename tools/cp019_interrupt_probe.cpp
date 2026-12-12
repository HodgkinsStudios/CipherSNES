// Diagnostic-only probe: no frame or ROM dumps.
#include <snes/core/System.hpp>
#include <iostream>
#include <map>
int main(int argc,char**argv){if(argc!=4)return 2;snes::System s;std::string err;if(!s.loadCartridge(argv[1],err,true,argv[3])){std::cerr<<err;return 3;}unsigned frames=std::stoul(argv[2]);for(unsigned i=0;i<frames;i++){if(!s.runFrame(true,1000000))return 4;s.clearPendingAudioSamples();}auto &c=s.cpu();std::map<unsigned,unsigned> colors;for(auto p:s.ppu().frameBuffer())++colors[p&0xffffff];std::cout<<"frames="<<frames<<" stopped="<<c.stopped()<<" pc="<<std::hex<<unsigned(c.pbr())<<':'<<c.pc()<<" colors="<<std::dec<<colors.size();for(auto p:colors)if(colors.size()<5)std::cout<<" rgb="<<std::hex<<p.first<<" n="<<std::dec<<p.second;std::cout<<'\n';return 0;}
