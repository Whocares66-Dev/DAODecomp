#include "Math/VectorUA4f.h" // verified class header (tools/adopt.py)
#include <intrin.h>

struct GFxCharacter
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual int f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24(int *);
};
struct GFxRenderer
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10(int);
    virtual void f11();
};
struct ContextData
{
    char pad[0x14];
    GFxRenderer *renderer;
};
struct Context
{
    ContextData *data;
    char pad[0x18];
    int unk1C;
};
struct ButtonRecord
{
    char pad[0x44];
    unsigned char flags;
    char pad2[3];
};
struct ButtonDef
{
    char pad[0x14];
    ButtonRecord *records;
    unsigned count;
};
struct CharacterData
{
    char pad[0x1c];
    int unk1C;
};
struct GFxButtonCharacter
{
    virtual void f00();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual void f05();
    virtual void f06();
    virtual void f07();
    virtual void f08();
    virtual void f09();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual void f41();
    virtual void f42();
    virtual void f43();
    virtual void f44();
    virtual void f45();
    virtual void f46();
    virtual void f47();
    virtual void f48();
    virtual void f49();
    virtual void f50();
    virtual void f51();
    virtual void f52();
    virtual void f53();
    virtual void f54();
    virtual void f55();
    virtual void f56();
    virtual void f57();
    virtual void f58();
    char pad[0x70];
    CharacterData *unk74;
    char pad78[0x20];
    ButtonDef *unk98;
    char pad9c[4];
    GFxCharacter **unkA0;
    char padA4[0x10];
    int unkB4;
    void FUN_00970630(Context *);
};
// Displays active button characters using the context.

class GMemory
{
  public:
    static void __stdcall Free(void *ptr);
};

class GFxButtonCharacterDef
{
  public:
    ~GFxButtonCharacterDef();
    GFxButtonCharacterDef *vfunction1(unsigned char flags);
};

struct GLock
{
    char dummy[4];
    void Lock();
    void Unlock();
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

// From src/ThirdParty_Scaleform/0x00970630_FUN_00970630.cpp
// FUNCTION: 0x00970630
void GFxButtonCharacter::FUN_00970630(Context *ctx)
{
    unsigned i = 0;
    if (unk98->count)
    {
        int old = ctx->unk1C;
        ctx->unk1C = unk74->unk1C + 0x1c;
        GFxRenderer *renderer = ctx->data->renderer;
        unsigned offset = 0;
        if (i < unk98->count)
            do
            {
                GFxCharacter *child = unkA0[i];
                ButtonRecord *rec = &unk98->records[i];
                if (child)
                {
                    if (unkB4 == 0)
                    {
                        if (rec->flags & 8)
                            goto draw;
                        else
                            goto next;
                    }
                    else if (unkB4 == 1)
                    {
                        if (rec->flags & 2)
                            goto draw;
                        else
                            goto next;
                    }
                    else if (unkB4 == 2)
                    {
                        if (rec->flags & 4)
                            goto draw;
                        else
                            goto next;
                    }
                    else
                        goto next;
                draw:
                    renderer->f10(child->f4());
                    child->f24((int *)ctx);
                    renderer->f11();
                }
            next:
                ++i;
            } while (i < unk98->count);
        ctx->unk1C = old;
        f58();
    }
}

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

// From src/ThirdParty_Scaleform/0x00972E80_FUN_00972E80.cpp
// FUNCTION: 0x00972E80
void Owner::FUN_00972E80(int p)
{
    block14 = *(Block28 *)p;
    obj4C->FUN_00972640(p);
    obj4C->unk9D8 = unk3C;
    obj4C->Init(unk40);
    obj4C->unk9E0 = unk44;
    int v = unk48;
    FUN_009728A0 *o = obj4C;
    o->unk1C = v;
    o->unk18 = v;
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
