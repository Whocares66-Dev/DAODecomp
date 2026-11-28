// Candidate for 0x0096B8B0 FUN_0096B8B0.

class GFxASCharacter
{
  public:
    void vfunction30();
};
struct Sub
{
    void FUN_0096B5A0(int v);
};
struct Data9c
{
    int pad[0xa8c / 4];
    Sub sub;
};
struct Values
{
    void FUN_009DB3F0();
};
class GFxSprite
{
  public:
    int FUN_00966C20();
    void FUN_0096B8B0();
    int pad0[0x9c / 4];
    Data9c *p9c;
    int pad1;
    Values values;
};
void __fastcall FUN_00964E90(GFxSprite *self);

// FUNCTION: 0x0096B8B0
void GFxSprite::FUN_0096B8B0()
{
    int iVar1 = FUN_00966C20();
    if (-1 < iVar1)
        p9c->sub.FUN_0096B5A0(iVar1);
    FUN_00964E90(this);
    values.FUN_009DB3F0();
    ((GFxASCharacter *)this)->vfunction30();
}
