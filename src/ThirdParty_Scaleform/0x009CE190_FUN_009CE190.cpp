#include "GFxStream.h"

// Keep the loader header's independent logging declarations distinct.
#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#define unk310 unk310; unsigned short FUN_009CE190()
#include "GFxLoadProcess.h"
#undef unk310
#undef _interlockedbittestandreset
#undef _interlockedbittestandset

// Reads a little-endian word from the active stream and consumes its two bytes.
// FUNCTION: 0x009CE190
unsigned short GFxLoadProcess::FUN_009CE190() {
    GFxStream* input = unk310 ? reinterpret_cast<GFxStream*>(unk310) : reinterpret_cast<GFxStream*>(&stream);
    unsigned short value = input->ReadU16();
    return value;
}
