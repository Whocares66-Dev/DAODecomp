class ScaleformUnknown
{
  public:
    int FUN_009884B0();
};
class Holder
{
  public:
    void FUN_00994170(unsigned, unsigned);
};
class ScaleformObject
{
  public:
    char pad0[0x10];
    Holder *unk10;
    char pad14[0x50];
    unsigned char unk64a : 1, unk64b : 1, unk64rest : 6;
    void FUN_00998740(bool, bool);
};
void __fastcall FUN_00998960(ScaleformObject *);
void __fastcall FUN_00998980(ScaleformObject *);
struct GFxMovieRoot
{
    char pad0[0x9ca];
    char unk9CA;
};
struct GFxTextState
{
    char pad0[0x10];
    ScaleformUnknown *unk10;
    char pad14[0x108];
    ScaleformObject *unk11C;
};
struct GFxTextDefinition
{
    char pad0[0x50];
    unsigned char unk50a : 3, unk50b : 1, unk50c : 1, unk50d : 1, unk50rest : 2;
};
class GFxASCharacter
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual GFxMovieRoot *vfunction17();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vfunction74(int, int);
    char pad4[0x94];
    GFxTextDefinition *unk98;
    GFxTextState *unk9C;
    char padA0[0x24];
    unsigned short unkC4;
    void vfunction49(int, int, int);
};
class GFxEditTextCharacter : public GFxASCharacter
{
  public:
    void FUN_0092BF00(int, int, int);
};
// Updates focus-related text state and forwards the event to the base
// character.
// FUNCTION: 0x0092BF00
void GFxEditTextCharacter::FUN_0092BF00(int a, int b, int c)
{
    ScaleformObject *obj = unk9C->unk11C;
    if ((obj ? obj->unk64b : unk98->unk50d))
    {
        if (a == 1)
        {
            unsigned char flags = (unsigned char)(unkC4 >> 10);
            if (!(flags & 1) && c != a)
            {
                int value = unk9C->unk10->FUN_009884B0();
                vfunction74(0, value);
            }
            obj = unk9C->unk11C;
            if (obj)
            {
                FUN_00998960(obj);
                GFxMovieRoot *root = vfunction17();
                if (root)
                    root->unk9CA = 1;
            }
        }
        else if (a == 0 && obj)
        {
            unsigned char flags = (unsigned char)(unkC4 >> 9);
            if (!(flags & 1))
                obj->unk10->FUN_00994170(a, a);
            FUN_00998980(unk9C->unk11C);
            GFxMovieRoot *root = vfunction17();
            if (root)
                root->unk9CA = 1;
        }
    }
    obj = unk9C->unk11C;
    if ((obj ? obj->unk64a : unk98->unk50b))
    {
        if (!((obj ? obj->unk64b : unk98->unk50d)))
            return;
    }
    if (a == 1 && obj)
    {
        obj->FUN_00998740(a, a);
        GFxMovieRoot *root = vfunction17();
        if (root)
            root->unk9CA = 1;
    }
    GFxASCharacter::vfunction49(a, b, c);
}
