
typedef struct
{
    void FUN_00920370(void *, const char *, void *);
} PropertyRegistrar;
// Registers color transform multiplier and offset properties.

template <class T, class E> class GASPrototype
{
  public:
    GASPrototype(int *, int, int);
    int pad[3];
};
class GASIme;
class GASEnvironment;
extern int DAT_00B54960;

class GASImeProto : public GASPrototype<GASIme, GASEnvironment>
{
  public:
    static int vftable;
    static int vftable_at_10;
    GASImeProto(int *, int, int);
    void FUN_009AC430(int *, int *, int);
};

class GFxHolder
{
  public:
    virtual void unk0();
    virtual void Invoke(int, int, int *);
};
class FUN_00982E00_type
{
  public:
    virtual void unk0();
    virtual bool unk4();
    GFxHolder *Forward();
};
// Invokes the returned object's slot 1 when the input passes its slot 1 check.

struct ScaleformParam
{
    int pad0[59];
    float unkEC;
};
struct ScaleformThing
{
    int pad0[11];
    int unk2C;
    float unk30;
    void Update(ScaleformParam *param);
};
// Updates the float at +0x30 using the integer at +0x2c, scaled by 0.001, and
// the parameter float at +0xec.

struct RefCounted
{
    int pad[3];
    int refs;
};
struct Source
{
    int **vtable;
};
struct FUN_009CBE80_Class
{
    int pad0[3];
    int a, b, c, d;
    RefCounted *ref;
    int e, f, g;
    int pad2c;
    volatile float value;
    int h, i;
    unsigned char flag0, flag1;
    int pad1[2];
    void FUN_00980E00(void *, int);
    FUN_009CBE80_Class(void *p, Source *s);
};

// Initializes fields and retains the reference supplied by the source.

// From src/ThirdParty_Scaleform/0x009C8350_FUN_009C8350.cpp
// FUNCTION: 0x009C8350
void FUN_009C8350(char *a, char *b, char *c)
{
    a += 0x78;
    PropertyRegistrar *registrar = (PropertyRegistrar *)(b + 0x10);
    registrar->FUN_00920370(a, "redMultiplier", c);
    registrar->FUN_00920370(a, "greenMultiplier", c + 0x10);
    registrar->FUN_00920370(a, "blueMultiplier", c + 0x20);
    registrar->FUN_00920370(a, "alphaMultiplier", c + 0x30);
    registrar->FUN_00920370(a, "redOffset", c + 0x40);
    registrar->FUN_00920370(a, "greenOffset", c + 0x50);
    registrar->FUN_00920370(a, "blueOffset", c + 0x60);
    registrar->FUN_00920370(a, "alphaOffset", c + 0x70);
}
