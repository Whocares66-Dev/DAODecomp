#include "gfx/GRefCount.h"
#include <new>
#include "GFxResource.h"
#include <windows.h>
#include "GRefCountBaseImpl.h"

struct GFxMovieDefImpl
{
    int pad00[7];
    struct
    {
        int pad00[4];
        struct
        {
            int pad00[7];
            struct
            {
                int pad00[11];
                float rect[4];
            } *unk1C;
        } *unk10;
    } *unk1C;
    float vfunction7();
};
float FUN_00915B20(float);
double __cdecl ceil(double);
__forceinline float height(float (&r)[4])
{
    return r[3] - r[1];
}
// Calculates the rounded scaled difference between two bounds.

struct Data
{
    struct Element
    {
        GFxResource *ptr;

        Element() : ptr(0)
        {
        }
        ~Element()
        {
            if (ptr)
                ptr->Release();
        }
    };

    Element *entries;
    unsigned size;
    unsigned packedCapacity;

    __forceinline void ReserveZero(unsigned requested)
    {
        unsigned flags = packedCapacity >> 30;
        if (flags)
        {
            if ((unsigned char)(flags >> 1) & 1)
            {
                if (requested < (packedCapacity & 0x3fffffff))
                    return;
            }
            if (flags & 1)
                return;
        }

        static_cast<volatile unsigned &>(packedCapacity) = packedCapacity & 0xc0000000;
        Element *data = static_cast<Element *volatile &>(entries);
        if (data)
            GMemory::Free(data);
        entries = 0;
    }

    void FUN_00985E80(unsigned requested);
    void FUN_00918730(unsigned count);
};

// Resizes the pointer array, releasing removed references and clearing new
// entries.

struct RefData
{
    int unk0;
    int unk4;
    volatile LONG refs;
};
struct Value
{
    int unk0;
    RefData *unk4;
    int unk8;
    GFxResource *unkC;
    Value(const Value &other);
};

// Copies a value and increments its referenced objects as needed.

struct StrNode
{
    int unk0, unk4;
    LONG refs;
};
struct Entry
{
    int hash;
    StrNode *key;
    int flag;
    GFxResource *res;
};
struct Table
{
    int unk0;
    int mask;
    Entry entries[1];
};
// Releases occupied hash entries, frees the table, and clears its pointer.

struct HashText
{
    unsigned hash;
    int unk4;
    int unk8;
    unsigned char text[1];
};
struct HashEntry
{
    HashText *value;
};
struct HashKey
{
    HashEntry *entry;
};
struct Result
{
    void *owner;
    int index;
};
struct HashTable
{
    struct Data
    {
        unsigned unk0;
        unsigned mask;
    };
    Data *unk0;

    int FUN_00918A20(HashKey *, unsigned);
    Result *FUN_00919010(Result *, HashKey *);
};
unsigned __stdcall FUN_0090F100(const unsigned char *text, unsigned length, unsigned initial);
__forceinline unsigned Hash(const unsigned char *text, unsigned length)
{
    return FUN_0090F100(text, length, 0x1505);
}
// Finds a key in the table and returns its owner and index when present.

class MovieDefImpl : public GFxResource
{
  public:
    char padC[0x10];
    int *unk1C;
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
    virtual int GetV34() throw();
};
struct GPtrMovieDef
{
    MovieDefImpl *p;
    __forceinline GPtrMovieDef(MovieDefImpl *x) throw()
    {
        if (x)
            x->AddRef();
        p = x;
    }
    __forceinline MovieDefImpl *operator->() const
    {
        return p;
    }
};
struct UnknownOwner
{
    int unk0;
    int unk4;
    GLock lock;
    unsigned char unk1C;
    int unk20;
    UnknownOwner() throw();
    __forceinline void SetUnk20(int v) throw()
    {
        lock.Lock();
        unk20 = v;
        lock.Unlock();
    }
};
class BindTaskData : public GRefCountBaseImpl
{
  public:
    GPtrMovieDef movieDef;
    int unk14;
    int unk18;
    UnknownOwner owner;
    int unk40, unk44, unk48;
    GLock lock4C;
    int unk60, unk64, unk68, unk6C;
    GMutex mutex;
    GWaitCondition cond;
    int unk90, unk94;
    char unk98;
    BindTaskData(MovieDefImpl *def, int a, int b, bool c) throw();
    virtual ~BindTaskData() throw();
};
// Initializes movie binding state, synchronization objects, and optional
// resource counters.

struct Object;
unsigned __stdcall FUN_0090F100(const unsigned char *text, unsigned length, unsigned initial);
struct Object
{
    void FUN_0091B670(Object *item);
    void FUN_0091AE40(Object *item, unsigned value);
};
// Forwards a masked value from the object's text to another helper.

// From src/ThirdParty_Scaleform/0x00918730_FUN_00918730.cpp
// FUNCTION: 0x00918730
void Data::FUN_00918730(unsigned count)
{
    unsigned old = size;
    size = count;
    for (unsigned i = count; i < old; ++i)
    {
        entries[i].~Element();
    }

    unsigned packed = packedCapacity;
    unsigned capacity = packed & 0x3fffffff;
    if (!count)
    {
        ReserveZero(count);
    }
    else if (size > capacity || size <= (capacity >> 1))
    {
        FUN_00985E80((size >> 2) + size);
    }

    for (unsigned i = old; i < count; ++i)
    {
        new (entries + i) Element;
    }
}

// From src/ThirdParty_Scaleform/0x00918800_FUN_00918800.cpp
// FUNCTION: 0x00918800
Value::Value(const Value &other)
{
    unk0 = other.unk0;
    unk4 = other.unk4;
    InterlockedExchangeAdd(&unk4->refs, 1);
    unk8 = other.unk8;
    unkC = other.unkC;
    if (!unk8 && unkC)
        unkC->AddRef();
}
