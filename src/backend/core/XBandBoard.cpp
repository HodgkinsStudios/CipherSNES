#include "snes/core/XBandBoard.hpp"
namespace snes {
XBandBoard::Port XBandBoard::decode(u32 a){
    const unsigned b=(a>>16)&255, o=a&65535;
    // The boot/reset-vector stub in bank 00 jumps to the actual D0 BIOS.
    if((b==0||b==0x80)&&o>=0x8000)return Port::Bios;
    if((b>=0xd0&&b<=0xdf)||(b>=0x50&&b<=0x5f))return Port::Bios;
    // Word-aligned Rockwell host registers; high byte of the bus is undriven.
    if(b==0xfb&&o>=0xc180&&o<0xc1c0)return (o&1)?Port::Undriven:Port::Modem;
    if((b==0xfb&&o>=0xc000)||(b==0xff&&o==0xc000)||(b==0&&o==0x4f02))return Port::Asic;
    // Primary 64 KiB SRAM and observed address-decoder mirrors. Do not let
    // the I/O aperture alias the SRAM or ordinary HiROM RAM windows.
    if((b>=0xe0&&b<=0xff)||(b>=0x60&&b<=0x7d))return Port::Ram;
    return Port::Undriven;
}
}
namespace snes {
void XBandBoard::reset(){
    gpioData_=gpioDirection_=0;
    resetModem();
}
void XBandBoard::resetModem(){
    regs_.fill(0);xRam_.fill(0);yRam_.fill(0);xIo_.fill(0);
    requests_={};configClocks_=0;
    regs_[0x1e]=0x08; // TX buffer empty, RX empty; no line/carrier.
}
u8 XBandBoard::read(u32 a,u8 openBus) const {
    const auto port=decode(a);
    if(port==Port::Modem)return regs_[(a-0xfbc180)>>1];
    if(port==Port::Asic){
        if(a==0xfbc108)return (openBus&0xfc)|2u; // no card; data pulled high
        if(a==0xfbc168)return (gpioData_&~4u)|((gpioDirection_&4)?(gpioData_&4):4u);
        if(a==0xfbc16a)return gpioDirection_;
    }
    return openBus;
}
void XBandBoard::ramRequest(unsigned axis){
    const unsigned addr=axis?0x1c:0x1a, data=axis?0x18:0x16;
    const u16 ctrl=regs_[addr]|(u16(regs_[addr+1])<<8);
    if(!(ctrl&0x8000))return;
    requests_[axis]={AccessClocks,ctrl,u16(regs_[data]|(u16(regs_[data+1])<<8))};
}
void XBandBoard::finishRequest(unsigned axis){
    const unsigned addr=axis?0x1c:0x1a, data=axis?0x18:0x16;
    const auto req=requests_[axis];
    u16& cell=axis?((req.control&0x800)?xIo_[req.control&255]:xRam_[req.control&511]):yRam_[req.control&511];
    if(req.control&0x200)cell=req.data;
    else{regs_[data]=u8(cell);regs_[data+1]=u8(cell>>8);}
    regs_[addr+1]&=0x7f; // completion releases ACC, no fabricated DSP data.
    requests_[axis]={};
}
void XBandBoard::write(u32 a,u8 v){
    const auto port=decode(a);
    if(port==Port::Asic){
        if(a==0xfbc168)gpioData_=v;
        else if(a==0xfbc16a)gpioDirection_=v;
        return;
    }
    if(port!=Port::Modem)return;
    const unsigned r=(a-0xfbc180)>>1;
    // Read-only RX buffer and line status; disconnected line cannot acquire
    // carrier, receive bytes, detect a tone, or complete a remote handshake.
    if(r<2||(r>=0x0a&&r<=0x0f)||r==0x14||r==0x15)return;
    if(r==4&&(v&0x40)) { resetModem(); return; }
    if(r==0x1e){
        // Interrupt enable bits are writable, status bits are not. IRQ line
        // routing through FRED remains unimplemented.
        regs_[r]=(regs_[r]&0xc9)|(v&0x24);return;
    }
    if(r==0x1f){
        regs_[r]=(regs_[r]&0xc9)|(v&0x14);
        if(v&1){regs_[r]|=1;configClocks_=AccessClocks;}
        return;
    }
    regs_[r]=v;
    if(r==0x10)regs_[0x1e]&=~8u; // pending TX; modulation/drain not implemented
    if(r==0x1b)ramRequest(0);
    if(r==0x1d)ramRequest(1);
}
void XBandBoard::step(unsigned clocks){
    for(unsigned axis=0;axis<2;++axis){
        auto& req=requests_[axis];
        if(req.remaining){if(clocks>=req.remaining)finishRequest(axis);else req.remaining-=clocks;}
    }
    if(configClocks_){
        if(clocks>=configClocks_){configClocks_=0;regs_[0x1f]&=~1u;if(regs_[0x1f]&4)regs_[0x1f]|=0x40;}
        else configClocks_-=clocks;
    }
}
}
