struct ScaleformStringRef
{
    struct Node *p;
};
struct Node
{
    int a, b, c;
};
struct ContextInner
{
    char pad[0x120];
    Node *node;
    char pad2[0x170];
    char flag;
};
struct Context
{
    char pad[0x78];
    ContextInner *inner;
    unsigned char type;
};
struct RefHolder;
bool FUN_0097BA20(ScaleformStringRef *, RefHolder *);
void __fastcall FUN_009808A0(Node *);
struct Value
{
    char type;
    bool FUN_00982F20(Context *);
    int FUN_00983120(void *);
};
struct GFxASCharacter;
struct Owner
{
    void FUN_00955B00(GFxASCharacter *);
    void FUN_00956140(GFxASCharacter *);
};
struct Delegate
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual bool f4(Context *, ScaleformStringRef *, Value *, int);
};
struct Container
{
    char pad[0x10];
    Delegate delegate;
};
struct GFxASCharacter
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c(ContextInner **, int);
    virtual Owner *f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual Context *f5c();
    virtual void f60();
    virtual void f64();
    virtual void f68();
    virtual void f6c();
    virtual void f70();
    virtual void f74();
    virtual void f78();
    virtual void f7c();
    virtual void f80();
    virtual void f84();
    virtual void f88();
    virtual void f8c();
    virtual void f90();
    virtual void f94();
    virtual void f98();
    virtual void f9c();
    virtual void fa0();
    virtual void fa4();
    virtual void fa8();
    virtual void fac();
    virtual void fb0();
    virtual void fb4();
    virtual void fb8();
    virtual void fbc();
    virtual void fc0();
    virtual void fc4();
    virtual void fc8();
    virtual void fcc();
    virtual void fd0();
    virtual void fd4();
    virtual Container *fd8();
    virtual void fdc();
    virtual void fe0();
    virtual void fe4();
    virtual void fe8();
    virtual void fec();
    virtual bool ff0(int, Value *, int);
    char pad[0x66];
    unsigned char flags;
    int FUN_0097ED00(const ScaleformStringRef &);
    void FUN_0094D2A0(bool);
    bool FUN_0097EF20(Context *, ScaleformStringRef *, Value *, int);
};
// Processes a character property and forwards it to its delegate.
// From src/ThirdParty_Scaleform/0x0097EF20_FUN_0097EF20.cpp
// FUNCTION: 0x0097EF20
bool GFxASCharacter::FUN_0097EF20(Context *ctx, ScaleformStringRef *key, Value *value, int arg)
{

    if (FUN_0097BA20(key, 0))
    {
        GFxASCharacter *self = (GFxASCharacter *)((char *)this - 0x6c);
        int id = self->FUN_0097ED00(*key);
        if (self->ff0(id, value, 0))
            return true;
        switch (id)
        {
        case 0x57:
            if (self->f5c()->inner->flag == 1)
            {
                if (value->FUN_00982F20(self->f5c()))
                    self->flags |= 2;
                else
                    self->flags &= ~2;
                if (((unsigned char *)this)[-2] & 2)
                    self->f40()->FUN_00955B00(self);
                else
                    self->f40()->FUN_00956140(self);
            }
            break;
        case 0x58:
            if (self->f5c()->inner->flag == 1)
                self->FUN_0094D2A0(value->FUN_00982F20(self->f5c()));
            break;
        }
    }
    if (ctx->type > 6)
    {
        if (key->p == ctx->inner->node && value->type != 10)
            f3c(&ctx->inner, value->FUN_00983120(0));
    }
    else
    {
        if (!key->p->c)
            FUN_009808A0(key->p);
        if (ctx->inner->node->c == key->p->c && value->type != 10)
            f3c(&ctx->inner, value->FUN_00983120(0));
    }
    Container *container = ((GFxASCharacter *)((char *)this - 0x6c))->fd8();
    if (container)
        return container->delegate.f4(ctx, key, value, arg);
    return false;
}

struct Entry
{
    int key;
    int unk4;
    int unk8;
};
struct Key
{
    int unk0;
    int unk4;
};
int __cdecl FUN_00985880(int, int, int);
__forceinline int compare(Entry *e, Key *k)
{
    return -FUN_00985880(k->unk0, e->key, k->unk4);
}
// Searches sorted entries for a matching key.
// From src/ThirdParty_Scaleform/0x00986A70_FUN_00986A70.cpp
// FUNCTION: 0x00986A70
int FUN_00986A70(Entry **entries, int count, Key *key)
{
    int low = 0;
    int high = count - 1;
    if (high > 0)
    {
        do
        {
            if (high == -1)
                break;
            int mid = (high + low) / 2;
            int result = compare(&(*entries)[mid], key);
            if (result == 0)
                return mid;
            if (result < 0)
                low = mid + 1;
            else
                high = mid - 1;
        } while (low < high);
    }
    if (low == high && compare(&(*entries)[low], key) == 0)
        return low;
    return -1;
}

#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
int **__fastcall FUN_0090F280(int **);
class GFxTextFormat : public GRefCountBaseImpl
{
  public:
    virtual ~GFxTextFormat() throw();
    int *unk10;
    int *unk14;
    volatile int unk18, unk1C;
    unsigned unk20;
    short unk24, unk26;
    char unk28, pad29;
    short unk2A;
    __forceinline GFxTextFormat() throw()
    {
        FUN_0090F280(&unk10);
        FUN_0090F280(&unk14);
        unk18 = 0;
        unk1C = 0;
        _ReadWriteBarrier();
        unk20 = 0xff000000;
        unk24 = 0;
        unk26 = 0;
        unk28 = 0;
        unk2A = 0;
        SetRefCountMode(1);
    }
};
class GFxTextParagraphFormat : public GRefCountBaseImpl
{
  public:
    virtual ~GFxTextParagraphFormat() throw();
    int unk10;
    short unk14, unk16, unk18, unk1A, unk1C, pad1E;
    int unk20, unk24;
    char unk28, pad29;
    short unk2A;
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
};
class GFxTextAllocator
{
  public:
    int unk0, unk4, unk8, unkC;
    GFxTextFormat format;
    GFxTextParagraphFormat paragraph;
    GFxTextAllocator(int, int, int, int);
};
// Initializes allocator fields and default text and paragraph formats.
// From src/ThirdParty_Scaleform/0x00989A30_FUN_00989A30.cpp
// FUNCTION: 0x00989A30
GFxTextAllocator::GFxTextAllocator(int a, int b, int c, int d) : unk0(a), unk4(b), unk8(c), unkC(d)
{
}

#include <string.h>

struct Ref;
struct RefOps
{
    void(__fastcall *add)(Ref *);
    void(__fastcall *release)(Ref *, int);
};
struct Ref
{
    int unk0, unk4;
    RefOps *unk8;
};
unsigned __cdecl FUN_00985090(const unsigned short *);
void __fastcall FUN_0098AFE0(void *, void *, int, int, Ref **);
struct Unknown
{
    void FUN_0098AF20();
    void FUN_0098AFE0(int, int, Ref **);
};
class Buffer
{
  public:
    unsigned short *FUN_009898C0(unsigned, unsigned, unsigned);
    void FUN_0098B5C0(unsigned, const unsigned short *, unsigned, unsigned, Ref *);
    int pad[9];
    unsigned short unk24;
};
// Inserts wide characters and updates their associated reference.
// From src/ThirdParty_Scaleform/0x0098B5C0_FUN_0098B5C0.cpp
// FUNCTION: 0x0098B5C0
void Buffer::FUN_0098B5C0(unsigned unused, const unsigned short *text, unsigned index, unsigned count, Ref *ref)
{
    if (count > 0)
    {
        if (count == (unsigned)-1)
            count = FUN_00985090(text);
        unsigned short *dst = FUN_009898C0(unused, index, count);
        if (dst)
        {
            memcpy(dst, text, count * 2);
            if (ref)
            {
                ref->unk8->add(ref);
                Ref *tmp = ref;
                ((Unknown *)((char *)this + 0x10))->FUN_0098AFE0(index, count, &tmp);
                ref->unk8->release(ref, 0);
            }
            ((Unknown *)this)->FUN_0098AF20();
            ++unk24;
        }
    }
}
