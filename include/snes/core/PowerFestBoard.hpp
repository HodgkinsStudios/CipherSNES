#ifndef SNES_CORE_POWERFESTBOARD_HPP
#define SNES_CORE_POWERFESTBOARD_HPP
#include <array>
#include <vector>
#include <string>
#include "snes/Types.hpp"
namespace snes {
// Experimental MX15001 competition board. A complete four-chip cartridge is
// required; the original chip images are not modified. Explicit opt-in only.
class PowerFestBoard {
    friend class SaveStateManager;
public:
    using Chips = std::array<std::vector<u8>,4>;
    enum class Port { Unmapped, Rom, Ram, Status, Select, DspData, DspStatus };
    bool load(Chips chips, unsigned minutes = 6);
    static bool readManifest(const std::string& path, Chips& chips, std::string& error);
    void reset();
    Port decode(u32 address) const;
    u8 read(u32 address) const;
    void write(u32 address,u8 value);
    void step(unsigned clocks);
    unsigned selected() const { return selected_; }
    unsigned secondsRemaining() const { return static_cast<unsigned>((remaining_ + ClockHz - 1)/ClockHz); }
    static constexpr u64 ClockHz = 21477272;
private:
    Chips chips_{};
    std::array<u8,0x2000> ram_{};
    unsigned minutes_=6, selected_=0;
    u8 status_=0;
    u64 remaining_=0;
    bool loaded_=false;
};
}
#endif
