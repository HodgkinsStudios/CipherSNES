#include "snes/core/PowerFestBoard.hpp"
#include <utility>
#include <filesystem>
#include <fstream>
#include <sstream>
namespace snes {
namespace {
constexpr std::array<std::size_t,4> ChipSizes{{0x40000,0x80000,0x80000,0x100000}};
}
bool PowerFestBoard::readManifest(const std::string& path, Chips& chips, std::string& error) {
    namespace fs=std::filesystem;
    std::ifstream file(path,std::ios::binary|std::ios::ate);
    if(!file||file.tellg()<0||file.tellg()>16384) { error="Invalid or oversized PowerFest manifest."; return false; }
    file.seekg(0);
    std::string line;
    auto nextLine=[&]() {
        if(!std::getline(file,line)) return false;
        if(!line.empty()&&line.back()=='\r')line.pop_back();
        return !line.empty()&&line.find('\0')==std::string::npos;
    };
    if(!nextLine()||line!="CIPHERSNES_POWERFEST94_V1") { error="Invalid PowerFest manifest signature."; return false; }
    Chips candidate;
    for(unsigned i=0;i<4;++i){
        if(!nextLine()) { error="PowerFest requires scoring, Lost Levels, Mario Kart and baseball chip paths, in that order."; return false; }
        const auto filename=fs::path(path).parent_path()/fs::path(line);
        std::ifstream chip(filename,std::ios::binary|std::ios::ate);
        if(!chip||chip.tellg()!=static_cast<std::streamoff>(ChipSizes[i])) { error="Missing or incorrect-size raw PowerFest chip: "+filename.string(); return false; }
        chip.seekg(0);candidate[i].resize(ChipSizes[i]);
        if(!chip.read(reinterpret_cast<char*>(candidate[i].data()),candidate[i].size())) { error="Incomplete PowerFest chip read.";return false; }
    }
    if(std::getline(file,line)) { error="Unexpected extra PowerFest manifest data."; return false; }
    chips=std::move(candidate);error.clear();return true;
}
bool PowerFestBoard::load(Chips chips,unsigned minutes) {
    for(unsigned i=0;i<ChipSizes.size();++i) if(chips[i].size()!=ChipSizes[i]) return false;
    if(minutes<3||minutes>18) return false;
    const auto& boot=chips[0];
    const unsigned resetVector=boot[0x7ffc]|(unsigned(boot[0x7ffd])<<8);
    if(resetVector<0x8000||resetVector==0xffff) return false;
    chips_=std::move(chips); minutes_=minutes; ram_.fill(0); loaded_=true; reset(); return true;
}
void PowerFestBoard::reset(){selected_=0;status_=0;remaining_=0;}
PowerFestBoard::Port PowerFestBoard::decode(u32 a) const {
    if(!loaded_) return Port::Unmapped;
    const unsigned b=(a>>16)&255, o=a&65535, m=b&127;
    if(b==0x10&&o==0x6000) return Port::Status;
    if(b==0x20&&o==0x6000) return Port::Select;
    if(o>=0x6000&&o<0x8000) {
        if(m<0x10) return (o&0x1000)?Port::DspStatus:Port::DspData;
        if(m>=0x30&&m<0x40) return Port::Ram;
    }
    if((m<0x40&&o>=0x8000)||b>=0xc0) return Port::Rom;
    return Port::Unmapped;
}
u8 PowerFestBoard::read(u32 a) const {
    const unsigned bank=(a>>16)&255, offset=a&65535, mirror=bank&127;
    switch(decode(a)) {
        case Port::Status:return status_;
        case Port::Ram:return ram_[offset&0x1fff];
        case Port::Rom:{
            // The scoring ROM remains visible in the upper-half menu window.
            // The selected chip is otherwise mapped in 32 KiB pages. Kart
            // uses both halves of the bank (HiROM); the other chips use LoROM.
            unsigned chip=selected_, page=0;
            if(mirror<0x40&&(mirror&0x20)) {
                chip=0;
                page=bank<0x80?(mirror&7):((mirror*2+1)&7);
            } else if(bank>=0xc0) {
                page=(bank&0x3f)*2+(offset>>15);
            } else {
                page=(mirror&0x1f);
                if(chip==2) page=page*2+(offset>>15);
            }
            const auto& data=chips_[chip];
            return data[((std::size_t(page)<<15)|(offset&0x7fff))&(data.size()-1)];
        }
        default:return 0xff;
    }
}
void PowerFestBoard::write(u32 a,u8 v) {
    switch(decode(a)) {
        case Port::Ram:ram_[a&0x1fff]=v;break;
        case Port::Select:
            switch(v) {
                case 0:selected_=0;break;
                case 9:selected_=1;remaining_=u64(minutes_)*60*ClockHz;status_&=~2u;break;
                case 0x0c:selected_=2;break;
                case 0x0a:selected_=3;break;
                default:break;
            }
            break;
        default:break;
    }
}
void PowerFestBoard::step(unsigned clocks){
    if(!remaining_) return;
    if(clocks>=remaining_){remaining_=0;status_|=2u;}
    else remaining_-=clocks;
}
}
