#include "Stub.h"
#include <windows.h>
#include "GFxResource.h"
#include "GraphicsStructures/ObjectNode.h"

struct NodeData
{
    int unk0;
    unsigned unk4;
};
struct Node
{
    NodeData *unk0;
};
struct Anonymous
{
    Node *unk0;
    unsigned unk4;
    __forceinline bool Invalid() const
    {
        return !unk0 || !unk0->unk0 || unk4 > unk0->unk0->unk4;
    }
    bool FUN_00918000(const Anonymous *other);
};
// Compares positions, treating invalid positions as equal.

struct RefData
{
    int pad0[2];
    LONG count;
};
struct Pair
{
    int unk0;
    GFxResource *unk4;
};
struct Result
{
    RefData *unk0;
    int unk4;
    GFxResource *unk8;
};
struct Input
{
    RefData **unk0;
    Pair *unk4;
};
// Copies a reference and a pair, incrementing their reference counts as needed.

// Copies a four-word record; the last word is a ref-counted pointer that is
// addref'd when the word before it (+8) is zero.
class GFxRecord4
{
  public:
    int unk0;
    int unk4;
    int unk8;
    GFxResource *unkC;

    GFxRecord4 &operator=(const GFxRecord4 &other);
};

class SlotOwner
{
  public:
    void FUN_0090D660(GFxResource **, unsigned);
};
// Resolves a resource through the supplied binding and releases its temporary
// reference.

struct ResourceRef
{
    int unk0;
    GFxResource *resource;
    GFxResource *FUN_009181E0(void *owner, unsigned *out);
    void FUN_0090D660(GFxResource **result, unsigned value);
};

struct GFxResourceData
{
    void FUN_00917850(void *, unsigned);
};
struct GFxMovieDataDef
{
    char pad0[0x1c];
    GFxResourceData *resource;
    void vfunction12(void *, unsigned);
};

struct Sub
{
    virtual void v0(void *p);
    virtual void v1(void *p);
};

struct Holder
{
    char pad[0x10];
    Sub sub;
    void *FUN_00918320(void *p);
};

// Forwards the argument to virtual slot 1 of the embedded object at +0x10 and
// returns it.

struct Inner
{
    void FUN_00913210(unsigned short, int, int, int, int);
};
struct FUN_00918390_Type
{
    int a;
    int b;
    float c, d, e, f, g;
    int h, i;
    Inner inner;
    FUN_00918390_Type &operator=(const FUN_00918390_Type &);
};

class GFxMovieDefImpl
{
  public:
    char pad0[0x1c];
    struct
    {
        char pad0[0x10];
        void *unk10;
    } *unk1C;
    void FUN_009184C0();
};

// Forwards to slot 9 of the object held at offset 0x10.

// From src/ThirdParty_Scaleform/0x00918000_FUN_00918000.cpp
// FUNCTION: 0x00918000
bool Anonymous::FUN_00918000(const Anonymous *other)
{
    if (Invalid() && other->Invalid())
        return true;
    return unk0 == other->unk0 && unk4 == other->unk4;
}

// From src/ThirdParty_Scaleform/0x00918110_FUN_00918110.cpp
// FUNCTION: 0x00918110
Result *__fastcall FUN_00918110(Result *self, void *, Input *input)
{
    self->unk0 = *input->unk0;
    InterlockedExchangeAdd(&self->unk0->count, 1);
    Pair *pair = input->unk4;
    self->unk4 = pair->unk0;
    self->unk8 = pair->unk4;
    if (!self->unk4 && self->unk8)
        self->unk8->AddRef();
    return self;
}

// From src/ThirdParty_Scaleform/0x00918150_FUN_00918150.cpp
// FUNCTION: 0x00918150
GFxRecord4 &GFxRecord4::operator=(const GFxRecord4 &other)
{
    unk0 = other.unk0;
    unk4 = other.unk4;
    unk8 = other.unk8;
    unkC = other.unkC;
    if (unk8 == 0 && unkC != 0)
    {
        unkC->AddRef();
    }
    return *this;
}
