// Real manifest state replay using only normal controller input. No disk save,
// ROM writes, chip-forcing or screenshots. Outputs text only.
#include <snes/core/System.hpp>
#include <iostream>
#include <vector>
#include <algorithm>
static bool frame(snes::System& s,unsigned i){
 const auto* b=s.cartridge().powerFestBoard();
 s.setControllerButton(0,snes::Controller::Start,i>=120&&(i-120)%300<8);
 s.setControllerButton(0,snes::Controller::A,i>=270&&(i-270)%300<8);
 bool lost=b&&b->selected()==1;
 s.setControllerButton(0,snes::Controller::Right,lost);
 s.setControllerButton(0,snes::Controller::Y,lost);
 s.setControllerButton(0,snes::Controller::B,lost&&(i%95<40));
 if(!s.runFrame(false,1000000))return false;s.clearPendingAudioSamples();return !s.cpu().stopped();
}
int main(int argc,char**argv){
 if(argc!=2)return 2;snes::System s;std::string e;
 if(!s.loadCartridge(argv[1],e,true)||!s.cartridge().powerFestBoard()){std::cerr<<e<<'\n';return 3;}
 const auto* board=s.cartridge().powerFestBoard();unsigned entry=0;
 for(unsigned i=1;i<=720;i++){
  if(!frame(s,i))return 4;
  if(!entry&&board->selected()==1){entry=i;std::cout<<"Natural chip 1 entry at frame "<<entry<<std::endl;}
 }
 if(board->selected()!=1||!entry){std::cerr<<"Did not enter Lost Levels naturally\n";return 5;}
 std::vector<snes::u8> start,a,b;
 if(!s.saveStateToMemory(start,e)){std::cerr<<e<<'\n';return 6;}
 std::cout<<"Snapshot frame 720 chip "<<board->selected()<<" time "<<board->secondsRemaining()<<" bytes "<<start.size()<<std::endl;
 for(unsigned i=721;i<=840;i++)if(!frame(s,i))return 7;
 if(!s.saveStateToMemory(a,e)||!s.loadStateFromMemory(start,e)){std::cerr<<e<<'\n';return 8;}
 for(unsigned i=721;i<=840;i++)if(!frame(s,i))return 9;
 if(!s.saveStateToMemory(b,e)){std::cerr<<e<<'\n';return 10;}
 auto mismatch=std::mismatch(a.begin(),a.end(),b.begin(),b.end());
 std::cout<<"Replay end frame 840 chip "<<board->selected()<<" time "<<board->secondsRemaining()<<" bytes "<<a.size()<<" identical "<<(a==b)<<std::endl;
 if(a!=b){std::cerr<<"First difference offset "<<(mismatch.first-a.begin())<<" second size "<<b.size()<<'\n';return 11;}
 return 0;
}
