#define unk3C unk3C; bool FUN_00915C40(int count)
#include "GFxStream.h"
#undef unk3C

// Keep the loader header's independent logging declarations distinct.
#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#define GFxLogConstants LoadLogConstants
#define GFxLogBase LoadLogBase
#define unk310 unk310; unsigned short FUN_009CE190()
#include "GFxLoadProcess.h"
#undef unk310
#undef GFxLogBase
#undef GFxLogConstants
#undef _interlockedbittestandreset
#undef _interlockedbittestandset

// Reads a little-endian word from the active stream and consumes its two bytes.
// FUNCTION: 0x009CE190
unsigned short GFxLoadProcess::FUN_009CE190() {
    GFxStream* input = unk310 ? reinterpret_cast<GFxStream*>(unk310) : reinterpret_cast<GFxStream*>(&stream);
    reinterpret_cast<unsigned char*>(&input->unk14)[1] = 0;
    if (input->unk2C - input->unk28 < 2)
        input->FUN_00915C40(2);
    unsigned short value = (reinterpret_cast<const unsigned char*>(input->unk34)[input->unk28 + 1] << 8) | reinterpret_cast<const unsigned char*>(input->unk34)[input->unk28];
    input->unk28 += 2;
    return value;
}
