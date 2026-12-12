// Read-only compatibility probe. Video samples go only to stdout (pipe), never files.
#include <snes/core/System.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdint>
int main(int argc,char**argv){
 if(argc!=4 && argc!=5)return 2;
 bool introInput=argc==4 || std::string(argv[4])!="idle";
 // After six simulated minutes, add ordinary directional input to distinguish
 // interactive operation from a noninteractive title/cutscene.
 try {
 snes::System s; std::string err;
 unsigned frames=std::stoul(argv[2]);
 if(!s.loadCartridge(argv[1],err,true,argv[3])){std::cerr<<"LOAD_ERROR "<<err<<'\n';return 3;}
 std::cerr<<"LOADED "<<s.cartridge().enhancementName()<<'\n';
 for(unsigned i=1;i<=frames;++i){
  // Optional generic intro skip, ordinary controller API; no game-specific behavior.
  if(introInput){
   bool start=i>=120 && (i-120)%180<8;
   bool a=i>=180 && (i-180)%180<8;
   s.setControllerButton(0,snes::Controller::Start,start);
   s.setControllerButton(0,snes::Controller::A,a);
   s.setControllerButton(0,snes::Controller::B,i>=240 && (i-240)%180<8);
   s.setControllerButton(0,snes::Controller::Right,i>21600 && (i-21601)%600<100);
   s.setControllerButton(0,snes::Controller::Left,i>21600 && (i-21601)%600>=300 && (i-21601)%600<400);
  }
  if(!s.runFrame(true,1000000u)){std::cerr<<"FRAME_FAULT "<<i<<'\n';return 4;}
  s.clearPendingAudioSamples();
  if(i>=120 && (i%240==0||i==frames)){
   auto &p=s.ppu(); auto &v=p.frameBuffer(); unsigned w=p.outputWidth(),h=p.outputHeight();
   if(!w||!h||v.size()<size_t(w)*h)return 5;
   // Nearest-neighbor sampling to 256x224 for visual review, no disk writes.
   std::vector<unsigned char> rgb(256*224*3);
   for(unsigned y=0;y<224;++y)for(unsigned x=0;x<256;++x){auto c=v[(size_t(y)*h/224)*w+(size_t(x)*w/256)];size_t j=(size_t(y)*256+x)*3;rgb[j]=c>>16;rgb[j+1]=c>>8;rgb[j+2]=c;}
   std::cout.write(reinterpret_cast<const char*>(rgb.data()),rgb.size());std::cout.flush();
   std::cerr<<"SAMPLE "<<i<<" PC "<<std::hex<<s.cpu().pc()<<" PBR "<<unsigned(s.cpu().pbr())<<std::dec<<" STOPPED "<<s.cpu().stopped()<<'\n';
  }
 }
 std::cerr<<"COMPLETE "<<frames<<'\n'; return 0;
 }catch(const std::exception&e){std::cerr<<"EXCEPTION "<<e.what()<<'\n';return 6;}
}
