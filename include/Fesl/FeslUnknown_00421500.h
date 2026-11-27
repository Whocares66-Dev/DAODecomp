#pragma once

namespace Fesl {

// Pool header initialized at FESL root +0x3B0 by 0x0042FE80.
// 0x00421500 links the supplied 0x380-byte buffer in 0x1C-byte records.
class FeslUnknown_00421500 {
public:
    explicit FeslUnknown_00421500(unsigned** buffer); // 0x00421500
explicit FeslUnknown_00421500(char* buffer); // 0x004258F0

    void FUN_00421070(char* buffer, unsigned size, unsigned stride,
                     unsigned alignment, int unused); // 0x00421070

private:
    unsigned* first;
    char pad04[4];
    void* begin;
    void* end;
    unsigned stride;
};

} // namespace Fesl
