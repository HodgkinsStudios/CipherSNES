#pragma once
// Adapted from CipherNES rewind_history.h (MIT, Jacob Hodgkins, 2026).
// Independent of hardware serialization. Frames are stored as XOR deltas,
// state bytes with zero-run compression, and interleaved stereo audio.
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <deque>
#include <vector>
namespace snesui {
inline std::vector<uint8_t> rewindPack(const uint8_t* src,size_t size){
    std::vector<uint8_t> out;out.reserve(std::min(size/16,size_t(4096)));
    for(size_t i=0;i<size;){size_t start=i++;if(src[start]==0){while(i<size&&i-start<128&&!src[i])++i;out.push_back(uint8_t(128|(i-start-1)));}else{while(i<size&&i-start<128&&src[i])++i;out.push_back(uint8_t(i-start-1));out.insert(out.end(),src+start,src+i);}}return out;
}
inline bool rewindUnpack(const std::vector<uint8_t>& packed,std::vector<uint8_t>& out,size_t expected){
    if(expected>64u*1024u*1024u)return false;out.resize(expected);size_t p=0,o=0;
    while(p<packed.size()){uint8_t cmd=packed[p++];size_t n=(cmd&127)+1;if(n>expected-o)return false;if(cmd&128)std::memset(out.data()+o,0,n);else{if(n>packed.size()-p)return false;std::memcpy(out.data()+o,packed.data()+p,n);p+=n;}o+=n;}return o==expected;
}
class RewindHistory {
    struct Entry{std::vector<uint8_t> state,delta;std::vector<int16_t> audio;size_t raw=0,cursor=0;size_t storage()const{return sizeof(Entry)+state.capacity()+delta.capacity()+audio.capacity()*sizeof(int16_t);}};
    std::deque<Entry> entries;std::vector<uint32_t> image_;std::vector<uint8_t> scratch;size_t used=0;unsigned w_=0,h_=0;
    size_t budget=64u*1024u*1024u,limit=600;
public:
    explicit RewindHistory(size_t bytes=64u*1024u*1024u,size_t maxFrames=600):budget(bytes),limit(maxFrames){}
    void clear(){entries.clear();image_.clear();scratch.clear();used=0;w_=h_=0;}
    size_t size()const{return entries.size();}size_t bytes()const{return used+image_.capacity()*4+scratch.capacity();}
    unsigned width()const{return w_;}unsigned height()const{return h_;}const uint32_t* image()const{return image_.empty()?nullptr:image_.data();}
    bool append(const std::vector<uint8_t>& state,const uint32_t* pixels,unsigned w,unsigned h,unsigned pitch,const std::vector<int16_t>& audio,size_t cursor){
        if(state.empty()||!pixels||!w||!h||w>1024||h>1024||pitch<w*4)return false;
        if(w_!=w||h_!=h){clear();w_=w;h_=h;image_.resize(size_t(w)*h);}
        const size_t n=size_t(w)*h*4;scratch.resize(n);auto old=reinterpret_cast<uint8_t*>(image_.data());
        for(unsigned y=0;y<h;++y){auto row=reinterpret_cast<const uint8_t*>(pixels)+size_t(y)*pitch;for(size_t x=0;x<size_t(w)*4;++x){size_t i=size_t(y)*w*4+x;scratch[i]=entries.empty()?0:old[i]^row[x];old[i]=row[x];}}
        Entry e;e.raw=state.size();e.state=rewindPack(state.data(),state.size());e.delta=rewindPack(scratch.data(),n);e.audio=audio;e.cursor=cursor;used+=e.storage();entries.push_back(std::move(e));
        while(!entries.empty()&&(entries.size()>limit||bytes()>budget)){used-=entries.front().storage();entries.pop_front();}if(entries.empty()){clear();return false;}return true;
    }
    bool stepBack(std::vector<uint8_t>& state,std::vector<int16_t>& reverse,size_t& cursor){
        if(entries.size()<2)return false;const auto& current=entries.back();const auto& prev=entries[entries.size()-2];
        if(!rewindUnpack(current.delta,scratch,image_.size()*4)||!rewindUnpack(prev.state,state,prev.raw))return false;
        // Reverse sample frames, never interchange left and right channels.
        reverse.clear();reverse.reserve(current.audio.size());size_t frames=current.audio.size()/2;
        for(size_t i=frames;i>0;--i){reverse.push_back(current.audio[(i-1)*2]);reverse.push_back(current.audio[(i-1)*2+1]);}
        size_t fade=std::min<size_t>(24,frames/2);for(size_t i=0;i<fade;++i)for(size_t c=0;c<2;++c){reverse[i*2+c]=int16_t(int(reverse[i*2+c])*int(i)/int(fade));size_t tail=(frames-1-i)*2+c;reverse[tail]=int16_t(int(reverse[tail])*int(i)/int(fade));}
        auto dst=reinterpret_cast<uint8_t*>(image_.data());for(size_t i=0;i<scratch.size();++i)dst[i]^=scratch[i];cursor=prev.cursor;used-=current.storage();entries.pop_back();return true;
    }
};
}
