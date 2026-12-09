#include <snes/core/System.hpp>
#include <iostream>
#include <vector>
#include <string>
int main(int argc,char**argv){if(argc!=2){std::cerr<<"Usage: cp012_statecheck ROM\n";return 64;}snes::System s;std::string e;std::vector<snes::u8> saved,one,two;
 if(!s.loadCartridge(argv[1],e,true,"/tmp/cp012-state-test")){std::cerr<<e;return 1;}
 auto run=[&](int n){for(int i=0;i<n;++i){if(!s.runFrame(true,1000000u))return false;s.clearPendingAudioSamples();}return true;};
 if(!run(960)||!s.saveStateToMemory(saved,e)||!run(30)||!s.saveStateToMemory(one,e)){std::cerr<<e;return 2;}
 auto frame=s.ppu().frameBuffer(); auto wram=s.memory().wram();auto operations=s.cartridge().enhancementOperations();auto pc=s.cpu().pc();
 if(!s.loadStateFromMemory(saved,e)||!run(30)||!s.saveStateToMemory(two,e)){std::cerr<<e;return 3;}
 bool f=frame==s.ppu().frameBuffer(),w=wram==s.memory().wram(),op=operations==s.cartridge().enhancementOperations(),p=pc==s.cpu().pc();
 std::cout<<"FRAME_EQUAL "<<f<<" WRAM_EQUAL "<<w<<" CX4_OPERATIONS_EQUAL "<<op<<" PC_EQUAL "<<p<<" SERIALIZED_BYTES_EQUAL "<<(one==two)<<"\n";
 return f&&w&&op&&p?0:4;
}
