#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline void SetTextFormatRefCountMode(GRefCountBaseImpl* value) throw() {
    value->SetRefCountMode(1);
}
int** __fastcall FUN_0090F280(int**) throw();
struct GString {
    int* p;
    GString() throw() { FUN_0090F280(&p); }
};
class GFxTextFormat : public GRefCountBaseImpl {
public:
    GString unk10, unk14;
    volatile int unk18, unk1C;
    unsigned unk20;
    unsigned short unk24, unk26;
    unsigned char unk28;
    unsigned short unk2A;
    virtual ~GFxTextFormat() throw();
    GFxTextFormat();
};
// Initializes the text format fields and reference count mode.
// FUNCTION: 0x009255F0
GFxTextFormat::GFxTextFormat() {
    unk18 = 0; unk1C = 0; _ReadWriteBarrier(); unk20 = 0xff000000;
    unk24 = 0; unk26 = 0; unk28 = 0; unk2A = 0;
    SetTextFormatRefCountMode(this);
}

