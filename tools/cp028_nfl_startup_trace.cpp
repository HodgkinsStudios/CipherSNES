// Diagnostic observer for NFL beta's controller-detection and error entry.
// Does not write ROM, alter emulated state or bypass game logic.
#include <snes/core/System.hpp>
#include <iostream>
#include <map>
#include <set>
int main(int argc,char** argv){
 if(argc!=3)return 2;snes::System s;std::string error;
 if(!s.loadCartridge(argv[1],error,true,argv[2])){std::cerr<<error<<'\n';return 3;}
 std::map<unsigned,unsigned> hits;std::set<unsigned> targets{0x80d634,0x80d63b,0x80d642,0x80d645,0x80d61c,0x80d71c,0x80d7db,0x80c4b5,0xb18000,0xb18209};
 unsigned previous=0;
 for(unsigned i=0;i<2000000;++i){
  auto& c=s.cpu();unsigned pc=unsigned(c.pbr())<<16|c.pc();
  if(targets.count(pc)&&hits[pc]++<5){
   std::cout<<"HIT "<<std::hex<<pc<<" FROM "<<previous<<" A "<<c.a()<<" X "<<c.x()<<" Y "<<c.y()<<" DB "<<unsigned(c.dbr())<<" D "<<c.d()<<" P "<<unsigned(c.p())<<std::dec<<" FRAME "<<s.ppu().frameNumber()<<" INS "<<i<<'\n';
   if(pc==0xb18000){for(unsigned j=0;j<c.recentInstructionTraceCount();++j){auto t=c.recentInstructionTrace(j);std::cout<<std::hex<<t.address<<" OP "<<unsigned(t.opcode)<<" A "<<t.a<<" X "<<t.x<<" Y "<<t.y<<" DB "<<unsigned(t.dbr)<<" D "<<t.d<<" P "<<unsigned(t.p)<<'\n';}}
   if(pc==0xb18209)break;
  }
  previous=pc;if(!s.stepInstruction())return 4;
 }
 for(auto pc:targets)std::cout<<"COUNT "<<std::hex<<pc<<' '<<std::dec<<hits[pc]<<'\n';return 0;
}
