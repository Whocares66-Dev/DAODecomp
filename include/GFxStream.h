#pragma once
// Some loader sources import their own GFxLoadProcess into global scope.
// Keep the logging header's unused forward declaration out of that scope.
namespace GFxStreamDetail { class GFxLoadProcess; }
#pragma push_macro("GFxLoadProcess")
#undef GFxLoadProcess
#define GFxLoadProcess GFxStreamDetail::GFxLoadProcess
#include "GFxLogBase.h"
#pragma pop_macro("GFxLoadProcess")
#include <windows.h>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#pragma push_macro("GFxLogBase")
#ifdef GFxLogBase
// The load-process destructor has already included the canonical base in LogHeader.
#undef GFxLogBase
#define GFxLogBase LogHeader::GFxLogBase
#endif
class GFxStream : public GFxLogBase<GFxStream> {
public:
    int unk4, unk8, unkC;
    int* unk10;
    int unk14;
    LONG* unk18;
    int unk1C, unk20, unk24, unk28, unk2C, unk30, unk34, unk38;
    int* unk3C;
    virtual ~GFxStream() throw();
    void FUN_00915BA0(int, int, int) throw();
    unsigned ReadUInt(unsigned bitCount);       // 0x00915F70: the next bitCount bits, most significant first
    int ReadSInt(unsigned bitCount);            // 0x00916080: the same, sign-extended from bit bitCount - 1
    GFxStream(int*, int, int);
    GFxStream(int, int, int, int);
};
#pragma pop_macro("GFxLogBase")



