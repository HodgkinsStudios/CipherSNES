#include "../src/desktop/RewindHistory.hpp"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace snesui;
static void check(bool ok,const char* s){if(!ok){std::cerr<<s<<'\n';std::exit(1);}}
int main(){
    std::vector<uint8_t> state(10000),out;for(size_t i=0;i<state.size();++i)if(i%211<29)state[i]=uint8_t(i*17+1);
    auto packed=rewindPack(state.data(),state.size());check(rewindUnpack(packed,out,state.size())&&out==state,"state round trip");check(packed.size()<state.size(),"compress sparse bytes");auto bad=packed;bad.pop_back();check(!rewindUnpack(bad,out,state.size()),"truncation rejected");
    RewindHistory h(1024*1024,4);std::vector<uint32_t> pix(64*32),p1,p2;std::vector<int16_t> audio(160);for(size_t i=0;i<audio.size()/2;++i){audio[i*2]=int16_t(i*10);audio[i*2+1]=int16_t(-i*20);}
    for(size_t frame=1;frame<=5;++frame){state[0]=uint8_t(frame);pix[frame]=uint32_t(frame*0x00112233);check(h.append(state,pix.data(),64,32,64*4,audio,frame),"append");if(frame==3)p1=pix;if(frame==4)p2=pix;}
    check(h.size()==4&&h.bytes()<=1024*1024,"frame/byte cap");std::vector<int16_t> back;size_t cursor=0;check(h.stepBack(out,back,cursor)&&cursor==4&&out[0]==4,"state and TAS cursor restore");check(std::equal(p2.begin(),p2.end(),h.image()),"framebuffer exact");check(back.size()==audio.size()&&back[60]==audio[(79-30)*2]&&back[61]==audio[(79-30)*2+1],"stereo reverse preserves channels");check(h.stepBack(out,back,cursor)&&cursor==3&&std::equal(p1.begin(),p1.end(),h.image()),"second rewind");
    state[0]=9;p1[20]=0xffaabbcc;check(h.append(state,p1.data(),64,32,64*4,audio,9),"branch append");check(h.stepBack(out,back,cursor)&&cursor==3&&out[0]==3,"old forward branch discarded");
    std::vector<uint32_t> bigger(128*32);check(h.append(state,bigger.data(),128,32,128*4,audio,10)&&h.width()==128&&h.size()==1&&!h.stepBack(out,back,cursor),"resolution change starts safe chain");
    RewindHistory tiny(64,3);check(!tiny.append(state,pix.data(),64,32,64*4,audio,1)&&tiny.size()==0,"oversized single entry rejected");
    std::cout<<"Frontend rewind compression, stereo, cursor, branch, resolution and bounds PASS\n";
}
