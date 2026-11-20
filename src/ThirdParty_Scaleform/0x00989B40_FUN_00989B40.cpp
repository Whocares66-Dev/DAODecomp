#include <intrin.h>
struct GRefCountBaseImpl {
    virtual ~GRefCountBaseImpl() throw();
    char pad[12];
    GRefCountBaseImpl() throw();
    bool SetRefCountMode(unsigned int) throw();
};
int** __fastcall FUN_0090F280(int**) throw();
struct GFxTextFormat : GRefCountBaseImpl {
    virtual ~GFxTextFormat() throw();
    int* unk10; int* unk14; volatile int unk18, unk1C; int unk20;
    short unk24, unk26; char unk28, pad29; short unk2A;
    __forceinline GFxTextFormat() : GRefCountBaseImpl() {
        FUN_0090F280(&unk10); FUN_0090F280(&unk14);
        unk18 = 0; unk1C = 0; _ReadWriteBarrier(); unk20 = 0xff000000;
        unk24 = 0; unk26 = 0; unk28 = 0; unk2A = 0;
        SetRefCountMode(1);
    }
};
struct GFxTextParagraphFormat : GRefCountBaseImpl {
    virtual ~GFxTextParagraphFormat() throw();
    int unk10; short unk14, unk16, unk18, unk1A, unk1C, pad1E;
    int unk20, unk24; char unk28, pad29; short unk2A;
    __forceinline GFxTextParagraphFormat() : GRefCountBaseImpl() {
        unk10=0; unk14=0; unk16=0; unk18=0; unk1A=0; unk1C=0;
        unk20=0; unk24=0; unk28=0; unk2A=0;
    }
};
typedef struct { int unk0, unk4, unk8, unkC; GFxTextFormat text; GFxTextParagraphFormat paragraph; } Layout;
// Initializes the text and paragraph format members and clears the leading fields.
// FUNCTION: 0x00989B40
Layout* __fastcall FUN_00989B40(Layout* p) {
    p->unk0=0; p->unk4=0; p->unk8=0;
    p->text.GFxTextFormat::GFxTextFormat();
    p->paragraph.GFxTextParagraphFormat::GFxTextParagraphFormat();
    return p;
}








