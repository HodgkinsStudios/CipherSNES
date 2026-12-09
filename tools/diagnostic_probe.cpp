// Baseline-only instrumentation; no emulation changes.
#include <snes/core/System.hpp>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <stdexcept>
int main(int argc,char**argv){
 if(argc!=4 && argc!=5){std::cerr<<"usage: probe ROM frames output-prefix [reset-after-stp]\n";return 2;}
 try {
 snes::System s; std::string err; auto n=std::stoul(argv[2]); std::string prefix=argv[3];
 if(!s.loadCartridge(argv[1],err,true,prefix+".save")){std::cout<<"LOAD_ERROR "<<err<<'\n';return 3;}
 unsigned done=0;
 for(;done<n;){if(!s.runFrame(true,1000000u))break; ++done; s.clearPendingAudioSamples();}
 if(argc==5){if(std::string(argv[4])!="reset-after-stp" || !s.cpu().stopped()){std::cerr<<"Reset precondition not met\n";return 6;} std::cout<<"PRE_RESET_STOPPED 1 "; s.reset(); for(unsigned i=0;i<n;++i){if(!s.runFrame(true,1000000u))return 7;s.clearPendingAudioSamples();}}
 auto &p=s.ppu(); auto &v=p.frameBuffer();
 std::ofstream img(prefix+".ppm",std::ios::binary);
 const unsigned width=p.outputWidth(), height=p.outputHeight();
 img<<"P6\n"<<width<<" "<<height<<"\n255\n";
 for(unsigned y=0;y<height;++y)for(unsigned x=0;x<width;++x){auto pix=v.at(y*width+x);char rgb[3]={char(pix>>16),char(pix>>8),char(pix)};img.write(rgb,3);}
 auto &ram=s.memory().wram(); std::ofstream dump(prefix+".wram",std::ios::binary);dump.write(reinterpret_cast<const char*>(ram.data()),ram.size());
 auto &vram=p.vram(); std::ofstream vd(prefix+".vram",std::ios::binary);vd.write(reinterpret_cast<const char*>(vram.data()),vram.size());
 std::cout<<"FRAMES "<<done<<" STATE "<<s.state()<<" STOPPED "<<s.cpu().stopped()<<" PC "<<std::hex<<s.cpu().pc()<<" PBR "<<unsigned(s.cpu().pbr())<<"\n";
 return done==n?0:4;
 }catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 5;}
}
