#include <string.h>

namespace GMemory
{
void __stdcall Free(void *);
void *__stdcall Alloc(unsigned);
void *__stdcall Realloc(void *, unsigned);
} // namespace GMemory
struct Font;
struct FontOps
{
    void *pad[13];
    int(__thiscall *count)(Font *);
};
struct Font
{
    FontOps *ops;
    __forceinline int Count()
    {
        return ops->count(this);
    }
};
struct GFxTextureGlyphData;
struct FontHolder
{
    int pad[3];
    Font *font;
    GFxTextureGlyphData *data;
};
struct Input
{
    FontHolder **data;
    unsigned size;
};
struct GFxArrayData
{
    void *data;
    unsigned size;
    unsigned capacity;
    __declspec(noalias) void FUN_00979560(unsigned);
    __forceinline void Reserve(unsigned n)
    {
        unsigned flags = capacity >> 30;
        if (flags)
        {
            if ((unsigned char)(flags >> 1) & 1)
            {
                if (n < (capacity & 0x3fffffff))
                    return;
            }
            if ((flags & 1) && !n)
                return;
        }
        capacity = (capacity & 0xc0000000) | n;
        if (!n)
        {
            if (data)
                GMemory::Free(data);
            data = 0;
        }
        else if (data)
            data = GMemory::Realloc(data, n * 40);
        else
        {
            data = GMemory::Alloc(n * 40);
            memset(data, 0, n * 40);
        }
    }
};
typedef GFxArrayData GlyphArray;
struct PackingConfig
{
    int pad[10];
    int limit;
};
struct Entry
{
    int value;
    int pad[4];
};
struct Table
{
    int pad;
    unsigned size;
    Entry entries[1];
};
struct Buffer356
{
    PackingConfig *config;
    int pad[0x158 / 4];
    Table *table;
    __declspec(noalias) void FUN_0097A8E0(GlyphArray *, FontHolder *);
    __declspec(noalias) int FUN_0097A630(GlyphArray *);
    __declspec(noalias) void FUN_00979930(GlyphArray *, int);
    void FUN_0097AB80(Input *);
};
// Builds and packs glyph records for fonts without existing texture data.

struct GFxCharacter
{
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
    virtual GFxCharacter *v16();
    char pad[0xe4];
    char unkE8;
    bool FUN_0097B1F0();
};
// Tests a byte on the character returned by virtual slot 0x40.

struct Value
{
    unsigned char type;
    unsigned char pad1, pad2, pad3;
    int pad4, pad8, padc;
    void *FUN_00983120(int);
    void FUN_00983360() throw();
};
struct Target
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
    virtual void f3c(void *, void *);
};
struct Result
{
    char pad[0x78];
    Target target;
};
struct Arg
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
    virtual bool f34(Target *, void *, Value *);
};
__forceinline bool Lookup(Arg *arg, Target *target, void *ptr, Value *value)
{
    return arg->f34(target, ptr, value);
}
struct Object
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
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual Result *f5c();
    char pad[0x68];
    Target target;
    void FUN_0097B5D0(Arg *);
};
// Looks up a value and forwards it to the target when found.

class GFxASCharacter
{
  public:
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual int *vf40();
    int FUN_0097BA10();
};

// Returns the value at offset 0x9d4 of the object supplied by virtual slot
// 0x40.

struct CopyTarget
{
    unsigned a, b;
    double c, d, e;
    float f, g, h, i, j, k;
    CopyTarget(const CopyTarget &other);
};
// Copies two integers, three doubles, and six floats from the source.

class GFxGenericCharacter;

struct GFxCharacterOwner
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Notify(int param, GFxGenericCharacter *ch);
};

class GFxGenericCharacter
{
  public:
    virtual void v0();
    char pad[0x68];
    GFxCharacterOwner *owner;
    void vfunction25(int param);
};

// From src/ThirdParty_Scaleform/0x0097AB80_FUN_0097AB80.cpp
// FUNCTION: 0x0097AB80
void Buffer356::FUN_0097AB80(Input *input)
{
    unsigned i = 0;
    unsigned total = 0;
    for (; i < input->size; ++i)
    {
        FontHolder *item = input->data[i];
        if (!item->data && (!config->limit || item->font->Count() <= config->limit))
            total += input->data[i]->font->Count();
    }
    GlyphArray glyphs = {0, 0, 0};
    glyphs.FUN_00979560(total);
    if (table)
    {
        unsigned n = table->size;
        for (unsigned j = 0; j <= n; ++j)
        {
            if (table->entries[j].value != -2)
                table->entries[j].value = -2;
        }
        GMemory::Free(table);
        table = 0;
    }
    for (i = 0; i < input->size; ++i)
    {
        FontHolder *item = input->data[i];
        if (!item->data && (!config->limit || item->font->Count() <= config->limit))
            FUN_0097A8E0(&glyphs, input->data[i]);
    }
    int n = FUN_0097A630(&glyphs);
    FUN_00979930(&glyphs, n);
    GlyphArray cleanup = glyphs;
    cleanup.Reserve(0);
    if (cleanup.data)
        GMemory::Free(cleanup.data);
}

// From src/ThirdParty_Scaleform/0x0097B5D0_FUN_0097B5D0.cpp
// FUNCTION: 0x0097B5D0
void Object::FUN_0097B5D0(Arg *arg)
{
    Value value;
    value.type = 0;
    Result *result = f5c();
    Target *target = &result->target;
    Value *p = &value;
    if (Lookup(arg, target, (char *)*(void **)target + 0x11c, p))
        this->target.f3c(target, value.FUN_00983120(0));
    if (value.type >= 5)
        value.FUN_00983360();
}

// From src/ThirdParty_Scaleform/0x0097BEB0_FUN_0097BEB0.cpp
// FUNCTION: 0x0097BEB0
void GFxGenericCharacter::vfunction25(int param)
{
    owner->Notify(param, this);
}
