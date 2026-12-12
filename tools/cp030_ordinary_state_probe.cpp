// Pipe-only v24 migration/replay probe; never writes a state file.
#include <snes/core/System.hpp>
#include <iostream>
#include <iterator>
int main(int argc,char**argv){
 if(argc!=4)return 2;snes::System s;std::string e;
 if(!s.loadCartridge(argv[1],e,true,argv[2]))return 3;
 if(std::string(argv[3])=="restore"){
  std::vector<snes::u8> input(std::istreambuf_iterator<char>(std::cin),{});
  if(!s.loadStateFromMemory(input,e)){std::cerr<<e<<'\n';return 4;}
 }
 for(unsigned i=0;i<60;i++){if(!s.runFrame(false,1000000))return 5;s.clearPendingAudioSamples();}
 std::vector<snes::u8> a;if(!s.saveStateToMemory(a,e)||a[8]!=24)return 6;
 std::cout.write(reinterpret_cast<char*>(a.data()),a.size());return 0;
}
