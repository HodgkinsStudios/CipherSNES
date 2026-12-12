// Natural controller input / read-only visual observation. No direct board or
// memory mutations. State files are local only and never checkpointed.
#include <snes/core/System.hpp>
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <string>
#include <algorithm>
using namespace snes;
static bool step(System& s,unsigned mask,bool render){
 for(unsigned i=0;i<12;++i)s.setControllerButton(0,static_cast<Controller::Button>(i),bool(mask&(1u<<i)));
 if(!s.runFrame(render,1000000))return false;
 s.clearPendingAudioSamples();return !s.cpu().stopped();
}
static void observe(System& s,unsigned i){
 auto &p=s.ppu();auto &o=p.oam(); auto *b=s.cartridge().powerFestBoard();
 std::cerr<<"FRAME "<<i<<" CHIP "<<b->selected()<<" REMAINING "<<b->secondsRemaining()<<" BG";
 for(unsigned j=0;j<4;++j)std::cerr<<' '<<p.backgroundHorizontalOffset(j)<<','<<p.backgroundVerticalOffset(j);
 std::cerr<<" OAM";for(unsigned j=0;j<16;++j){unsigned hi=(o[512+j/4]>>((j%4)*2))&1;std::cerr<<' '<<j<<':'<<(o[j*4]+hi*256)<<','<<unsigned(o[j*4+1])<<','<<unsigned(o[j*4+2]);}
 std::cerr<<'\n';
 auto &v=p.frameBuffer(); unsigned w=p.outputWidth(),h=p.outputHeight(); std::vector<unsigned char> rgb(256*224*3);
 for(unsigned y=0;y<224;++y)for(unsigned x=0;x<256;++x){auto c=v[(size_t(y)*h/224)*w+(size_t(x)*w/256)];auto j=(size_t(y)*256+x)*3;rgb[j]=c>>16;rgb[j+1]=c>>8;rgb[j+2]=c;}
 std::cout.write(reinterpret_cast<const char*>(rgb.data()),rgb.size());std::cout.flush();
}
int main(int argc,char**argv){
 if(argc!=5){std::cerr<<"usage: manifest input-state-or-dash schedule.txt output-state-or-dash\n";return 2;}
 System s;std::string err;if(!s.loadCartridge(argv[1],err,true)||!s.cartridge().powerFestBoard()){std::cerr<<err<<'\n';return 3;}
 unsigned frame=0;
 if(std::string(argv[2])!="-"){
  if(!s.loadState(argv[2],err)){std::cerr<<err<<'\n';return 4;}
  frame=static_cast<unsigned>(s.ppu().frameNumber());
 }
 std::ifstream f(argv[3]);unsigned count,mask; if(!f)return 5;
 while(f>>std::dec>>count>>std::hex>>mask){
  if(!count||count>100000||mask>0xfff)return 6;
  for(unsigned i=0;i<count;++i){++frame;if(!step(s,mask,true)){std::cerr<<"FAULT "<<frame<<'\n';return 7;}}
  observe(s,frame);
 }
 if(!f.eof())return 8;
 if(std::string(argv[4])!="-"&&!s.saveState(argv[4],err)){std::cerr<<err<<'\n';return 9;}
 return 0;
}
