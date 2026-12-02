#include "GFxResource.h"       // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)

// Embedded shape data, distinct from the resource base.
struct GFxShapeNoStyles
{
    int pad0[4];
    void FUN_0094A830(float value, int arg, float scale);
};

class GFxShapeCharacterDef
{
  public:
    char pad0[0x10];
    GFxShapeNoStyles shape;
    void vfunction11(float value, int arg);
};

struct Entry94DB90
{
    int a;
    float b, c;
    short d;
    char unkE, unkF, unk10;
    char pad[3];
};
struct Owner94DB90
{
    Entry94DB90 entries[100];
    int unk7D0, unk7D4;
    float unk7D8[8];
    unsigned unk7F8;
};
Entry94DB90 *__fastcall FUN_0094DB90(Owner94DB90 *self)
{
    if (self->unk7D4 == 100)
    {
        ++self->unk7D0;
        self->unk7D4 = 99;
        if (self->unk7D0 == 100)
            self->unk7D0 = 0;
    }
    unsigned index = self->unk7D0 + self->unk7D4;
    if (index >= 100)
        index -= 100;
    ++self->unk7D4;
    return &self->entries[index];
}
// Drains pending updates into the circular queue and returns the next entry.

struct GMatrix2D
{
    void SetIdentity();
    void FUN_0097B090(GMatrix2D *);
    GMatrix2D *FUN_0094DDD0(GMatrix2D *);
};
// Sets the supplied matrix to identity, then applies it to this matrix.

class SharedStateOwner : public GRefCountBaseImpl
{
  public:
    void FUN_0094DE00();
};
class GFxSharedState
{
  public:
    virtual ~GFxSharedState()
    {
    }
};
typedef void(__fastcall *ReleaseFn)(void *, int);
__forceinline void release(void *p)
{
    if (p)
        (*(ReleaseFn **)((char *)p + 8))[1](p, 0);
}
// Releases four state references and destroys the shared state and
// reference-counted base.

struct Result;
struct Allocator
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual Result *f3(int);
};
struct Context
{
    char pad0[0x10];
    Allocator allocator;
};
struct Arg
{
    void *value;
    unsigned char type;
};
struct Result
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(void *, Arg *);
    char pad4[4];
    void **unk8;
};
struct Object
{
    char pad0[0xc0];
    Context *unkC0;
    char padC4[0x910];
    void *unk9D4;
    void FUN_0094E020();
};
// Allocates an object, initializes it with the stored value, and releases it.

struct LookupData
{
    char pad0[0x18];
    int *entries;
    unsigned count;
    int FUN_0094E080(int key);
};

// Scans 8-byte key/value entries and returns the value for a matching key.

struct StateBlock
{
    volatile unsigned v[26];
    StateBlock();
};

// Clears the 26-word state block and initializes three flags.

namespace Multithreading
{
template <class T> struct SynchSafePointer
{
    int data[3];
    bool operator==(const SynchSafePointer &other) const;
};
} // namespace Multithreading
struct Node
{
    Node *next;
    int unk04;
    int unk08;
    int unk0C;
    unsigned unk10;
    int unk14;
    short unk18;
    char pad1A[6];
    Multithreading::SynchSafePointer<int> unk20;
    int unk2C;
};
struct Bucket
{
    Node *first;
    int unk04;
    int unk08;
};
// Searches a bucket for a node matching the supplied fields.

// From src/ThirdParty_Scaleform/0x0094C4C0_FUN_0094C4C0.cpp
// FUNCTION: 0x0094C4C0
void GFxShapeCharacterDef::vfunction11(float value, int arg)
{
    shape.FUN_0094A830(value, arg, 100.0f);
}

// From src/ThirdParty_Scaleform/0x0094DE00_FUN_0094DE00.cpp
// FUNCTION: 0x0094DE00
void SharedStateOwner::FUN_0094DE00()
{
    void **states = (void **)((char *)this + 0x14);
    release(states[3]);
    release(states[2]);
    release(states[1]);
    release(states[0]);
    GFxSharedState *shared = this ? (GFxSharedState *)((char *)this + 0x10) : 0;
    shared->GFxSharedState::~GFxSharedState();
    this->GRefCountBaseImpl::~GRefCountBaseImpl();
}

// From src/ThirdParty_Scaleform/0x0094E020_FUN_0094E020.cpp
// FUNCTION: 0x0094E020
void Object::FUN_0094E020()
{
    Arg arg;
    arg.value = unk9D4;
    Allocator *a = &unkC0->allocator;
    arg.type = 8;
    Result *result = a->f3(0x1b);
    if (result)
    {
        result->f3(unk9D4, &arg);
        ((void(__fastcall *)(Result *, int))result->unk8[1])(result, 0);
    }
}

// From src/ThirdParty_Scaleform/0x0094E510_FUN_0094E510.cpp
// FUNCTION: 0x0094E510
StateBlock::StateBlock()
{
    v[1] = 0;
    v[2] = 0;
    v[0] = 0;
    v[4] = 0;
    v[5] = 0;
    v[3] = 0;
    v[7] = 0;
    v[8] = 0;
    v[6] = 0;
    v[10] = 0;
    v[11] = 0;
    v[9] = 0;
    v[13] = 0;
    v[14] = 0;
    v[12] = 0;
    v[16] = 0;
    v[17] = 0;
    v[15] = 0;
    v[19] = 0;
    v[20] = 0;
    v[18] = 0;
    v[21] = 1;
    v[22] = 0;
    v[25] = 1;
    v[23] = 1;
    v[24] = 0;
}
