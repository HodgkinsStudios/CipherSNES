#ifndef SNES_CORE_XBANDBOARD_HPP
#define SNES_CORE_XBANDBOARD_HPP
#include <array>
#include "snes/Types.hpp"
namespace snes {
// Experimental disconnected XBAND board. No external line, inserted cartridge,
// serial-number device or card is synthesized. Unknown ASIC I/O is undriven.
class XBandBoard {
public:
    enum class Port { Undriven, Bios, Ram, Modem, Asic };
    static Port decode(u32 address);
    void reset();
    u8 read(u32 address, u8 openBus) const;
    void write(u32 address, u8 value);
    void step(unsigned clocks);
    // Approximate nominal host-access service interval. Exact RC2324DPL
    // sample clock and handshake latency require hardware validation.
    static constexpr unsigned AccessClocks = 2240;
private:
    struct RamRequest { unsigned remaining=0; u16 control=0,data=0; };
    std::array<u8,32> regs_{};
    std::array<u16,512> xRam_{}, yRam_{};
    std::array<u16,256> xIo_{};
    std::array<RamRequest,2> requests_{};
    unsigned configClocks_=0;
    u8 gpioData_=0,gpioDirection_=0;
    void resetModem();
    void ramRequest(unsigned axis);
    void finishRequest(unsigned axis);
};
}
#endif
