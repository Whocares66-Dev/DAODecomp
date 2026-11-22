#include "GFxStream.h"  // verified class header (tools/adopt.py)
struct GMatrix2D {
    float m[6];
};

// Operations absent from the shared header; storage comes from GFxStream.
class GFxStreamOperations : public GFxStream {
public:
    void FUN_00915D20();
    bool FUN_00915C40(int);
    void FUN_009162E0(GMatrix2D*);
    void FUN_009164B0(float*);

    __forceinline unsigned char ReadByte() {
        reinterpret_cast<unsigned char*>(&unk14)[1] = 0;
        if (unk2C - unk28 < 1)
            FUN_00915D20();
        return reinterpret_cast<unsigned char*>(unk34)[unk28++];
    }

    __forceinline unsigned short ReadShort() {
        reinterpret_cast<unsigned char*>(&unk14)[1] = 0;
        if (unk2C - unk28 < 2)
            FUN_00915C40(2);
        unsigned short v = (unsigned short)(reinterpret_cast<unsigned char*>(unk34)[unk28 + 1] << 8);
        v |= reinterpret_cast<unsigned char*>(unk34)[unk28];
        unk28 += 2;
        return v;
    }
};

struct FUN_0096EC80_Input {
    char pad0[0x30];
    GFxStream stream;
    char pad68[0x310 - 0x30 - sizeof(GFxStream)];
    GFxStream* other;

    __forceinline GFxStreamOperations* GetStream() {
        return static_cast<GFxStreamOperations*>(other ? other : &stream);
    }
};

void FUN_009D6AF0(GFxStream*, int);

class FUN_0096EC80_Object {
public:
    GMatrix2D matrix;
    float unk18[8];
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
    unsigned flags = input->GetStream()->ReadByte();
    if (!flags)
        return false;

    GFxStreamOperations* stream = input->GetStream();
    unk44 = 0;
    if (flags & 8)
        unk44 = 1;
    if (flags & 4)
        unk44 |= 2;
    if (flags & 2)
        unk44 |= 4;
    if (flags & 1)
        unk44 |= 8;

    unk38 = input->GetStream()->ReadShort();
    unk3C = input->GetStream()->ReadShort();
    stream->FUN_009162E0(&matrix);
    if (type == 0x22)
        stream->FUN_009164B0(unk18);
    if (flags & 0x10)
        FUN_009D6AF0(stream, 0);
    if (flags & 0x20) {
        unsigned char value = stream->ReadByte();
        if (value < 1 || value > 14)
            value = 1;
        unk40 = value;
    } else {
        unk40 = 0;
    }
    return true;
}
