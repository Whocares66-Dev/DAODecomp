#include "GRefCountBaseImpl.h"
#include <intrin.h>
#include <string.h>
#include "gfx/GMemory.h"

struct GString
{
    int *p;
    GString() throw();
    ~GString() throw();
};

__forceinline const GString &Empty()
{
    static GString value;
    return value;
}

class GFxTextFormat
{
  public:
    char pad0[0x10];
    GString unk10;
    char pad14[0x16];
    unsigned short unk2A;
    const GString &FUN_009A0850() const;
};

// Returns the format's string at +0x10, or a shared empty string when absent.

class GFxTextParagraphFormat : public GRefCountBaseImpl
{
  public:
    unsigned int *unk10;
    unsigned short unk14;
    short unk16, unk18;
    unsigned short unk1A, unk1C;
    int unk20, unk24;
    unsigned char unk28;
    unsigned short flags;
    template <int N> __forceinline bool Has() const
    {
        return (flags >> N) & 1 ? true : false;
    }
    __forceinline bool Get28() const
    {
        union {
            unsigned normalized;
            bool value;
        } v;
        if (unk28)
            v.normalized = 1;
        else
            v.normalized = 0;
        return v.value;
    }
    __forceinline void Set28(bool v)
    {
        flags |= 0x80;
        unk28 = v;
    }
    __forceinline void Set14(unsigned v)
    {
        flags |= 2;
        unk14 = (unsigned short)v;
    }
    __forceinline void Set16(int v)
    {
        flags |= 4;
        unk16 = (short)v;
    }
    __forceinline void Set18(int v)
    {
        flags |= 8;
        unk18 = (short)v;
    }
    __forceinline void Set1A(unsigned v)
    {
        flags |= 16;
        unk1A = (unsigned short)v;
    }
    __forceinline void Set1C(unsigned v)
    {
        flags |= 32;
        unk1C = (unsigned short)v;
    }
    __forceinline int Get20() const
    {
        return unk20;
    }
    __forceinline int Get24() const
    {
        return unk24;
    }
    __forceinline void Set20(int v)
    {
        unk20 = v;
        flags |= 1;
    }
    __forceinline void Set24(int v)
    {
        flags |= 0x100;
        unk24 = v;
    }
    GFxTextParagraphFormat()
        : unk10(0), unk14(0), unk16(0), unk18(0), unk1A(0), unk1C(0), unk20(0), unk24(0), unk28(0), flags(0)
    {
    }
    bool FUN_009A0340(unsigned int *);
    void FUN_009A0890(unsigned int *);
    GFxTextParagraphFormat FUN_009A09B0(const GFxTextParagraphFormat &other) throw();
};
// Intersects the formatting attributes shared by two paragraph formats.

struct StringData
{
    char pad[12];
    char text[1];
};
struct StringRef
{
    StringData *data;
    unsigned FUN_0090EEA0();
    void FUN_0090F390(int);
    void FUN_0090F610(const char *, unsigned);
};
int __stdcall FUN_0090F020(const char *, const char *, int);
void __fastcall FUN_00924950(int *);
struct ScaleformObject
{
    char pad[0x10];
    StringRef str;
    char pad14[8];
    int *unk1C;
    char pad20[10];
    struct
    {
        unsigned short low : 11;
        unsigned short active : 1;
        unsigned short high : 4;
    } unk2A;
    void FUN_009A0C20(const char *, unsigned);
};
// Updates the string and its associated flags.

struct Obj
{
    int unk00[7];
    Obj *unk1C;
    unsigned char unk20[10];
    unsigned short unk2A;
    void FUN_00924950();
    void FUN_009A0E80(unsigned char enabled);
};
// Updates a flag and clears the cached object when its value changes.

struct Key
{
    int refs;
    char flag;
};
struct Item;
struct Ops
{
    void(__fastcall *a)(Item *);
    void(__fastcall *b)(Item *, int);
};
struct Sub;
struct SubOps
{
    void *pad[20];
    bool(__thiscall *f)(Sub *, void *, void *, int);
};
struct Sub
{
    SubOps *ops;
};
struct Item
{
    int pad[2];
    Ops *ops;
    int unkC;
    Sub sub;
};
struct Entry
{
    Key *key;
    Item *value;
};
struct Array
{
    Entry *entries;
    unsigned size;
};
struct GASTextFormatObject;
struct GASEnvironment;
template <class T, class U> class GASPrototype
{
  public:
    char pad[0xa0];
    Array *array;
    bool FUN_009A3C80(void *, GASPrototype *);
};
// Searches prototype entries for a matching value.

// From src/ThirdParty_Scaleform/0x009A3C80_FUN_009A3C80.cpp
// FUNCTION: 0x009A3C80
template <class T, class U> bool GASPrototype<T, U>::FUN_009A3C80(void *a, GASPrototype *b)
{
    if (this == b)
        return true;
    if (array)
    {
        unsigned count = array->size;
        for (unsigned i = 0; i < count; ++i)
        {
            Entry *e = &array->entries[i];
            if (e->value && !e->key->flag)
            {
                Key *k = e->key;
                if (k && --k->refs == 0)
                    GMemory::Free(k);
                e->key = 0;
                e->value = 0;
            }
            Item *p = e->value;
            if (p)
            {
                p->ops->a(p);
                p->ops->a(p);
                p->ops->b(p, 0);
                bool result = p->sub.ops->f(&p->sub, a, b, 1);
                if (result)
                {
                    p->ops->b(p, 0);
                    return true;
                }
                p->ops->b(p, 0);
            }
        }
    }
    return false;
}
template class GASPrototype<GASTextFormatObject, GASEnvironment>;
