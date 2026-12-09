#ifndef SNES_CORE_UPD96050_HPP
#define SNES_CORE_UPD96050_HPP

#include <array>
#include <vector>
#include "snes/Types.hpp"

namespace snes {
// Experimental instruction-level NEC uPD96050. Firmware supplied by the caller,
// never embedded. See docs/CP013_CONTROLLER_ST010.md for validation boundaries.
// Intentionally isolated from production cartridge loading until genuine firmware
// and save-state/clock integration are verified.
class Upd96050 {
public:
    static constexpr std::size_t FirmwareSize = 0xd000;
    enum class Endian { Little, Big };
    bool loadFirmware(const std::vector<u8>& bytes, Endian endian = Endian::Little);
    void reset();
    bool tick();
    unsigned advance(unsigned clocks, unsigned masterHz = 21477272, unsigned dspHz = 11000000);
    bool loaded() const { return loaded_; }
    bool faulted() const { return faulted_; }
    u16 pc() const { return pc_; }
    u16 status() const { return sr_; }
    u64 instructions() const { return instructions_; }
    u32 badOpcode() const { return badOpcode_; }
    u8 hostReadData();
    void hostWriteData(u8 value);
    u8 hostReadStatus() const { return static_cast<u8>(sr_ >> 8); }
    // Explicit decoded RAM byte window; the board address aliases are not yet wired.
    u8 ramRead(unsigned address) const;
    void ramWrite(unsigned address, u8 value);
private:
    struct Flags { bool c=false,z=false,ov0=false,ov1=false,s0=false,s1=false; };
    u16 source(unsigned code);
    void destination(unsigned code, u16 value);
    void alu(unsigned code, unsigned acc, u16 p);
    void branch(u32 opcode);
    void transferDone();
    void push(u16 value);
    u16 pop();
    std::array<u32,16384> program_{};
    std::array<u16,2048> data_{};
    std::array<u16,2048> ram_{};
    std::array<u16,8> stack_{};
    std::array<u16,2> acc_{};
    std::array<Flags,2> flags_{};
    u16 pc_=0,dp_=0,rp_=0x3ff,tr_=0,trb_=0,k_=0,l_=0,dr_=0,sr_=0,so_=0;
    unsigned sp_=0;
    u64 instructions_=0, remainder_=0;
    u32 badOpcode_=0;
    bool loaded_=false,faulted_=false;
};
}
#endif
