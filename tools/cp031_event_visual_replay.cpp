// Actual PowerFest normal-input verification. No direct RAM writes or forced
// selections; compare visible pixels after restoring a parent v25 state.
#include <snes/core/System.hpp>
#include <iostream>
#include <algorithm>
using namespace snes;
static bool frame(System& s,unsigned i){
 unsigned mask=0;
 if(i<=960){if(i>=120&&(i-120)%300<8)mask|=8;if(i>=270&&(i-270)%300<8)mask|=0x100;}
 else if(i<=992||i>1024)mask=0x82;else mask=0x83;
 for(unsigned j=0;j<12;++j)s.setControllerButton(0,static_cast<Controller::Button>(j),bool(mask&(1u<<j)));
 if(!s.runFrame(true,1000000))return false;s.clearPendingAudioSamples();return !s.cpu().stopped();
}
static unsigned long long hash(const std::vector<u32>& v){unsigned long long h=14695981039346656037ull;for(auto c:v)for(unsigned i=0;i<4;++i){h^=(c>>(8*i))&255u;h*=1099511628211ull;}return h;}
int main(int argc,char**argv){if(argc!=3)return 2;System a,b;std::string e;
 if(!a.loadCartridge(argv[1],e,true)||!b.loadCartridge(argv[1],e,true)){std::cerr<<e<<'\n';return 3;}
 unsigned natural=0;for(unsigned i=1;i<=960;++i){if(!frame(a,i))return 4;if(!natural&&a.cartridge().powerFestBoard()->selected()==1)natural=i;}
 if(!natural||!b.loadState(argv[2],e)){std::cerr<<e<<'\n';return 5;}
 std::cout<<"Natural chip selection "<<natural<<" parent state frame "<<b.ppu().frameNumber()<<'\n';
 if(b.ppu().frameNumber()!=a.ppu().frameNumber())return 6;
 for(unsigned i=961;i<=1034;++i){if(!frame(a,i)||!frame(b,i))return 7;auto& x=a.ppu().frameBuffer();auto& y=b.ppu().frameBuffer();
 if(i>=962&&x!=y){std::cerr<<"Pixel mismatch frame "<<i<<" continuous "<<std::hex<<hash(x)<<" restored "<<hash(y)<<'\n';return 8;}
 if(i==992||i==1004||i==1024||i==1034){const auto nz=std::count_if(y.begin(),y.end(),[](u32 c){return (c&0xffffff)!=0;});std::cout<<"Frame "<<i<<" identical "<<(x==y)<<" nonblack pixels "<<nz<<" FNV64 "<<std::hex<<hash(y)<<std::dec<<'\n';if(!nz)return 9;}}
 std::cout<<"73 consecutive rendered frames identical after parent state migration\n";return 0;
}
