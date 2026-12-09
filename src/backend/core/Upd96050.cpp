#include "snes/core/Upd96050.hpp"

namespace snes {
namespace {
constexpr u16 RQM=0x8000, DRS=0x1000, DRC=0x0400;
constexpr s32 signedWord(u16 v) { return v < 0x8000 ? v : s32(v)-0x10000; }
}
bool Upd96050::loadFirmware(const std::vector<u8>& bytes, Endian endian) {
    if (bytes.size()!=FirmwareSize) return false;
    const bool big=endian==Endian::Big;
    for (unsigned i=0;i<program_.size();++i) {
        const auto j=i*3;
        program_[i]=u32(bytes[j+(big?2:0)]) | u32(bytes[j+1])<<8 | u32(bytes[j+(big?0:2)])<<16;
    }
    for (unsigned i=0;i<data_.size();++i) {
        const auto j=0xc000+i*2;
        data_[i]=u16(bytes[j+(big?1:0)] | u16(bytes[j+(big?0:1)])<<8);
    }
    ram_.fill(0); stack_.fill(0); acc_.fill(0);
    dp_=tr_=trb_=k_=l_=dr_=so_=0; sp_=0;
    loaded_=true; reset(); return true;
}
void Upd96050::reset() {
    pc_=0; rp_=0x3ff; sr_=0; flags_={}; faulted_=false;
    instructions_=remainder_=0; badOpcode_=0;
}
u8 Upd96050::ramRead(unsigned address) const {
    const u16 v=ram_[(address>>1)&0x7ff]; return u8(v>>((address&1)*8));
}
void Upd96050::ramWrite(unsigned address,u8 value) {
    auto& v=ram_[(address>>1)&0x7ff]; const unsigned shift=(address&1)*8;
    v=u16((v&~(0xffu<<shift))|(u16(value)<<shift));
}
void Upd96050::transferDone() {
    if (sr_&DRC) sr_&=~u16(RQM|DRS);
    else if(sr_&DRS) sr_&=~u16(RQM|DRS);
    else sr_|=DRS;
}
u8 Upd96050::hostReadData() {
    const u8 value=u8(dr_>>(((sr_&DRC)==0 && (sr_&DRS)!=0)?8:0));
    transferDone(); return value;
}
void Upd96050::hostWriteData(u8 value) {
    const unsigned shift=((sr_&DRC)==0 && (sr_&DRS)!=0)?8:0;
    dr_=u16((dr_&~(0xffu<<shift))|(u16(value)<<shift)); transferDone();
}
u16 Upd96050::source(unsigned code) {
    switch(code) {
    case 0:return trb_; case 1:return acc_[0]; case 2:return acc_[1]; case 3:return tr_;
    case 4:return dp_; case 5:return rp_; case 6:return data_[rp_];
    case 7:return u16(0x8000-flags_[0].s1); case 8:sr_|=RQM; return dr_;
    case 9:return dr_; case 10:return sr_; case 11:case 12:return 0; // unconnected serial input
    case 13:return k_; case 14:return l_; case 15:return ram_[dp_]; default:return 0;
    }
}
void Upd96050::destination(unsigned code,u16 v) {
    switch(code) {
    case 0:break; case 1:acc_[0]=v;break; case 2:acc_[1]=v;break; case 3:tr_=v;break;
    case 4:dp_=v&0x7ff;break; case 5:rp_=v&0x7ff;break; case 6:dr_=v;sr_|=RQM;break;
    case 7:sr_=u16((sr_&0x907c)|(v&0x6f83));break;
    case 8:case 9:so_=v;break; case 10:k_=v;break; case 11:k_=v;l_=data_[rp_];break;
    case 12:l_=v;k_=ram_[dp_|0x40];break; case 13:l_=v;break; case 14:trb_=v;break;
    case 15:ram_[dp_]=v;break;
    }
}
void Upd96050::alu(unsigned code,unsigned index,u16 p) {
    if(code==0)return;
    const u16 q=acc_[index]; const bool carry=flags_[index^1].c;
    u16 v=0; bool cy=false,arith=false,subtract=false; u32 rhs=p;
    switch(code) {
    case 1:v=q|p;break; case 2:v=q&p;break; case 3:v=q^p;break;
    case 4:arith=subtract=true;break;case 5:arith=true;break;
    case 6:arith=subtract=true;rhs+=carry;break;case 7:arith=true;rhs+=carry;break;
    case 8:arith=subtract=true;rhs=1;break;case 9:arith=true;rhs=1;break;
    case 10:v=u16(~q);break;case 11:v=u16((q>>1)|(q&0x8000));cy=q&1;break;
    case 12:v=u16((u32(q)<<1)|carry);cy=q&0x8000;break;
    case 13:v=u16((u32(q)<<2)|3);break;case 14:v=u16((u32(q)<<4)|15);break;
    case 15:v=u16((q>>8)|(q<<8));break;
    }
    auto& f=flags_[index];
    if(arith) {
        const u32 r=subtract?u32(q)-rhs:u32(q)+rhs;
        v=u16(r); cy=subtract?u32(q)<rhs:r>0xffff;
        const s32 signedRhs=(code==8||code==9)?1:signedWord(p)+((code==6||code==7)&&carry?1:0);
        const s32 signedResult=signedWord(q)+(subtract?-signedRhs:signedRhs);
        f.ov0=signedResult<-32768||signedResult>32767;
        if(f.ov0){f.ov1=!f.ov1;f.s1=(v&0x8000)!=0;}
    } else {f.ov0=f.ov1=false;f.s1=(v&0x8000)!=0;}
    f.c=cy;f.s0=(v&0x8000)!=0;f.z=v==0;acc_[index]=v;
}
void Upd96050::push(u16 v){stack_[sp_]=v;sp_=(sp_+1)&7;}
u16 Upd96050::pop(){sp_=(sp_+7)&7;return stack_[sp_];}
void Upd96050::branch(u32 op) {
    const unsigned code=(op>>13)&0x1ff;
    const u16 target=u16(((op>>2)&0x7ff)|((op&3)<<11));
    if(code==0){pc_=so_&0x3fff;return;}
    if(code==0x100||code==0x101||code==0x140||code==0x141) {
        if(code&0x40)push(pc_);
        pc_=u16(target|((code&1)<<13));return;
    }
    bool condition=false;
    if(code>=0x80&&code<=0xae&&(code&1)==0) {
        const auto& f=flags_[(code>>2)&1];
        bool bit=false;
        switch((code-0x80)>>3){case 0:bit=f.c;break;case 1:bit=f.z;break;
        case 2:bit=f.ov0;break;case 3:bit=f.ov1;break;case 4:bit=f.s0;break;case 5:bit=f.s1;break;}
        condition=bit==bool(code&2);
    } else switch(code){
        case 0xb0:condition=(dp_&15)==0;break;case 0xb1:condition=(dp_&15)!=0;break;
        case 0xb2:condition=(dp_&15)==15;break;case 0xb3:condition=(dp_&15)!=15;break;
        case 0xb4:case 0xb8:condition=true;break;case 0xb6:case 0xba:break;
        case 0xbc:condition=(sr_&RQM)==0;break;case 0xbe:condition=(sr_&RQM)!=0;break;
        default:faulted_=true;badOpcode_=op;return;
    }
    if(condition)pc_=u16((pc_&0x2000)|target);
}
bool Upd96050::tick() {
    if(!loaded_||faulted_)return false;
    const u32 op=program_[pc_]; pc_=(pc_+1)&0x3fff; ++instructions_;
    const unsigned kind=op>>22,dst=op&15;
    if(kind==3)destination(dst,u16(op>>6));
    else if(kind==2)branch(op);
    else {
        const u16 src=source((op>>4)&15);
        const u32 product=static_cast<u32>(s64(signedWord(k_))*signedWord(l_)*2);
        const unsigned sel=(op>>20)&3;
        const u16 p=sel==0?ram_[dp_]:sel==1?src:sel==2?u16(product>>16):u16(product);
        alu((op>>16)&15,(op>>15)&1,p);destination(dst,src);
        if(dst!=4){
            const unsigned dpl=(op>>13)&3;
            unsigned low=dp_&15;
            if(dpl==1)low=(low+1)&15;else if(dpl==2)low=(low+15)&15;else if(dpl==3)low=0;
            dp_=u16(((dp_&0x7f0)|low)^(((op>>9)&15)<<4));
        }
        if((op&0x100)&&dst!=5)rp_=(rp_-1)&0x7ff;
        if(kind==1)pc_=pop();
    }
    return !faulted_;
}
unsigned Upd96050::advance(unsigned clocks,unsigned masterHz,unsigned dspHz) {
    if(!masterHz||!dspHz||!loaded_||faulted_)return 0;
    // Caller must keep the clock ratio constant until reset. A full host step
    // normally contains only a few master clocks.
    const u64 total=remainder_+u64(clocks)*dspHz;
    u64 budget=total/masterHz; remainder_=total%masterHz;
    unsigned count=0;
    while(budget-- && count!=~0u){if(!tick())break;++count;}
    return count;
}
}
