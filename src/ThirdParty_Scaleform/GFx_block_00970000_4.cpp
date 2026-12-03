// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GAtomic.h"
#include "gfx/GMemory.h"
#include "Math/VectorUA4f.h" // verified class header (tools/adopt.py)

class GFxButtonCharacterDef
{
  public:
    ~GFxButtonCharacterDef();
    GFxButtonCharacterDef *vfunction1(unsigned char flags);
};

void __fastcall FUN_009DCFB0(void *param_1);

struct Node
{
    Node *prev;
    Node *next;
    char pad8[7];
    unsigned char flags;
};

struct Holder
{
    char pad0[0x14];
    bool enabled;
    bool flag15;
    bool flag16;
    char pad17;
    int unk18;
    int counter;
    char pad20[0x764 - 0x20];
    char sub764[0x8fc - 0x764];
    Node listHead;
    char pad90c[0x9fc - 0x90c];
    GLock lock;
};

// Decrements a countdown under the lock; when it hits zero, clears bit 7 of
// every list node and refreshes.

// best attempt, score 4 (0 = match), Claude Haiku (subscription): Score 4: 0 of
// 87 bytes differ, so the bytes match. The only remaining item is a name check:
// the callee at 0x00972640 has no name in the address library (library name is
// empty), and the checker's names_agree in tools/daocheck.py takes the first
// FUN_<8 hex> component of the qualified name, so the member
// FUN_009728A0::FUN_00972640 is compared as FUN_009728A0 and reported WRONG.
// Declaring it as a free function fails (MSVC rejects __thiscall on free
// functions; the call sets ecx = object, pushes one stack argument, ret 4).
// Ideas not kept: a stand-in base or cast to Owner to put the name outside
// FUN_009728A0 (would be a made-up class, not used). Suspected truth:
// 0x00972640 is a __thiscall method of the class of the object at this+0x4c
// (FUN_009728A0 per the Init callee's class). Tool issue for the coordinator:
// names_agree should compare the last component (or the last FUN_ token) of a
// qualified name. Structure: block copy of 7 dwords to +0x14 (struct assign),
// obj->+0x9d8 = this->+0x3c, obj->Init(this->+0x40), obj->+0x9e0 = this->+0x44,
// then this->+0x48 stored to obj->+0x18 and +0x1c. Candidate in candidate.cpp
// matches the bytes exactly.

struct Block28
{
    int v[7];
};

class FUN_009728A0
{
  public:
    char pad0[0x18];
    int unk18;
    int unk1C;
    char pad1[0x9d8 - 0x20];
    int unk9D8;
    char pad2[0x9e0 - 0x9dc];
    float unk9E0;
    void Init(float value);
    void FUN_00972640(int p);
};

class Owner
{
  public:
    char pad0[0x14];
    Block28 block14;
    char pad1[0x3c - 0x14 - sizeof(Block28)];
    int unk3C;
    float unk40;
    float unk44;
    int unk48;
    FUN_009728A0 *obj4C;
    void FUN_00972E80(int p);
};

namespace Math
{
}
struct Key
{
    unsigned a;
    unsigned short b;
    unsigned char c, d;
};
struct Entry
{
    int next;
    Key key;
    int value;
};
struct Table
{
    int count;
    unsigned mask;
    Entry entries[1];
};
__forceinline unsigned Hash(const Key &k)
{
    return k.d ^ k.c ^ k.b ^ (k.a >> 6) ^ k.a;
}
// Removes a key from a chained hash table.

struct Receiver
{
    int unk00, unk04, unk08, unk0C, unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
    unsigned char unk30;
    Receiver *FUN_009DC4A0(Receiver *, void *, void *);
};
struct FUN_00973DE0_Type
{
    int unk00, unk04, unk08;
    int unk0C, unk10, unk14;
    volatile int unk18, unk1C, unk20, unk24, unk28, unk2C;
    int unk30, unk34, unk38;
    volatile unsigned char unk3C;
    int unk40, unk44, unk48, unk4C, unk50, unk54, unk58;
    void FUN_009B0550();
    FUN_00973DE0_Type(int first, int count, int value, Receiver *source, void *arg);
};
// Initializes a range and copies the supplied state.

// From src/ThirdParty_Scaleform/0x00972910_FUN_00972910.cpp
// FUNCTION: 0x00972910
void __fastcall FUN_00972910(Holder *self)
{
    self->lock.Lock();
    if (self->enabled)
    {
        if (--self->counter == 0)
        {
            self->counter = self->unk18;
            for (Node *n = self->listHead.next; n != &self->listHead; n = n->next)
                n->flags &= 0x7f;
            FUN_009DCFB0(self->sub764);
        }
    }
    self->flag15 = true;
    self->flag16 = true;
    self->lock.Unlock();
}

// From src/ThirdParty_Scaleform/0x00973950_FUN_00973950.cpp
// FUNCTION: 0x00973950
void __fastcall FUN_00973950(Table **self, void *, const Key *key)
{
    Table *t = *self;
    if (!t)
        return;
    unsigned a = key->a;
    unsigned b = key->b;
    unsigned char d = key->d, c = key->c;
    unsigned index = ((a >> 6) ^ (unsigned short)b ^ c ^ d ^ a) & t->mask;

    Entry *e = &t->entries[index];
    if (e->next == -2)
        return;
    if ((Hash(e->key) & t->mask) != index)
        return;
    unsigned hash = index;
    int prev = -1;
    while ((Hash(e->key) & t->mask) != hash || e->key.a != a || e->key.b != (unsigned short)b || e->key.c != c ||
           e->key.d != d)
    {
        prev = index;
        index = e->next;
        if (index == (unsigned)-1)
            return;
        e = &t->entries[index];
    }
    if (hash == index)
    {
        if (e->next != -1)
        {
            Entry *src = &t->entries[e->next];
            e->next = -2;
            ((Math::VectorUA4f *)e)->VectorUA4f::VectorUA4f(src);
            e = src;
        }
    }
    else
        t->entries[prev].next = e->next;
    e->next = -2;
    --(*self)->count;
}
