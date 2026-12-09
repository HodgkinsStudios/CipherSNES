#pragma once
#include <cstdint>
#include <string>
#include <cctype>
#include <array>
namespace snesui {
// SNES Game Genie substitution alphabet and 24-bit address wiring permutation.
// Independent implementation of the public code format (not the SMS format).
struct Cheat { uint32_t address=0; uint8_t value=0; bool ram=false; };
inline constexpr char genieAlphabet[]="DF4709156BC8A23E";
// Address source bit i becomes destination bit wiring[i].
inline constexpr std::array<int,24> wiring{{10,11,16,17,18,19,0,1,2,3,20,21,22,23,8,9,4,5,6,7,12,13,14,15}};
inline bool hexNumber(const std::string& s,uint32_t& n){if(s.empty()||s.size()>8)return false;n=0;for(unsigned char c:s){int d=c>='0'&&c<='9'?c-'0':c>='A'&&c<='F'?c-'A'+10:c>='a'&&c<='f'?c-'a'+10:-1;if(d<0)return false;n=(n<<4)|uint32_t(d);}return true;}
inline std::string hexNumber(uint32_t n,unsigned width){std::string s(width,'0');for(unsigned i=width;i>0;--i){s[i-1]="0123456789ABCDEF"[n&15];n>>=4;}return s;}
inline bool decodeGenie(std::string s,Cheat& c){if(s.size()==9&&s[4]=='-')s.erase(4,1);if(s.size()!=8)return false;uint32_t packed=0;for(unsigned char x:s){auto d=std::string(genieAlphabet).find(char(std::toupper(x)));if(d==std::string::npos)return false;packed=(packed<<4)|uint32_t(d);}uint32_t a=0;for(unsigned i=0;i<24;++i)a|=((packed>>i)&1u)<<wiring[i];c={a,uint8_t(packed>>24),false};return true;}
inline std::string encodeGenie(uint32_t a,uint8_t v){if(a>0xffffffu)return {};uint32_t packed=uint32_t(v)<<24;for(unsigned i=0;i<24;++i)packed|=((a>>wiring[i])&1u)<<i;std::string out;for(int i=28;i>=0;i-=4){if(i==12)out+='-';out+=genieAlphabet[(packed>>i)&15];}return out;}
// Conservative PAR support: direct writes only to canonical 128 KiB WRAM.
// Other PAR targets (I/O, SRAM, enhancement chips) need explicit semantics.
inline bool decodePar(std::string s,Cheat& c){if(s.size()==9&&(s[6]==':'||s[6]=='='))s.erase(6,1);uint32_t n;if(s.size()!=8||!hexNumber(s,n))return false;uint32_t a=n>>8;if(a<0x7e0000u||a>=0x800000u)return false;c={a,uint8_t(n),true};return true;}
}
