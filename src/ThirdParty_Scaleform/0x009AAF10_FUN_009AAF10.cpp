#include <intrin.h>
class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    bool SetRefCountMode(unsigned);
    virtual ~GRefCountBaseImpl() throw();
    int unk4, unk8, unkC;
};
int** __fastcall FUN_0090F280(int**);
class GFxTextParagraphFormat : public GRefCountBaseImpl {
public:
    int unk10; short unk14, unk16, unk18, unk1A, unk1C; int unk20, unk24; char unk28; short unk2A;
    __forceinline GFxTextParagraphFormat() : unk10(0), unk14(0), unk16(0), unk18(0), unk1A(0), unk1C(0), unk20(0), unk24(0), unk28(0), unk2A(0) {}
    virtual ~GFxTextParagraphFormat() throw();
};
class GFxTextFormat : public GRefCountBaseImpl {
public:
    int* unk10; int* unk14; int unk18, unk1C, unk20; short unk24, unk26; char unk28; short unk2A;
    GFxTextFormat() throw();
    virtual ~GFxTextFormat() throw();
};
// Constructs text and paragraph formatting objects in sequence.
// FUNCTION: 0x009AAF10
GFxTextFormat::GFxTextFormat() throw() {
    FUN_0090F280(&unk10);
    FUN_0090F280(&unk14);
    unk18 = 0; unk1C = 0; _ReadWriteBarrier(); unk20 = 0xff000000;
    unk24 = 0; unk26 = 0; unk28 = 0; unk2A = 0;
    SetRefCountMode(1);
    ((GFxTextParagraphFormat*)(this + 1))->GFxTextParagraphFormat::GFxTextParagraphFormat();
}

