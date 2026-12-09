// Read-only compatibility probe. Video samples go only to stdout (pipe), never files.
#include <snes/core/System.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdint>
int main(int argc,char**argv){
 if(argc!=4 && argc!=5)return 2;
 const std::string mode=argc==5?argv[4]:"passive";
 bool introInput=mode=="intro-input";
 try {
 snes::System s; std::string err;
 unsigned frames=std::stoul(argv[2]);
 if(!s.loadCartridge(argv[1],err,true,argv[3])){std::cerr<<"LOAD_ERROR "<<err<<'\n';return 3;}
 if(mode=="port2-off")s.setControllerDevice(1,snes::Controller::Disconnected);
 if(mode=="multitap")s.enableMultitapPort2(true);
 std::cerr<<"MODE "<<mode<<"\n";
 std::cerr<<"LOADED "<<s.cartridge().enhancementName()<<'\n';
 for(unsigned i=1;i<=frames;++i){
  // Optional generic intro skip, ordinary controller API; no game-specific behavior.
  if(mode=="strobe-test"){s.setControllerButton(0,snes::Controller::B,i>120&&i<=360);s.setControllerButton(0,snes::Controller::A,i>240&&i<=480);}
  if(introInput){
   bool start=(i>=1000 && i<1004)||(i>=1500 && i<1504);
   bool a=false;
   s.setControllerButton(0,snes::Controller::Start,start);
   s.setControllerButton(0,snes::Controller::A,a);
   s.setControllerButton(0,snes::Controller::B,false);
  }
  if(!s.runFrame(true,1000000u)){std::cerr<<"FRAME_FAULT "<<i<<'\n';return 4;}
  s.clearPendingAudioSamples();
  if(i>=480 && (i%120==0||i==frames)){
   auto &p=s.ppu(); auto &v=p.frameBuffer(); unsigned w=p.outputWidth(),h=p.outputHeight();
   if(!w||!h||v.size()<size_t(w)*h)return 5;
   // Nearest-neighbor sampling to 256x224 for visual review, no disk writes.
   std::vector<unsigned char> rgb(256*224*3);
   for(unsigned y=0;y<224;++y)for(unsigned x=0;x<256;++x){auto c=v[(size_t(y)*h/224)*w+(size_t(x)*w/256)];size_t j=(size_t(y)*256+x)*3;rgb[j]=c>>16;rgb[j+1]=c>>8;rgb[j+2]=c;}
   std::cout.write(reinterpret_cast<const char*>(rgb.data()),rgb.size());std::cout.flush();
   std::cerr<<"SAMPLE "<<i<<" PC "<<std::hex<<s.cpu().pc()<<" PBR "<<unsigned(s.cpu().pbr())<<std::dec<<" STOPPED "<<s.cpu().stopped()<<" CX4_OPS "<<s.cartridge().enhancementOperations()<<" STATUS "<<(s.cartridge().enhancement()==snes::Cartridge::EnhancementCX4?unsigned(s.cartridge().read(0x7f5e)):0u)<<'\n';
  }
 }
 std::cerr<<"COMPLETE "<<frames<<'\n';
 // ASCII result rows for the supplied hardware-register diagnostic.
 auto &w=s.memory().wram();
 for(unsigned row=0;row<7;++row){unsigned off=0x1000+0x176+row*64;std::cerr<<"RESULT_ROW "<<row<<" ";for(unsigned j=0;j<4;++j)std::cerr<<char(w[off+j*2]);std::cerr<<'\n';} return 0;
 }catch(const std::exception&e){std::cerr<<"EXCEPTION "<<e.what()<<'\n';return 6;}
}
