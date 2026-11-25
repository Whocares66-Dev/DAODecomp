#pragma once
// Fesl::Debug: the FESL debug logger singleton. Init (0x00427580) does nothing when 0x00C1D9E8 is set; otherwise it
// allocates 0x40 bytes through the Fesl::Allocator at 0x00C1D9E0 (virtual slot 7, called with 0x40 and 0; it prints
// "no FESL allocator defined" first when none is set) and constructs it with 0x00422BF0, which stores the vftable
// 0x00AE2F5C at +0, two callbacks at +4 and +8, a 0x400-byte buffer at +0x10 (size at +0x14) and a critical section
// "PlasmaLoggingCrit" at +0x18. GetInstance (0x0041DF60) returns the pointer at 0x00C1D9E8.
// Only the extent is proven here; the vftable slots and members are not modelled.

namespace Fesl {

class Debug {
public:
    static void Init(); // 0x00427580
    static Debug* GetInstance(); // 0x0041DF60

protected:
    unsigned char pad_0000[0x40]; // +0 vftable 0x00AE2F5C
};

typedef char Fesl_Debug_size_0x40[sizeof(Debug) == 0x40 ? 1 : -1];

}
