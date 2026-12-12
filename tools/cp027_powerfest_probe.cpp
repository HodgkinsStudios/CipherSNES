// Experimental four-chip board probe; images are streamed only to stdout.
#include <snes/core/System.hpp>
#include <fstream>
#include <iterator>
#include <iostream>
#include <string>
int main(int argc,char** argv){
 if(argc!=3)return 2;
 snes::System s;std::string e;if(!s.loadCartridge(argv[1],e,true)){std::cerr<<e<<'\n';return 3;}
 if(!s.cartridge().powerFestBoard())return 3;
 unsigned prev=0;const unsigned frames=std::stoul(argv[2]);
 for(unsigned i=1;i<=frames;++i){
  s.setControllerButton(0,snes::Controller::Start,i>=120&&(i-120)%300<8);
  s.setControllerButton(0,snes::Controller::A,i>=270&&(i-270)%300<8);
  const bool lost=s.cartridge().powerFestBoard()->selected()==1;
  s.setControllerButton(0,snes::Controller::Right,lost);
  s.setControllerButton(0,snes::Controller::Y,lost);
  s.setControllerButton(0,snes::Controller::B,lost&&(i%95<40));
  if(!s.runFrame(true,1000000))return 4;s.clearPendingAudioSamples();
  auto* board=s.cartridge().powerFestBoard();
  if(board->selected()!=prev||i%120==0||i==frames){
   prev=board->selected();unsigned hits=0;auto dom=s.cpu().dominantRecentProgramCounter(hits);
   std::cerr<<"FRAME "<<i<<" CHIP "<<prev<<" REMAINING "<<board->secondsRemaining()<<" PC "<<std::hex<<(unsigned(s.cpu().pbr())<<16|s.cpu().pc())<<" DOM "<<dom<<" STATUS "<<unsigned(s.cartridge().read(0x106000))<<std::dec<<" STOP "<<s.cpu().stopped()<<'\n';
   auto& p=s.ppu();auto& v=p.frameBuffer();unsigned w=p.outputWidth(),h=p.outputHeight();
   std::vector<unsigned char> rgb(256*224*3);
   for(unsigned y=0;y<224;++y)for(unsigned x=0;x<256;++x){auto c=v[(size_t(y)*h/224)*w+(size_t(x)*w/256)];auto j=(size_t(y)*256+x)*3;rgb[j]=c>>16;rgb[j+1]=c>>8;rgb[j+2]=c;}
   std::cout.write(reinterpret_cast<const char*>(rgb.data()),rgb.size());
  }
 }
 return 0;
}
