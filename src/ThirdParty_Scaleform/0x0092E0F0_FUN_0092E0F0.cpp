class GFxEditTextCharacter;
class Node;
class Holder
{
  public:
    char pad0[0xec];
    float unkEC;
    char padF0[0x8da];
    unsigned char unk9CA;
    bool Check(Node *);
};
class State
{
  public:
    char pad0[0x64];
    union {
        unsigned char unk64;
        struct
        {
            unsigned short unk64_0 : 5;
            unsigned short unk64_5 : 1;
        };
    };
    __forceinline bool GetFlag() const
    {
        return unk64_5;
    }
    void FUN_0099A060(float);
};
class Data
{
  public:
    char pad0[0x11c];
    State *unk11C;
    char pad120[0x2e];
    unsigned char unk14E;
};
void __fastcall FUN_0092AC10(unsigned char *);
class GFxEditTextCharacter
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual Holder *v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39(unsigned char);
    virtual unsigned char v40();
    char pad4[0x98];
    Data *unk9C;
    char padA0[0x24];
    unsigned short unkC4;
    char padC6[2];
    char *unkC8;
    char padCC[8];
    unsigned char unkD4;
    void FUN_00928BB0(char *, unsigned char);
    void FUN_00929B70();
    void FUN_0092E0F0(bool, int);
};
// Updates flags and propagates the character state to its associated object.
// FUNCTION: 0x0092E0F0
void GFxEditTextCharacter::FUN_0092E0F0(bool flag, int unused)
{
    unsigned char bits = v40();
    if ((bits & 3) && unk9C)
    {
        unk9C->unk14E |= 2;
        FUN_0092AC10(&unkD4);
        FUN_00928BB0(unkC8 + 12, (unsigned char)(unkC4 >> 12) & 1);
    }
    v39(bits & ~3);
    if (flag)
    {
        FUN_00929B70();
        unkC4 |= 0x40;
    }
    else
    {
        unkC4 &= ~0x40;
    }
    if (unk9C->unk11C)
    {
        Holder *h = v16();
        State *s = unk9C->unk11C;
        if (h->Check((Node *)this) || s->GetFlag())
        {
            s->FUN_0099A060(h->unkEC);
            unsigned char inv = ~s->unk64;
            if (inv & 1)
                h->unk9CA = 1;
        }
    }
}
