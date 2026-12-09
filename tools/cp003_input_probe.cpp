#include <snes/core/System.hpp>
#include <fstream>
#include <iostream>
#include <string>
int main(int argc,char**argv){
 if(argc!=4) return 2;
 snes::System s; std::string err,pre=argv[2],mode=argv[3];
 if(!s.loadCartridge(argv[1],err,true,pre+".save")){std::cerr<<err;return 3;}
 auto snap=[&](unsigned i){auto &p=s.ppu(); auto &v=p.frameBuffer();std::ofstream f(pre+"_"+std::to_string(i)+".ppm",std::ios::binary);int w=p.outputWidth(),h=p.outputHeight();f<<"P6\n"<<w<<" "<<h<<"\n255\n";for(int j=0;j<w*h;j++){char q[3]={char(v[j]>>16),char(v[j]>>8),char(v[j])};f.write(q,3);}std::cout<<i<<" frame "<<p.frameNumber()<<" line "<<p.scanline()<<" pc "<<std::hex<<s.cpu().pc()<<std::dec<<'\n';};
 auto run=[&](unsigned n){for(unsigned k=0;k<n;k++){if(!s.runFrame(true,1000000))return false;s.clearPendingAudioSamples();}return true;};
 if(mode=="retrochip"){ if(!run(180))return 4; auto press=[&](snes::Controller::Button b){s.setControllerButton(0,b,true);bool ok=run(12);s.setControllerButton(0,b,false);return ok&&run(12);}; if(!press(snes::Controller::Start))return 4;snap(1);if(!press(snes::Controller::Down))return 4;snap(2);if(!press(snes::Controller::A))return 4;snap(3);if(!run(1000))return 4;snap(4);return 0;}
 if(mode=="retro"){for(unsigned i=0;i<18;i++){s.setControllerButton(0,snes::Controller::Start,i%2==1);if(!run(60))return 4;snap(i);}return 0;}
 if(!run(90))return 4;snap(0);
 for(unsigned b=0;b<12;b++){
  if(mode=="midframe"){unsigned target=15+b*16; auto f=s.ppu().frameNumber()+1;unsigned k=0;while(s.ppu().frameNumber()<f||s.ppu().scanline()<int(target)){if(++k>300000||!s.stepInstruction())return 5;}std::cout<<"PRESS "<<b<<" frame "<<s.ppu().frameNumber()<<" scanline "<<s.ppu().scanline()<<" dot "<<s.ppu().dot()<<'\n';}
  s.setControllerButton(0,static_cast<snes::Controller::Button>(b),true);if(!run(12))return 4;snap(b+1);s.setControllerButton(0,static_cast<snes::Controller::Button>(b),false);if(!run(12))return 4;
 }
 if(!run(360))return 4;snap(13);
}
