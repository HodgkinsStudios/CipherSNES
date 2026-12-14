#include "snes/core/Cartridge.hpp"
#include <algorithm>
#include <cctype>
#include <cstring>
#include <fstream>
#include <limits>

namespace snes {

Cartridge::HeaderInfo::HeaderInfo()
    : title(), mapping(MappingUnknown), mapMode(0), cartridgeType(0),
      romSizeCode(0), ramSizeCode(0), regionCode(0), checksum(0),
      complement(0), checksumPairValid(false), inferredMapping(false), inferredRamSize(false), headerOffset(0) {}

Cartridge::Cartridge()
    : loaded_(false), hadCopierHeader_(false), wasInterleaved_(false), ramDirty_(false), path_(), savePathBase_(), fileName_(),
      rom_(), sram_(), header_(), enhancement_(EnhancementNone), obc1Enabled_(false), obc1Base_(0x1C00u),
      obc1Address_(0), obc1Shift_(0), enhancementChip_() {}

void Cartridge::reset() {
    enhancementChip_.rebindRuntime();
    if (eventBoard_) { eventBoard_->reset(); enhancementChip_.reset(); }
    if (st010_) st010_->reset();
    if (xband_) xband_->reset();
    if (obc1Enabled_ && sram_.size() >= 0x2000u) {
        obc1Base_ = (sram_[0x1FF5u] & 1u) ? 0x1800u : 0x1C00u;
        obc1Address_ = static_cast<u8>(sram_[0x1FF6u] & 0x7Fu);
        obc1Shift_ = static_cast<u8>((sram_[0x1FF6u] & 3u) << 1);
    }
}

std::string Cartridge::baseName(const std::string& path) {
    const std::string::size_type slash = path.find_last_of("/\\");
    return slash == std::string::npos ? path : path.substr(slash + 1);
}

Cartridge::HeaderInfo Cartridge::inspectHeader(std::size_t offset, Mapping mapping) const {
    HeaderInfo result;
    result.mapping = mapping;
    result.headerOffset = offset;
    if (offset + 0x40u > rom_.size()) return result;

    for (std::size_t i = 0; i < 21u; ++i) {
        const unsigned char c = rom_[offset + i];
        result.title += (c >= 32 && c <= 126) ? static_cast<char>(c) : ' ';
    }
    while (!result.title.empty() && result.title[result.title.size() - 1] == ' ')
        result.title.erase(result.title.size() - 1);

    result.mapMode = rom_[offset + 0x15u];
    result.cartridgeType = rom_[offset + 0x16u];
    result.romSizeCode = rom_[offset + 0x17u];
    result.ramSizeCode = rom_[offset + 0x18u];
    result.regionCode = rom_[offset + 0x19u];
    result.complement = static_cast<u16>(rom_[offset + 0x1Cu] |
                                         (static_cast<u16>(rom_[offset + 0x1Du]) << 8));
    result.checksum = static_cast<u16>(rom_[offset + 0x1Eu] |
                                       (static_cast<u16>(rom_[offset + 0x1Fu]) << 8));
    result.checksumPairValid = static_cast<u16>(result.checksum ^ result.complement) == 0xFFFFu;
    // Development cartridges and unlicensed software can omit the metadata
    // block altogether. Only treat short repeating fill patterns across the
    // entire 32-byte metadata region as absent; don't reinterpret a real
    // header claiming unsupported silicon. Vectors remain untouched.
    for (std::size_t period = 1; period <= 4; ++period) {
        bool fill = true;
        for (std::size_t i = period; i < 32; ++i)
            if (rom_[offset+i] != rom_[offset+(i%period)]) { fill = false; break; }
        if (fill) { result.inferredMapping = true; break; }
    }
    return result;
}

int Cartridge::scoreHeader(const HeaderInfo& h) const {
    if (h.headerOffset == 0 || h.headerOffset + 0x40u > rom_.size()) return -10000;
    const std::size_t vectorOffset = h.headerOffset + 0x3Cu;
    const u16 resetVector = static_cast<u16>(rom_[vectorOffset] | (static_cast<u16>(rom_[vectorOffset + 1u]) << 8));
    // An erased or low reset vector cannot boot with this mapping. Do not
    // let printable-looking graphics data outweigh an executable candidate.
    if (resetVector < 0x8000u || resetVector == 0xFFFFu) return -10000;
    const std::size_t entry = h.headerOffset - 0x7FC0u + (resetVector & 0x7FFFu);
    if (entry >= rom_.size()) return -10000;
    const u8 op = rom_[entry];
    if (h.inferredMapping) {
        // Conservative boot signature for headerless dumps. Native order
        // wins ties; no speculative interleave detection for absent headers.
        switch (op) {
            case 0x78u: case 0x18u: case 0x5Cu: case 0x4Cu:
            case 0xE2u: case 0xC2u: case 0x9Cu: case 0xD8u:
            case 0x4Bu: case 0xA9u: {
                // A development image may have a completely empty metadata
                // block but a real interrupt-vector table. A superficially
                // valid metadata block elsewhere in program data must not
                // outweigh a complete, executable vector table. Require all
                // eight active non-reset vectors, not merely a boot opcode.
                unsigned valid = 0;
                for (unsigned v : {0x24u,0x26u,0x28u,0x2Au,0x2Eu,0x34u,0x3Au,0x3Eu}) {
                    const u16 target = static_cast<u16>(rom_[h.headerOffset+v] |
                        (static_cast<u16>(rom_[h.headerOffset+v+1u]) << 8));
                    const std::size_t pos = h.headerOffset - 0x7FC0u + (target & 0x7FFFu);
                    if (target >= 0x8000u && target != 0xFFFFu && pos < rom_.size() &&
                        rom_[pos] != 0u && rom_[pos] != 0xFFu && rom_[pos] != 0xDBu) ++valid;
                }
                return valid == 8u ? 68 : 40;
            }
            default: return (h.cartridgeType == 0u && op != 0xFFu && op != 0x00u && op != 0xDBu) ? 12 : -10000;
        }
    }
    int score = 0;
    if (h.checksumPairValid) score += 16;
    if (!h.title.empty()) score += 2;
    // Keep the established ranking of non-fill metadata. Prototype titles
    // may contain arbitrary bytes and are not necessarily ASCII.
    score += static_cast<int>(h.title.size());

    const u8 mode = static_cast<u8>(h.mapMode & 0x2Fu);
    const bool modeMatches =
        (h.mapping == MappingLoROM && (mode == 0x20u || mode == 0x22u || mode == 0x23u)) ||
        (h.mapping == MappingHiROM && mode == 0x21u) ||
        (h.mapping == MappingExHiROM && mode == 0x25u);
    if (modeMatches) score += h.mapping == MappingExHiROM ? 10 : 8;
    // A long, printable-looking string may be accidental code/data. When
    // the map byte disagrees with the location AND checksum metadata is
    // absent, do not let the padded title outweigh an executable header.
    else if (!h.checksumPairValid) score -= 12;
    switch (op) {
        case 0x78u: case 0x18u: case 0x38u: case 0x5Cu: case 0x4Cu:
        case 0xC2u: case 0xE2u: case 0xD8u: score += 8; break;
        default: break;
    }
    if (h.romSizeCode >= 8u && h.romSizeCode <= 0x0Eu) score += 2;
    if (h.ramSizeCode <= 0x0Du) score += 1;
    if (h.regionCode <= 0x14u) score += 1;

    score += 8;
    // Strongly penalize headers that point into erased or padding data.
    if (op == 0xFFu || op == 0x00u || op == 0xDBu) score -= 8;
    return score;
}

Cartridge::Enhancement Cartridge::detectEnhancement() const {
    const u8 map = static_cast<u8>(header_.mapMode & 0x3Fu);
    const u8 type = header_.cartridgeType;

    // These combinations follow the internal ROM-header conventions used by
    // commercial SNES software.  Detection is intentionally conservative: a
    // known unsupported processor is rejected instead of being mis-mapped as
    // a normal LoROM/HiROM cartridge and producing an unexplained black screen.
    // XBND is the published extended hardware identifier for the XBAND BIOS.
    // Its nominal HiROM type 02 does not describe the modem board's decoder.
    if (!header_.inferredMapping && header_.checksumPairValid &&
        header_.mapping == MappingHiROM && type == 2 && rom_.size() == 0x100000 &&
        header_.headerOffset >= 16 && rom_[header_.headerOffset+0x1a] == 0x33 &&
        std::memcmp(rom_.data()+header_.headerOffset-14,"XBND",4)==0)
        return EnhancementXBand;
    if (type == 0x25u) return EnhancementOBC1;
    if (map == 0x23u || type == 0x34u || type == 0x35u) return EnhancementSA1;
    if (map == 0x22u || type == 0x13u || type == 0x14u || type == 0x15u || type == 0x1Au)
        return EnhancementSuperFX;
    if (map == 0x32u || type == 0x43u || type == 0x45u) return EnhancementSDD1;
    if (type == 0xF5u) return EnhancementSPC7110;
    if (type == 0xF9u) return EnhancementSPC7110RTC;
    if (type == 0x55u) return EnhancementSRTC;
    if (type == 0xF3u) return EnhancementCX4;
    if (type == 0xF6u) return EnhancementSETA;

    // Standard DSP cartridge types occupy the $0x family with a low nibble of
    // three or greater.  This is the same broad header test used by mature
    // emulators before selecting the individual DSP memory map.
    if ((type & 0xF0u) == 0x00u && (type & 0x0Fu) >= 3u) return EnhancementDSP;

    // Broadcast/Satellaview memory packs use non-standard maps and cannot be
    // executed by the normal fixed-ROM mapper.
    if ((header_.mapMode & 0xEFu) == 0x20u && header_.title.find("BS") == 0u)
        return EnhancementBSX;

    // $Fx types are reserved for special hardware.  Known plain carts do not
    // use this range, so fail clearly rather than guessing a map.
    if ((type & 0xF0u) == 0xF0u) return EnhancementUnknown;
    return EnhancementNone;
}

bool Cartridge::loadFromFile(const std::string& path, std::string& error, const std::string& savePathBase) {
    error.clear();
    std::ifstream input(path.c_str(), std::ios::binary);
    if (!input) {
        error = "Could not open the selected ROM file.";
        return false;
    }

    input.seekg(0, std::ios::end);
    const std::streamoff end = input.tellg();
    if (end <= 0) {
        error = "The selected ROM file is empty.";
        return false;
    }
    if (static_cast<unsigned long long>(end) > 128ull * 1024ull * 1024ull) {
        error = "The selected file is larger than the 128 MiB safety limit.";
        return false;
    }
    input.seekg(0, std::ios::beg);

    std::vector<u8> raw(static_cast<std::size_t>(end));
    input.read(reinterpret_cast<char*>(&raw[0]), static_cast<std::streamsize>(raw.size()));
    if (!input) {
        error = "The ROM file could not be read completely.";
        return false;
    }

    hadCopierHeader_ = raw.size() > 512u && (raw.size() % 0x8000u) == 512u;
    wasInterleaved_ = false;
    if (hadCopierHeader_) rom_.assign(raw.begin() + 512, raw.end());
    else rom_.swap(raw);

    HeaderInfo candidates[3];
    candidates[0] = inspectHeader(0x7FC0u, MappingLoROM);
    candidates[1] = inspectHeader(0xFFC0u, MappingHiROM);
    candidates[2] = inspectHeader(0x40FFC0u, MappingExHiROM);

    int bestScore = std::numeric_limits<int>::min();
    int bestIndex = -1;
    for (int i = 0; i < 3; ++i) {
        const int score = scoreHeader(candidates[i]);
        if (score > bestScore) {
            bestScore = score;
            bestIndex = i;
        }
    }
    HeaderInfo bestHeader = bestIndex >= 0 ? candidates[bestIndex] : HeaderInfo();

    // Some old SMC/Game Doctor dumps store the two 32 KiB halves of every
    // 64 KiB group in an interleaved order.  Try the standard Type-1 layout
    // only when it produces a substantially more credible internal header.
    if (rom_.size() >= 0x10000u && (rom_.size() % 0x10000u) == 0u && rom_.size() <= 0x1000000u) {
        const std::vector<u8> original = rom_;
        const std::size_t groups = rom_.size() / 0x10000u;
        std::vector<u8> deinterleaved(rom_.size());
        for (std::size_t group = 0; group < groups; ++group) {
            const std::size_t lowerSource = group * 0x8000u;
            const std::size_t upperSource = (groups + group) * 0x8000u;
            std::copy(original.begin() + upperSource, original.begin() + upperSource + 0x8000u,
                      deinterleaved.begin() + group * 0x10000u);
            std::copy(original.begin() + lowerSource, original.begin() + lowerSource + 0x8000u,
                      deinterleaved.begin() + group * 0x10000u + 0x8000u);
        }
        rom_.swap(deinterleaved);
        HeaderInfo interleavedCandidates[3];
        interleavedCandidates[0] = inspectHeader(0x7FC0u, MappingLoROM);
        interleavedCandidates[1] = inspectHeader(0xFFC0u, MappingHiROM);
        interleavedCandidates[2] = inspectHeader(0x40FFC0u, MappingExHiROM);
        int deinterleavedScore = std::numeric_limits<int>::min();
        int deinterleavedIndex = -1;
        for (int i = 0; i < 3; ++i) {
            const int score = scoreHeader(interleavedCandidates[i]);
            if (score > deinterleavedScore) {
                deinterleavedScore = score;
                deinterleavedIndex = i;
            }
        }
        if (deinterleavedIndex >= 0 && !interleavedCandidates[deinterleavedIndex].inferredMapping && deinterleavedScore >= bestScore + 8) {
            bestScore = deinterleavedScore;
            bestHeader = interleavedCandidates[deinterleavedIndex];
            wasInterleaved_ = true;
        } else {
            rom_ = original;
        }
    }

    // Small accessory boot ROMs can be physically mirrored into bank 00.
    // Keep the original bytes and decode the reset vector via that mirror.
    if (bestScore < 0 && (rom_.size() == 0x2000u || rom_.size() == 0x4000u)) {
        const std::size_t mask = rom_.size() - 1u;
        const u16 vector = static_cast<u16>(rom_[0x7FFCu & mask] | (rom_[0x7FFDu & mask] << 8));
        if (vector >= 0x8000u && vector != 0xFFFFu && rom_[vector & mask] == 0x78u) {
            bestHeader = HeaderInfo();
            bestHeader.mapping = MappingLoROM;
            bestHeader.inferredMapping = true;
            bestHeader.headerOffset = 0x7FC0u & mask;
            bestScore = 12;
        }
    }
    header_ = bestHeader;
    if (bestScore < 0) {
        error = "No credible SNES header/reset vector combination was found.";
        unload();
        return false;
    }
    if (header_.inferredMapping) {
        // Default to ordinary ROM-only hardware for this explicitly inferred
        // development mapping. Do not interpret fill bytes as chip IDs or SRAM.
        header_.title.clear();
        header_.mapMode = header_.mapping == MappingLoROM ? 0x20u : (header_.mapping == MappingHiROM ? 0x21u : 0x25u);
        header_.cartridgeType = 0;
        header_.ramSizeCode = 0;
        header_.romSizeCode = 0;
        header_.regionCode = 0;
        header_.checksumPairValid = false;
    }

    path_ = path;
    savePathBase_ = savePathBase;
    fileName_ = baseName(path);
    loaded_ = true;
    ramDirty_ = false;
    enhancement_ = detectEnhancement();
    obc1Enabled_ = enhancement_ == EnhancementOBC1;
    EnhancementChip::Kind chipKind = EnhancementChip::None;
    if (enhancement_ == EnhancementDSP) chipKind = EnhancementChip::DSP;
    else if (enhancement_ == EnhancementSuperFX) chipKind = EnhancementChip::SuperFX;
    else if (enhancement_ == EnhancementSA1) chipKind = EnhancementChip::SA1;
    else if (enhancement_ == EnhancementCX4) chipKind = EnhancementChip::CX4;
    else if (enhancement_ == EnhancementSDD1) chipKind = EnhancementChip::SDD1;
    else if (enhancement_ == EnhancementSPC7110) chipKind = EnhancementChip::SPC7110;
    else if (enhancement_ == EnhancementSPC7110RTC) chipKind = EnhancementChip::SPC7110RTC;
    enhancementChip_.configure(chipKind, header_.mapMode, header_.cartridgeType,
                               header_.title, rom_.size(), sram_.size());

    if (enhancement_ == EnhancementSETA && header_.mapping == MappingLoROM &&
        header_.headerOffset >= 1 && rom_[header_.headerOffset - 1] == 1) {
        // Explicit board selection by sidecar name, never a title-specific patch.
        // Packed 24-bit program + 16-bit data, both little-endian.
        std::ifstream firmware(path + ".st010.rom", std::ios::binary | std::ios::ate);
        if (!firmware || firmware.tellg() != static_cast<std::streamoff>(Upd96050::FirmwareSize)) {
            error = "ST010/ST011 board requires an explicitly supplied 53248-byte little-endian ST010 firmware sidecar (<ROM path>.st010.rom). ST011 is not supported.";
            unload(); return false;
        }
        std::vector<u8> bytes(Upd96050::FirmwareSize);
        firmware.seekg(0);
        if (!firmware.read(reinterpret_cast<char*>(bytes.data()), bytes.size())) {
            error = "Incomplete ST010 firmware read."; unload(); return false;
        }
        st010_.emplace();
        if (!st010_->loadFirmware(bytes)) {
            error = "Invalid ST010 firmware image."; unload(); return false;
        }
    }

    if (!enhancementSupported()) {
        error = std::string("This ROM requires the ") + enhancementName() +
                " cartridge processor, which is not implemented in this build. "
                "Earlier builds treated it as plain LoROM/HiROM and usually displayed a permanent black screen.";
        unload();
        return false;
    }

    const u16 vector = resetVector();
    if (vector < 0x8000u || vector == 0xFFFFu) {
        error = "The selected file does not contain a valid SNES reset vector. It may be interleaved, corrupted, or not an SNES ROM.";
        unload();
        return false;
    }

    std::size_t ramSize = 0;
    if (header_.ramSizeCode != 0 && header_.ramSizeCode < 16)
        ramSize = static_cast<std::size_t>(1024u) << header_.ramSizeCode;
    // Cartridge type explicitly declares ordinary SRAM, but an invalid
    // capacity exponent cannot describe a physical SRAM device. Model the
    // minimum standard 16-kbit SRAM board in this ambiguous case. Preserve
    // raw metadata; never infer RAM from a ROM-only or uncertain header.
    if (header_.ramSizeCode >= 16 && !header_.inferredMapping &&
        header_.checksumPairValid && enhancement_ == EnhancementNone &&
        (header_.cartridgeType == 1 || header_.cartridgeType == 2)) {
        ramSize = 2048;
        header_.inferredRamSize = true;
    }
    if (ramSize > 2u * MiB) ramSize = 2u * MiB;
    if (obc1Enabled_ && ramSize < 0x2000u) ramSize = 0x2000u;
    if (enhancement_ == EnhancementXBand) { ramSize = 0x10000; xband_.emplace(); }
    if (st010_) ramSize = 0; // the processor owns its 4 KiB battery RAM
    sram_.assign(ramSize, 0xFFu);
    enhancementChip_.configure(chipKind, header_.mapMode, header_.cartridgeType,
                               header_.title, rom_.size(), sram_.size());
    loadRamFile();
    if (st010_) {
        // A truncated battery file is not a partially initialized DSP RAM.
        std::ifstream input(ramPath(), std::ios::binary | std::ios::ate);
        if (input && input.tellg() == 0x1000) {
            std::array<u8,0x1000> bytes{}; input.seekg(0);
            if (input.read(reinterpret_cast<char*>(bytes.data()), bytes.size()))
                for (unsigned i=0;i<bytes.size();++i) st010_->ramWrite(i,bytes[i]);
        }
    }
    loadRtcFile();
    reset();
    return true;
}

bool Cartridge::loadPowerFest(PowerFestBoard::Chips chips, std::string& error, unsigned minutes) {
    PowerFestBoard candidate;
    std::vector<u8> identityImage;
    for(const auto& chip:chips) identityImage.insert(identityImage.end(),chip.begin(),chip.end());
    if(!candidate.load(std::move(chips),minutes)) {
        error="PowerFest requires four correctly sized chip images and a valid scoring reset vector (3–18 minutes).";
        return false;
    }
    unload();
    eventBoard_=std::move(candidate);
    rom_=std::move(identityImage);
    header_.mapping=MappingLoROM; header_.title="PowerFest '94 (experimental)"; header_.mapMode=0x20;
    path_=fileName_="PowerFest '94 (four-chip board)";
    loaded_=true; enhancement_=EnhancementPowerFest;
    // Reuse the existing command engine's separate data/status port logic.
    // Actual event-board port decoding is handled by PowerFestBoard.
    enhancementChip_.configure(EnhancementChip::DSP,0x20,5,"",0x180000,0);
    reset(); error.clear(); return true;
}

std::size_t Cartridge::mirrorRomAddress(std::size_t address) const {
    if (rom_.empty()) return 0;
    if ((rom_.size() & (rom_.size() - 1u)) == 0u) return address & (rom_.size() - 1u);
    return address % rom_.size();
}

bool Cartridge::decodeRomAddress(u32 address, std::size_t& romAddress) const {
    if (!loaded_ || rom_.empty()) return false;
    const u8 bank = static_cast<u8>(address >> 16);
    const u16 offset = static_cast<u16>(address);

    switch (header_.mapping) {
        case MappingHiROM:
            if ((bank >= 0x40u && bank <= 0x7Du) || bank >= 0xC0u) {
                romAddress = (static_cast<std::size_t>(bank & 0x3Fu) << 16) | offset;
                romAddress = mirrorRomAddress(romAddress);
                return true;
            }
            if (((bank <= 0x3Fu) || (bank >= 0x80u && bank <= 0xBFu)) && offset >= 0x8000u) {
                romAddress = (static_cast<std::size_t>(bank & 0x3Fu) << 16) | offset;
                romAddress = mirrorRomAddress(romAddress);
                return true;
            }
            break;
        case MappingExHiROM:
            if (bank >= 0xC0u) {
                romAddress = (static_cast<std::size_t>(bank & 0x3Fu) << 16) | offset;
                romAddress = mirrorRomAddress(romAddress);
                return true;
            }
            if (bank >= 0x40u && bank <= 0x7Du) {
                romAddress = 0x400000u + (static_cast<std::size_t>(bank & 0x3Fu) << 16) + offset;
                romAddress = mirrorRomAddress(romAddress);
                return true;
            }
            if (((bank <= 0x3Fu) || (bank >= 0x80u && bank <= 0xBFu)) && offset >= 0x8000u) {
                romAddress = (static_cast<std::size_t>(bank & 0x3Fu) << 16) | offset;
                romAddress = mirrorRomAddress(romAddress);
                return true;
            }
            break;
        case MappingUnknown:
        case MappingLoROM:
        default:
            if (offset >= 0x8000u || (bank >= 0x40u && bank <= 0x7Du) || bank >= 0xC0u) {
                romAddress = (static_cast<std::size_t>(bank & 0x7Fu) << 15) | (offset & 0x7FFFu);
                romAddress = mirrorRomAddress(romAddress);
                return true;
            }
            break;
    }
    return false;
}

bool Cartridge::decodeSramAddress(u32 address, std::size_t& ramAddress) const {
    // SA-1 SRAM is exclusively decoded by the enhancement chip's shared
    // BW-RAM windows. Generic LoROM $70-$7D/$F0-$FF SRAM must not alias it.
    if (enhancement_ == EnhancementSA1 || sram_.empty()) return false;
    const u8 bank = static_cast<u8>(address >> 16);
    const u16 offset = static_cast<u16>(address);

    if (header_.mapping == MappingHiROM || header_.mapping == MappingExHiROM) {
        if (((bank >= 0x20u && bank <= 0x3Fu) || (bank >= 0xA0u && bank <= 0xBFu)) &&
            offset >= 0x6000u && offset <= 0x7FFFu) {
            ramAddress = (static_cast<std::size_t>(bank & 0x1Fu) << 13) | (offset & 0x1FFFu);
            ramAddress %= sram_.size();
            return true;
        }
    } else {
        if (((bank >= 0x70u && bank <= 0x7Du) || bank >= 0xF0u) && offset <= 0x7FFFu) {
            ramAddress = (static_cast<std::size_t>(bank & 0x0Fu) << 15) | offset;
            ramAddress %= sram_.size();
            return true;
        }
        if (((bank <= 0x3Fu) || (bank >= 0x80u && bank <= 0xBFu)) &&
            offset >= 0x6000u && offset <= 0x7FFFu) {
            ramAddress = (static_cast<std::size_t>(bank & 0x0Fu) << 13) | (offset & 0x1FFFu);
            ramAddress %= sram_.size();
            return true;
        }
    }
    return false;
}

u8 Cartridge::readObc1(std::size_t address) const {
    address &= 0x1FFFu;
    if (address >= 0x1FF0u && address <= 0x1FF3u)
        return sram_[(obc1Base_ + static_cast<u16>(obc1Address_) * 4u + (address - 0x1FF0u)) & 0x1FFFu];
    if (address == 0x1FF4u)
        return sram_[(obc1Base_ + (obc1Address_ >> 2) + 0x200u) & 0x1FFFu];
    return sram_[address];
}

void Cartridge::writeObc1(std::size_t address, u8 value) {
    address &= 0x1FFFu;
    std::size_t target = address;
    if (address >= 0x1FF0u && address <= 0x1FF3u) {
        target = (obc1Base_ + static_cast<u16>(obc1Address_) * 4u + (address - 0x1FF0u)) & 0x1FFFu;
    } else if (address == 0x1FF4u) {
        target = (obc1Base_ + (obc1Address_ >> 2) + 0x200u) & 0x1FFFu;
        const u8 mask = static_cast<u8>(3u << obc1Shift_);
        value = static_cast<u8>((sram_[target] & ~mask) | ((value & 3u) << obc1Shift_));
    } else if (address == 0x1FF5u) {
        obc1Base_ = (value & 1u) ? 0x1800u : 0x1C00u;
    } else if (address == 0x1FF6u) {
        obc1Address_ = static_cast<u8>(value & 0x7Fu);
        obc1Shift_ = static_cast<u8>((value & 3u) << 1);
    }
    if (sram_[target] != value) {
        sram_[target] = value;
        ramDirty_ = true;
    }
}

u8 Cartridge::read(u32 address, u8 openBus) const {
    if(enhancement_==EnhancementXBand) {
        switch(XBandBoard::decode(address)) {
            case XBandBoard::Port::Bios:return rom_[address&0xfffff];
            case XBandBoard::Port::Ram:return sram_[address&0xffff];
            default:return xband_?xband_->read(address,openBus):openBus;
        }
    }
    if(eventBoard_) {
        const auto port=eventBoard_->decode(address);
        if(port==PowerFestBoard::Port::DspData||port==PowerFestBoard::Port::DspStatus) {
            u8 value=0xff;
            enhancementChip_.read(port==PowerFestBoard::Port::DspData?0x600000:0x604000,rom_,const_cast<std::vector<u8>&>(sram_),value);
            return value;
        }
        return eventBoard_->read(address);
    }
    if (st010_) {
        const unsigned bank=(address>>16)&0x7f, offset=address&0xffff;
        if (bank>=0x60 && bank<=0x67 && offset<0x4000)
            return (offset&1) ? st010_->hostReadStatus() : st010_->hostReadData();
        if (bank>=0x68 && bank<=0x6f && offset<0x8000) return st010_->ramRead(offset);
        if (offset<0x8000 || (address>>16)==0x7e || (address>>16)==0x7f) return 0xff;
        return rom_[mirrorRomAddress((std::size_t(bank)<<15)|(offset&0x7fff))];
    }
    // Retail SA-1 register readback is asymmetric: the S-CPU can read
    // SFR ($2300); the remaining $2200-$23ff window is undriven on its
    // bus. The embedded SA-1 CPU uses its separate register access path.
    if (enhancement_ == EnhancementSA1 && ((address >> 16) & 0x7fu) < 0x40u &&
        (address & 0xffffu) >= 0x2200u && (address & 0xffffu) <= 0x23ffu &&
        (address & 0xffffu) != 0x2300u) return openBus;
    u8 chipValue = 0xFFu;
    if (enhancementChip_.read(address, rom_, const_cast<std::vector<u8>&>(sram_), chipValue))
        return chipValue;
    std::size_t decoded = 0;
    if (decodeSramAddress(address, decoded)) return obc1Enabled_ ? readObc1(decoded) : sram_[decoded];
    if (enhancementChip_.mapRomAddress(address, rom_.size(), decoded)) return rom_[decoded];
    if (decodeRomAddress(address, decoded)) return rom_[decoded];
    return 0xFFu;
}

void Cartridge::write(u32 address, u8 value) {
    if(enhancement_==EnhancementXBand) {
        if(XBandBoard::decode(address)==XBandBoard::Port::Ram && sram_[address&0xffff]!=value) {
            sram_[address&0xffff]=value; ramDirty_=true;
        }
        if(xband_)xband_->write(address,value);
        return;
    }
    if(eventBoard_) {
        const auto port=eventBoard_->decode(address);
        if(port==PowerFestBoard::Port::DspData)
            enhancementChip_.write(0x600000,value,rom_,sram_,ramDirty_);
        else eventBoard_->write(address,value);
        return;
    }
    if (st010_) {
        const unsigned bank=(address>>16)&0x7f, offset=address&0xffff;
        if (bank>=0x60 && bank<=0x67 && offset<0x4000 && !(offset&1)) st010_->hostWriteData(value);
        if (bank>=0x68 && bank<=0x6f && offset<0x8000) { st010_->ramWrite(offset,value); ramDirty_=true; }
        return;
    }
    if (enhancementChip_.write(address, value, rom_, sram_, ramDirty_)) return;
    std::size_t decoded = 0;
    if (decodeSramAddress(address, decoded)) {
        if (obc1Enabled_) { writeObc1(decoded, value); return; }
        if (sram_[decoded] != value) {
            sram_[decoded] = value;
            ramDirty_ = true;
        }
    }
}

void Cartridge::step(unsigned masterClocks) {
    if(eventBoard_) eventBoard_->step(masterClocks);
    if(xband_)xband_->step(masterClocks);
    if(st010_ && st010_->advance(masterClocks,isPal()?21281370u:21477272u,11000000u)) ramDirty_=true;
    enhancementChip_.step(masterClocks, rom_, sram_, ramDirty_);
}

void Cartridge::beginDma(unsigned channel,u32 sourceAddress,unsigned length){
    enhancementChip_.beginDma(channel,sourceAddress,length);
}

void Cartridge::endDma(unsigned channel){enhancementChip_.endDma(channel);}
bool Cartridge::enhancementIrqPending() const{return enhancementChip_.irqPending();}
unsigned Cartridge::enhancementCpuTraceCount() const{return enhancementChip_.secondaryCpuTraceCount();}
const CPU65816::InstructionTrace& Cartridge::enhancementCpuTrace(unsigned index) const{return enhancementChip_.secondaryCpuTrace(index);}
unsigned Cartridge::enhancementSuperFxTraceCount() const{return enhancementChip_.superFxTraceCount();}
u32 Cartridge::enhancementSuperFxTraceAddress(unsigned index) const{return enhancementChip_.superFxTraceAddress(index);}
u8 Cartridge::enhancementSuperFxTraceOpcode(unsigned index) const{return enhancementChip_.superFxTraceOpcode(index);}
u8 Cartridge::enhancementDiagnosticRegister(unsigned index) const{return enhancementChip_.diagnosticRegister(index);}

std::string Cartridge::ramPath() const {
    if (!savePathBase_.empty()) return savePathBase_ + ".srm";
    if (path_.empty()) return std::string();
    const std::string::size_type dot = path_.find_last_of('.');
    const std::string::size_type slash = path_.find_last_of("/\\");
    if (dot != std::string::npos && (slash == std::string::npos || dot > slash))
        return path_.substr(0, dot) + ".srm";
    return path_ + ".srm";
}

std::string Cartridge::rtcPath() const{
    if (!savePathBase_.empty()) return savePathBase_ + ".rtc";
    if(path_.empty())return std::string();
    const std::string::size_type dot=path_.find_last_of('.');
    const std::string::size_type slash=path_.find_last_of("/\\");
    if(dot!=std::string::npos&&(slash==std::string::npos||dot>slash))return path_.substr(0,dot)+".rtc";
    return path_+".rtc";
}

void Cartridge::loadRamFile() {
    if (sram_.empty()) return;
    std::ifstream input(ramPath().c_str(), std::ios::binary);
    if (!input) return;
    input.read(reinterpret_cast<char*>(&sram_[0]), static_cast<std::streamsize>(sram_.size()));
    ramDirty_ = false;
}

void Cartridge::loadRtcFile(){
    std::vector<u8> state;
    if(!enhancementChip_.exportRtcState(state))return;
    std::ifstream input(rtcPath().c_str(),std::ios::binary);
    if(!input)return;
    char magic[8];input.read(magic,8);
    if(!input||std::memcmp(magic,"S711RTC1",8)!=0)return;
    state.assign(24u,0);input.read(reinterpret_cast<char*>(&state[0]),24);
    if(input)enhancementChip_.importRtcState(state);
}

bool Cartridge::saveRtcFile(std::string& error) const{
    std::vector<u8> state;
    if(!enhancementChip_.exportRtcState(state))return true;
    std::ofstream output(rtcPath().c_str(),std::ios::binary|std::ios::trunc);
    if(!output){error="Could not create the SPC7110 RTC state file.";return false;}
    output.write("S711RTC1",8);output.write(reinterpret_cast<const char*>(&state[0]),static_cast<std::streamsize>(state.size()));
    if(!output){error="Could not write the complete SPC7110 RTC state file.";return false;}
    return true;
}

bool Cartridge::saveRam(std::string& error) const {
    error.clear();
    if(!loaded_)return true;
    if(!saveRtcFile(error))return false;
    if(st010_) {
        std::array<u8,0x1000> bytes{};
        for(unsigned i=0;i<bytes.size();++i) bytes[i]=st010_->ramRead(i);
        std::ofstream output(ramPath(),std::ios::binary|std::ios::trunc);
        if(!output || !output.write(reinterpret_cast<const char*>(bytes.data()),bytes.size())) {
            error="Could not write ST010 battery RAM."; return false;
        }
        return true;
    }
    if(sram_.empty())return true;
    std::ofstream output(ramPath().c_str(), std::ios::binary | std::ios::trunc);
    if (!output) {
        error = "Could not create the cartridge save-RAM file.";
        return false;
    }
    output.write(reinterpret_cast<const char*>(&sram_[0]), static_cast<std::streamsize>(sram_.size()));
    if (!output) {
        error = "Could not write the complete cartridge save-RAM file.";
        return false;
    }
    return true;
}

void Cartridge::unload() {
    if (loaded_ && (ramDirty_ || enhancement_==EnhancementSPC7110RTC)) {
        std::string ignored;
        saveRam(ignored);
    }
    eventBoard_.reset();
    st010_.reset();
    xband_.reset();
    loaded_ = false;
    hadCopierHeader_ = false;
    wasInterleaved_ = false;
    ramDirty_ = false;
    path_.clear();
    savePathBase_.clear();
    fileName_.clear();
    rom_.clear();
    sram_.clear();
    header_ = HeaderInfo();
    enhancement_ = EnhancementNone;
    obc1Enabled_ = false;
    obc1Base_ = 0x1C00u;
    obc1Address_ = 0;
    obc1Shift_ = 0;
    enhancementChip_.configure(EnhancementChip::None, 0, 0, std::string(), 0, 0);
}

bool Cartridge::loaded() const { return loaded_; }
const std::string& Cartridge::path() const { return path_; }
const std::string& Cartridge::fileName() const { return fileName_; }
const std::vector<u8>& Cartridge::rom() const { return rom_; }
const std::vector<u8>& Cartridge::sram() const { return sram_; }
const Cartridge::HeaderInfo& Cartridge::header() const { return header_; }
bool Cartridge::hadCopierHeader() const { return hadCopierHeader_; }
bool Cartridge::wasInterleaved() const { return wasInterleaved_; }
bool Cartridge::hasObc1() const { return obc1Enabled_; }
Cartridge::Enhancement Cartridge::enhancement() const { return enhancement_; }
Cartridge::Capability Cartridge::enhancementCapability() const {
    switch (enhancement_) {
        case EnhancementNone:
        case EnhancementOBC1:
            return CapabilityCommercialReady;
        case EnhancementDSP:
        case EnhancementCX4:
            return CapabilityPartialGameplay;
        case EnhancementPowerFest:
        case EnhancementXBand:
        case EnhancementSuperFX:
        case EnhancementSA1:
            return CapabilityExperimentalBootOnly;
        case EnhancementSDD1:
        case EnhancementSPC7110:
        case EnhancementSPC7110RTC:
            return CapabilityPartialGameplay;
        case EnhancementSETA: return st010_ ? CapabilityExperimentalBootOnly : CapabilityUnsupported;
        case EnhancementSRTC:
        case EnhancementBSX:
        case EnhancementUnknown:
        default:
            return CapabilityUnsupported;
    }
}
bool Cartridge::enhancementSupported() const {
    // Kept for source compatibility with older callers.  New code should use
    // enhancementCapability() so experimental register paths are not mistaken
    // for completed commercial support.
    return enhancementCapability() != CapabilityUnsupported;
}
const char* Cartridge::enhancementName() const {
    switch (enhancement_) {
        case EnhancementNone: return "None";
        case EnhancementOBC1: return "OBC-1";
        case EnhancementDSP: return "DSP-1/2/3/4";
        case EnhancementSuperFX: return "Super FX";
        case EnhancementSA1: return "SA-1";
        case EnhancementCX4: return "CX4";
        case EnhancementSDD1: return "S-DD1";
        case EnhancementSPC7110: return "SPC7110";
        case EnhancementSPC7110RTC: return "SPC7110 + RTC";
        case EnhancementSRTC: return "S-RTC";
        case EnhancementSETA: return "ST010/011/018";
        case EnhancementBSX: return "BS-X/Satellaview";
        case EnhancementXBand: return "XBAND modem board";
        case EnhancementPowerFest: return "MX15001 event board";
        default: return "unknown enhancement hardware";
    }
}

const char* Cartridge::enhancementCapabilityName() const {
    switch (enhancementCapability()) {
        case CapabilityCommercialReady: return "CommercialReady";
        case CapabilityPartialGameplay: return "PartialGameplay";
        case CapabilityExperimentalBootOnly: return "ExperimentalBootOnly";
        default: return "Unsupported";
    }
}

const char* Cartridge::enhancementImplementationStatus() const {
    if (enhancement_==EnhancementXBand) return "Experimental BIOS/SRAM decoding and disconnected modem RAM/configuration interface; ASIC, line, passthrough and states incomplete";
    if (st010_) return "Experimental firmware-driven ST010 board; no save-state support; real firmware execution unverified";
    if (enhancement_ == EnhancementPowerFest) return "Experimental four-chip mapping, timer and HLE DSP1; event v25 state support";
    if (enhancement_ == EnhancementOBC1) return "OBC-1 complete register/RAM mapping";
    return enhancementChip_.implementationStatus();
}

u64 Cartridge::enhancementOperations() const { return st010_ ? st010_->instructions() : enhancementChip_.operations(); }

u16 Cartridge::resetVector() const {
    if (!loaded_) return 0;
    const u8 low = read(0x00FFFCu);
    const u8 high = read(0x00FFFDu);
    return static_cast<u16>(low | (static_cast<u16>(high) << 8));
}

bool Cartridge::isPal() const {
    // Standard destination codes 2 through 12 are PAL territories. Korea
    // and the remaining common codes use NTSC timing.
    return header_.regionCode >= 2u && header_.regionCode <= 12u;
}

const char* mappingName(Cartridge::Mapping mapping) {
    switch (mapping) {
        case Cartridge::MappingLoROM: return "LoROM";
        case Cartridge::MappingHiROM: return "HiROM";
        case Cartridge::MappingExHiROM: return "ExHiROM";
        default: return "Unknown";
    }
}

} // namespace snes
