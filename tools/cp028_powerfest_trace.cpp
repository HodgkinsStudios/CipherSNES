// Text-only full-duration natural controller-input PowerFest probe.
#include <snes/core/System.hpp>
#include <iostream>
#include <string>
int main(int argc,char**argv){
 if(argc!=3)return 2;snes::System s;std::string e;
 if(!s.loadCartridge(argv[1],e,true)||!s.cartridge().powerFestBoard()){std::cerr<<e<<'\n';return 3;}
 auto* board=s.cartridge().powerFestBoard();unsigned prev=board->selected(),oldStatus=0;
 const unsigned frames=std::stoul(argv[2]);
 for(unsigned i=1;i<=frames;++i){
  s.setControllerButton(0,snes::Controller::Start,i>=120&&(i-120)%300<8);
  s.setControllerButton(0,snes::Controller::A,i>=270&&(i-270)%300<8);
  const bool lost=board->selected()==1;
  s.setControllerButton(0,snes::Controller::Right,lost);
  s.setControllerButton(0,snes::Controller::Y,lost);
  s.setControllerButton(0,snes::Controller::B,lost&&(i%95<40));
  if(!s.runFrame(false,1000000))return 4;s.clearPendingAudioSamples();
  const auto status=board->read(0x106000);
  if(board->selected()!=prev||status!=oldStatus||i%600==0||i==frames){
   prev=board->selected();oldStatus=status;unsigned hits=0;auto dom=s.cpu().dominantRecentProgramCounter(hits);
   std::cout<<"FRAME "<<i<<" CHIP "<<prev<<" REMAINING "<<board->secondsRemaining()<<" STATUS "<<unsigned(status)<<" PC "<<std::hex<<(unsigned(s.cpu().pbr())<<16|s.cpu().pc())<<" DOM "<<dom<<std::dec<<" STOP "<<s.cpu().stopped()<<std::endl;
  }
 }
 return 0;
}
