#include <math.h>
#include <string.h>

extern int DAT_00B4A28C;
void FUN_009309B0(int a, int b, int c, int *data);
extern void FUN_009309B0(int, int, int, const int *);
extern int DAT_00B4A29C;
void FUN_0097F310(void *);

struct Block;
struct Entry;

#pragma pack(push, 4)
// A value slot: a kind byte, then a double at +4 (packed).
struct Slot
{
    unsigned char type;
    double number;
    void FUN_00983360(); // called with this in ecx, no stack arguments
};
#pragma pack(pop)

struct State
{
    int pad0;
    Slot *slot; // +4
    int pad8[4];
    Block *block;                         // +0x18
    Entry *FUN_00983430(unsigned offset); // this in ecx, one stack argument
};

// Stand-in for the object that FUN_00983430 returns (its class is not known).
struct Entry
{
    double FUN_00983A20(Block *block); // this in ecx, one stack argument
};

// Stores acos of the value looked up from the state's block into its slot.

// Saves the previous field value and replaces it.
struct Target
{
    int pad[0x29];
    int field;
};
class Holder
{
  public:
    Target *target;
    int saved;
    Holder(Target *p, int v);
};

class EnumerateOpVisitor
{
  public:
    virtual ~EnumerateOpVisitor();
    void *first;
    void *second;
    EnumerateOpVisitor(void *a, void *b);
};

class GFxTarget
{
  public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0A();
    virtual void v0B();
    virtual void v0C();
    virtual void v0D();
    virtual void v0E();
    virtual void v0F();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1A();
    virtual void v1B();
    virtual void v1C();
    virtual void v1D();
    virtual void v1E();
    virtual void v1F();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void Op();
};

class GFxHolder
{
  public:
    char pad0[0x74];
    GFxTarget *target;
    void Forward();
};

struct PathData
{
    const char *path;
    int pad[3];
    unsigned flags;
};

struct PathRef
{
    PathData *data;
};

// Classifies a path string: marks it absolute (has ':' '/' or '.') or relative,
// caching in flags.

__forceinline unsigned calc(unsigned v, unsigned limit, unsigned a, unsigned b)
{
    return (v < limit) ? a : a + 1;
}
extern unsigned DAT_00C18308[];
__forceinline unsigned bitindex(unsigned v)
{
    if (v < 0x8000u)
    {
        if (v < 0x80u)
        {
            if (v < 0x8u)
            {
                if (v < 0x2u)
                {
                    return calc(v, 0x1u, 0, 1);
                }
                else
                {
                    return calc(v, 0x4u, 2, 3);
                }
            }
            else
            {
                if (v < 0x20u)
                {
                    return calc(v, 0x10u, 4, 5);
                }
                else
                {
                    return calc(v, 0x40u, 6, 7);
                }
            }
        }
        else
        {
            if (v < 0x800u)
            {
                if (v < 0x200u)
                {
                    return calc(v, 0x100u, 8, 9);
                }
                else
                {
                    return calc(v, 0x400u, 10, 11);
                }
            }
            else
            {
                if (v < 0x2000u)
                {
                    return calc(v, 0x1000u, 12, 13);
                }
                else
                {
                    return calc(v, 0x4000u, 14, 15);
                }
            }
        }
    }
    else
    {
        if (v < 0x800000u)
        {
            if (v < 0x80000u)
            {
                if (v < 0x20000u)
                {
                    return calc(v, 0x10000u, 16, 17);
                }
                else
                {
                    return calc(v, 0x40000u, 18, 19);
                }
            }
            else
            {
                if (v < 0x200000u)
                {
                    return calc(v, 0x100000u, 20, 21);
                }
                else
                {
                    return calc(v, 0x400000u, 22, 23);
                }
            }
        }
        else
        {
            if (v < 0x8000000u)
            {
                if (v < 0x2000000u)
                {
                    return calc(v, 0x1000000u, 24, 25);
                }
                else
                {
                    return calc(v, 0x4000000u, 26, 27);
                }
            }
            else
            {
                if (v < 0x20000000u)
                {
                    return calc(v, 0x10000000u, 28, 29);
                }
                else
                {
                    if (v < 0x40000000u)
                        return 30;
                    return calc(v, 0x80000000u, 31, 32);
                }
            }
        }
    }
}
// Maps a value to a table index and returns the corresponding code.

// From src/ThirdParty_Scaleform/0x00930010_FUN_00930010.cpp
// FUNCTION: 0x00930010
void FUN_00930010(State *param)
{
    double r = acos(param->FUN_00983430(0)->FUN_00983A20(param->block));
    Slot *s = param->slot;
    if (s->type >= 5)
        s->FUN_00983360();
    s->type = 3;
    s->number = r;
}

// From src/ThirdParty_Scaleform/0x00930AD0_FUN_00930AD0.cpp
// FUNCTION: 0x00930AD0
void FUN_00930AD0(int a, int b, int c)
{
    FUN_009309B0(a, b, c, &DAT_00B4A28C);
}

// From src/ThirdParty_Scaleform/0x00930AF0_FUN_00930AF0.cpp
// FUNCTION: 0x00930AF0
void FUN_00930AF0(int a, int b, int c)
{
    FUN_009309B0(a, b, c, &DAT_00B4A29C);
}

// From src/ThirdParty_Scaleform/0x00930BF0_FUN_00930BF0.cpp
// FUNCTION: 0x00930BF0
void __fastcall FUN_00930BF0(void *param_1)
{
    FUN_0097F310(param_1);
}

// From src/ThirdParty_Scaleform/0x00930C30_FUN_00930C30.cpp
// FUNCTION: 0x00930C30
EnumerateOpVisitor::EnumerateOpVisitor(void *a, void *b) : first(a), second(b)
{
}

// From src/ThirdParty_Scaleform/0x00930D20_FUN_00930D20.cpp
// FUNCTION: 0x00930D20
bool FUN_00930D20(PathRef *ref)
{
    if (ref->data->flags & 0x4000000)
        return true;
    const char *s = ref->data->path;
    if (strchr(s, ':') || strchr(s, '/') || strchr(s, '.'))
    {
        ref->data->flags |= 0x4000000;
        return true;
    }
    ref->data->flags |= 0x6000000;
    return false;
}
