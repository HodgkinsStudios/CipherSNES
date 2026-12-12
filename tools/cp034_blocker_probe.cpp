// Diagnostic-only probe. No ROM data or frame images are written.
#include <snes/core/System.hpp>
#include <iostream>
#include <map>
int main(int argc,char**argv){
 if(argc!=4)return 2; snes::System s;std::string e;
 if(!s.loadCartridge(argv[1],e,true,argv[3])){std::cout<<"LOAD_ERROR "<<e<<'\n';return 3;}
 auto &c=s.cpu();auto &a=s.apu();auto &p=a.spc700();auto &cart=s.cartridge();auto h=cart.header();
 std::cout<<"HEADER "<<h.title<<" type="<<std::hex<<unsigned(h.cartridgeType)<<" map="<<unsigned(h.mapMode)<<" enhancement="<<cart.enhancementName()<<" reset="<<cart.resetVector()<<std::dec<<'\n';
 unsigned frames=std::stoul(argv[2]);
 for(unsigned i=1;i<=frames;i++){
  if(!s.runFrame(false,1000000u))return 4;s.clearPendingAudioSamples();
  if(i%120==0||i==frames||c.stopped()){
   unsigned hits=0; auto dom=c.dominantRecentProgramCounter(hits);
   std::cout<<"FRAME "<<i<<std::hex<<" PC="<<(unsigned(c.pbr())<<16|c.pc())<<" DOM="<<dom<<" A="<<c.a()<<" X="<<c.x()<<" Y="<<c.y()<<" D="<<c.d()<<" DB="<<unsigned(c.dbr())<<" P="<<unsigned(c.p())<<" STOP="<<c.stopped()<<" WAIT="<<c.waiting()<<" SPC="<<p.pc()<<" SPC_STOP="<<p.stopped()<<" PORTS=";for(unsigned j=0;j<4;j++)std::cout<<unsigned(a.cpuInputPort(j))<<'/'<<unsigned(a.readCpuPort(j))<<' '; std::cout<<std::dec<<" DOM_HITS="<<hits<<" instructions="<<c.instructions()<<" coprocessor_ops="<<cart.enhancementOperations()<<'\n';
  }
  if(c.stopped())break;
 }
 std::cout<<"CPU_TRACE\n";for(unsigned j=0;j<c.recentInstructionTraceCount();j++){auto t=c.recentInstructionTrace(j);std::cout<<std::hex<<t.address<<" OP="<<unsigned(t.opcode)<<" A="<<t.a<<" X="<<t.x<<" Y="<<t.y<<" D="<<t.d<<" DB="<<unsigned(t.dbr)<<" P="<<unsigned(t.p)<<'\n';}
 std::cout<<"SPC_TRACE\n";for(unsigned j=0;j<p.recentInstructionTraceCount();j++){auto t=p.recentInstructionTrace(j);std::cout<<std::hex<<t.pc<<" OP="<<unsigned(t.opcode)<<" A="<<unsigned(t.a)<<" X="<<unsigned(t.x)<<" Y="<<unsigned(t.y)<<" PSW="<<unsigned(t.psw)<<'\n';}return 0;
}
