#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)

int **__fastcall FUN_0090F280(int **);
struct Value
{
    char pad[0x2c];
    Value &FUN_00925AC0(const Value &) throw();
};
struct Obj
{
    char pad[0x2c];
    Obj *FUN_009A0710(const Obj &) throw();
};
class GFxTextFormat : public GRefCountBaseImpl
{
  public:
    int *unk10, *unk14;
    int unk18, unk1C;
    unsigned unk20;
    unsigned short unk24, unk26;
    unsigned char unk28, unk29;
    unsigned short unk2A;
    __forceinline GFxTextFormat() throw()
    {
        FUN_0090F280(&unk10);
        FUN_0090F280(&unk14);
        unk18 = 0;
        unk1C = 0;
        unk20 = 0xff000000;
        unk24 = 0;
        unk26 = 0;
        unk28 = 0;
        unk2A = 0;
        SetRefCountMode(1);
    }
    virtual ~GFxTextFormat() throw();
};
class GFxTextParagraphFormat : public GRefCountBaseImpl
{
  public:
    int unk10;
    unsigned short unk14, unk16, unk18, unk1A, unk1C;
    unsigned unk20, unk24;
    unsigned char unk28, unk29;
    unsigned short unk2A;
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
    void FUN_009A0320();
    virtual ~GFxTextParagraphFormat() throw()
    {
        FUN_009A0320();
    }
};
// Initializes text and paragraph format values.
// FUNCTION: 0x009AB7B0
void __fastcall FUN_009AB7B0(Value *p)
{
    {
        GFxTextFormat f;
        p->FUN_00925AC0(*(Value *)&f);
    }
    {
        GFxTextParagraphFormat f;
        ((Obj *)((char *)p + 0x2c))->FUN_009A0710(*(Obj *)&f);
    }
}
