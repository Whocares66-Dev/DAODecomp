#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
int **__fastcall FUN_0090F280(int **);
class GFxTextFormat : public GRefCountBaseImpl
{
  public:
    virtual ~GFxTextFormat() throw();
    int *unk10;
    int *unk14;
    volatile int unk18, unk1C;
    unsigned unk20;
    short unk24, unk26;
    char unk28, pad29;
    short unk2A;
    __forceinline GFxTextFormat() throw()
    {
        FUN_0090F280(&unk10);
        FUN_0090F280(&unk14);
        unk18 = 0;
        unk1C = 0;
        _ReadWriteBarrier();
        unk20 = 0xff000000;
        unk24 = 0;
        unk26 = 0;
        unk28 = 0;
        unk2A = 0;
        SetRefCountMode(1);
    }
};
class GFxTextParagraphFormat : public GRefCountBaseImpl
{
  public:
    virtual ~GFxTextParagraphFormat() throw();
    int unk10;
    short unk14, unk16, unk18, unk1A, unk1C, pad1E;
    int unk20, unk24;
    char unk28, pad29;
    short unk2A;
    __forceinline GFxTextParagraphFormat() throw()
    {
        unk10 = 0;
        unk14 = 0;
        unk16 = 0;
        unk18 = 0;
        unk1A = 0;
        unk1C = 0;
        unk20 = 0;
        unk24 = 0;
        unk28 = 0;
        unk2A = 0;
    }
};
class GFxTextAllocator
{
  public:
    int unk0, unk4, unk8, unkC;
    GFxTextFormat format;
    GFxTextParagraphFormat paragraph;
    GFxTextAllocator(int, int, int, int);
};
// Initializes allocator fields and default text and paragraph formats.
// FUNCTION: 0x00989A30
GFxTextAllocator::GFxTextAllocator(int a, int b, int c, int d) : unk0(a), unk4(b), unk8(c), unkC(d)
{
}
