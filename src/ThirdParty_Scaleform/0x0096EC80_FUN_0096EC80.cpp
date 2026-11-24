#include "GFxStream.h"  // verified class header (tools/adopt.py)
struct FUN_0096EC80_Input {
    char pad0[0x30];
    char stream[0x2b4 - 0x30];
    char pad2b4[0x310 - 0x2b4];
    GFxStream* other;

    __forceinline GFxStream* GetStream() {
        return other ? other : (GFxStream*)stream;
    }
};

void FUN_009D6AF0(GFxStream*, int);

class FUN_0096EC80_Object {
public:
    GRenderer::Matrix matrix;
    GRenderer::Cxform cxform;
    unsigned unk38;
    unsigned short unk3C;
    char pad3E[2];
    unsigned unk40;
    unsigned char unk44;

    bool FUN_0096EC80(FUN_0096EC80_Input*, int);
};

// Reads SWF button record flags, character ID, layer, matrix, optional cxform (tag 0x22), filter list, and blend mode from a stream.
// FUNCTION: 0x0096EC80
bool FUN_0096EC80_Object::FUN_0096EC80(FUN_0096EC80_Input* input, int type) {
    unsigned flags = input->GetStream()->ReadU8();
    if (!flags)
        return false;

    GFxStream* stream = input->GetStream();
    unk44 = 0;
    if (flags & 8)
        unk44 = 1;
    if (flags & 4)
        unk44 |= 2;
    if (flags & 2)
        unk44 |= 4;
    if (flags & 1)
        unk44 |= 8;

    unk38 = input->GetStream()->ReadU16();
    unk3C = input->GetStream()->ReadU16();
    stream->ReadMatrix(&matrix);
    if (type == 0x22)
        stream->ReadCxformRgba(&cxform);
    if (flags & 0x10)
        FUN_009D6AF0(stream, 0);
    if (flags & 0x20) {
        unsigned char value = stream->ReadU8();
        if (value < 1 || value > 14)
            value = 1;
        unk40 = value;
    } else {
        unk40 = 0;
    }
    return true;
}
