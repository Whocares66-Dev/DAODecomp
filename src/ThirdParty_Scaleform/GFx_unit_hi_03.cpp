#include "gfx/GMemory.h"
#include "dao_vc8_intrin.h"
struct Target
{
    int unk0;
    int unk4;
};
struct Entry
{
    int key;
    int value;
    Target *target;
};
struct Table
{
    int unk0;
    unsigned mask;
    Entry entries[1];
};
struct Object
{
    int pad0[4];
    Table *table;
};
struct Iterator
{
    Table **owner;
    unsigned index;
    __forceinline Iterator(Table **p, unsigned i) : owner(p), index(i)
    {
    }
    __forceinline bool IsFinished() const
    {
        return !owner || !*owner || index > (*owner)->mask;
    }
    __forceinline void Next()
    {
        unsigned mask = (*owner)->mask;
        Table *t = *owner;
        if (index <= mask)
        {
            ++index;
            while (index <= mask)
            {
                if (t->entries[index].key != -2)
                    break;
                ++index;
            }
        }
    }
};
__forceinline Iterator Begin(Table **p)
{
    if (!*p)
        return Iterator(0, 0);
    unsigned mask = (*p)->mask;
    unsigned i = 0;
    Entry *e = (*p)->entries;
    do
    {
        if (e->key != -2)
            break;
        ++i;
        ++e;
    } while (i <= mask);
    return Iterator(p, i);
}
// Clears references in the table and frees its storage.
// From src/ThirdParty_Scaleform/0x0099ED50_FUN_0099ED50.cpp
// FUNCTION: 0x0099ED50
void __fastcall FUN_0099ED50(Object *object)
{
    Table **p = &object->table;
    Iterator it = Begin(p);
    while (!it.IsFinished())
    {
        (*it.owner)->entries[it.index].target->unk4 = 0;
        it.Next();
    }
    if (*p)
    {
        unsigned mask = (*p)->mask;
        _ReadWriteBarrier();
        unsigned i = 0;
        unsigned n = mask + 1;
        do
        {
            Entry *e = (Entry *)((char *)*p + i + 8);
            if (e->key != -2)
                e->key = -2;
            i += sizeof(Entry);
        } while (--n);
        GMemory::Free(*p);
        *p = 0;
    }
}

struct Log;
struct Source
{
    virtual void vf00();
    virtual void vf04();
    virtual unsigned vf08();
};
struct Value
{
    unsigned tagword;
    int pad[3];
    int FUN_00983120(Log *);
    void FUN_00983360();
    void FUN_00984280(Source *);
};
struct RefThingCtor
{
    int FUN_00983240(Log *);
};
struct Dispatch
{
    void(__fastcall *acquire)(void *);
    void(__fastcall *release)(void *, int);
};
struct Owner
{
    char pad[8];
    Dispatch *table;
    char padC[4];
    Source source;
    char pad14[0x20];
    RefThingCtor **items;
    unsigned size;
    void FUN_009B6F70(const void *);
};

struct Context
{
    char pad[0x12c];
};
struct Log
{
    char pad[0x78];
    Context *context;
};
struct Interface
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
    virtual bool f34(Context **, void *, Value *);
};
__forceinline bool invoke(Interface *iface, Context **context, Context *p, Value *value)
{
    return iface->f34(context, (char *)p + 0x12c, value);
}
// Adds a source to an object's list if it is not already present.
// From src/ThirdParty_Scaleform/0x009A42A0_FUN_009A42A0.cpp
// FUNCTION: 0x009A42A0
bool FUN_009A42A0(Log *log, Interface *iface, Source *source)
{
    if (!iface || !source)
        return false;
    Value value;
    *(unsigned char *)&value.tagword = 0;
    if (invoke(iface, &log->context, log->context, &value))
    {
        Owner *owner = (Owner *)value.FUN_00983120(log);
        if (owner && owner->source.vf08() == 7)
        {
            owner->table->acquire(owner);
            unsigned count = owner->size;
            for (unsigned i = 0; i < count; ++i)
            {
                RefThingCtor *item = owner->items[i];
                if (item && item->FUN_00983240(log) == (int)source)
                {
                    owner->table->release(owner, 0);
                    if (*(unsigned char *)&value.tagword >= 5)
                        value.FUN_00983360();
                    return false;
                }
            }
            Value target;
            *(unsigned char *)&target.tagword = 0;
            target.FUN_00984280(source);
            owner->FUN_009B6F70(&target);
            if (*(unsigned char *)&target.tagword >= 5)
                target.FUN_00983360();
            owner->table->release(owner, 0);
        }
    }
    if (*(unsigned char *)&value.tagword >= 5)
        value.FUN_00983360();
    return true;
}

#include "GRefCountBaseImpl.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class GASEnvironment;

class RefObj
{
  public:
    int pad0[3];
    int unkC;
    void FUN_009802B0() throw();
};

struct EnvironmentData
{
    char pad0[0x10];
    RefObj *ref;
};

struct GASValue
{
    unsigned char type;
    RefObj *ref;
    int unk8, unkC;

    void FUN_00983360() throw();
    GASValue *FUN_00982A50(const GASValue *) throw();
    void FUN_00983480(const GASValue *) throw();
    RefObj **FUN_00983980(RefObj **, GASEnvironment *, int) const throw();
};

struct TempValue : GASValue
{
    __forceinline TempValue(const EnvironmentData *strings)
    {
        type = 5;
        RefObj *node = strings->ref;
        ref = node;
        ++node->unkC;
        _ReadWriteBarrier();
    }
    __forceinline ~TempValue() throw()
    {
        if (type >= 5)
            FUN_00983360();
    }
};

struct GASObjectInterface
{
    virtual ~GASObjectInterface() throw();
    virtual void vf1() throw();
    virtual int vf2() throw();
    virtual void vf3() throw();
    virtual void vf4() throw();
    virtual void vf5() throw();
    virtual void vf6() throw();
    virtual void vf7() throw();
    virtual void vf8() throw();
    virtual void vf9() throw();
    virtual void vf10() throw();
    virtual void vf11() throw();
    virtual void vf12() throw();
    virtual void vf13() throw();
    virtual void vf14() throw();
    virtual void vf15() throw();
    virtual void vf16() throw();
    virtual void vf17() throw();
    virtual bool vf18() throw();
    void *unk4;
};

struct GASObject : GRefCountBase<GASObject>, GASObjectInterface
{
    int unk18[6];
};

struct GASStringObject : GASObject
{
    virtual void vfunction2(GASEnvironment *, GASValue *) throw();
};

class GASEnvironment
{
  public:
    int pad0[30];
    EnvironmentData *data;
};

struct GASFnCall
{
    virtual ~GASFnCall();
    GASValue *result;
    GASObjectInterface *object;
    int unkC[3];
    GASEnvironment *env;
    int count;
    const GASValue *FUN_00983430(unsigned) const throw();
};

// Initializes a String receiver, or returns the first argument as a string.
// From src/ThirdParty_Scaleform/0x009B4AB0_FUN_009B4AB0.cpp
// FUNCTION: 0x009B4AB0
void FUN_009B4AB0(const GASFnCall &args)
{
    if (args.object && args.object->vf2() == 8 && !args.object->vf18())
    {
        GASObjectInterface *iface = args.object;
        GASStringObject *obj = static_cast<GASStringObject *>(iface);
        GASValue copy;
        copy.FUN_00982A50(args.count > 0 ? args.FUN_00983430(0) : &TempValue(args.env->data));
        obj->vfunction2(args.env, &copy);
        args.result->FUN_00983480(&copy);
        if (copy.type >= 5)
            copy.FUN_00983360();
    }
    else if (args.count == 0)
    {
        EnvironmentData *data = args.env->data;
        GASValue *result = args.result;
        if (result->type >= 5)
            result->FUN_00983360();
        result->type = 5;
        result->ref = data->ref;
        ++result->ref->unkC;
    }
    else
    {
        RefObj *str;
        RefObj **converted = args.FUN_00983430(0)->FUN_00983980(&str, args.env, -1);
        GASValue *result = args.result;
        if (result->type >= 5)
            result->FUN_00983360();
        result->type = 5;
        result->ref = *converted;
        ++result->ref->unkC;
        RefObj *node = str;
        if (--node->unkC == 0)
            node->FUN_009802B0();
    }
}

#include <math.h>

struct Point
{
    float x;
    float y;
};

struct ArrayData
{
    unsigned count;
    unsigned pageCount;
    unsigned pageCapacity;
    Point **pages;
    unsigned growth;

    void FUN_00947070(unsigned page);
};

struct State
{
    int unk0;
    unsigned count;
};

struct Curve
{
    int unk0;
    float tolerance;
    ArrayData points;
    int pad1C[5];
    State *state;

    __forceinline void AppendEndpoint(float x, float y)
    {
        Point end = {x, y};
        ArrayData *array = &points;
        unsigned page = array->count >> 8;
        if (page >= array->pageCount)
            array->FUN_00947070(page);
        array->pages[page][array->count & 255] = end;
        ++array->count;
        ++state->count;
    }

    void FUN_009D6150(float x1, float y1, float x2, float y2, float x3, float y3);
};

// Subdivides a quadratic Bezier until each segment is flat enough to append its
// endpoint.
// From src/ThirdParty_Scaleform/0x009D6150_FUN_009D6150.cpp
// FUNCTION: 0x009D6150
void Curve::FUN_009D6150(float x1, float y1, float x2, float y2, float x3, float y3)
{
    float x12 = (x2 + x1) * 0.5, y12 = (y2 + y1) * 0.5;
    float x23 = (x3 + x2) * 0.5, y23 = (y3 + y2) * 0.5;
    float dx = x3 - x1, dy = y3 - y1;
    float cross = dy * (x2 - x3) - dx * (y2 - y3);
    cross = (float)fabs(cross);
    if (cross > 9.999999747378752e-05)
    {
        if (cross * cross <= tolerance * (dx * dx + dy * dy))
        {
            AppendEndpoint(x3, y3);
            return;
        }

        float x123 = (x12 + x23) * 0.5, y123 = (y12 + y23) * 0.5;
        FUN_009D6150(x1, y1, x12, y12, x123, y123);
        FUN_009D6150(x123, y123, x23, y23, x3, y3);
        return;
    }
    AppendEndpoint(x3, y3);
}

#include "GImage.h" // verified class header (tools/adopt.py)
struct ZeroState
{
    unsigned w, h, a, b, c;
    ZeroState(unsigned x, unsigned y) : w(x), h(y), a(0), b(0), c(0)
    {
    }
};

class ScaleformObject
{
  public:
    void FUN_009DD6E0(int, int, int, unsigned, unsigned);
};
class GFxGlyphRasterCache;
void __fastcall FUN_009DEF50(GFxGlyphRasterCache *);
class GFxGlyphRasterCache
{
  public:
    unsigned unk0, unk4, unk8, unkC, unk10;
    float unk14, unk18;
    char pad1c[0x2bc - 0x1c];
    GImage *unk2bc;
    unsigned unk2c0, unk2c4, unk2c8, unk2cc, unk2d0;
    char pad2d4[0x72c - 0x2d4];
    ScaleformObject unk72c;
    void Init(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
};
// Initializes dimensions and creates an image and associated storage.
// From src/ThirdParty_Scaleform/0x009DEF80_FUN_009DEF80.cpp
// FUNCTION: 0x009DEF80
void GFxGlyphRasterCache::Init(unsigned a, unsigned b, unsigned c, unsigned d, unsigned e, unsigned f, unsigned g)
{
    FUN_009DEF50(this);
    unsigned x = a < 64 ? 63 : a - 1, y = b < 64 ? 63 : b - 1;
    unsigned i = 0, j = 0;
    while (x)
    {
        ++i;
        x >>= 1;
    }
    while (y)
    {
        ++j;
        y >>= 1;
    }
    if (c > 32)
        c = 32;
    unsigned w = 1 << i, h = 1 << j;
    unk0 = w;
    unk4 = h;
    unk8 = c;
    unkC = d;
    unk10 = e;
    unk14 = 1.0f / (float)w;
    unk18 = 1.0f / (float)h;
    GImage *p = new GImage(GImageBase::Image_A_8, (f + 3) & ~3, g);
    if (unk2bc)
        unk2bc->Release();
    unk2bc = p;
    *(ZeroState *)&unk2c0 = ZeroState(f, g);
    unk72c.FUN_009DD6E0(0, c, a, b, d);
}

struct GFxVertexInterface
{
    virtual ~GFxVertexInterface();
    virtual void Set(char *, float, float, int);
    virtual void unk08();
    virtual void Get(char *, float *, float *);
    virtual void unk10();
    virtual void SetIndex(char *, int);
    virtual int GetOther(char *);
    virtual int GetIndex(char *);
};
struct Format
{
    int unk0, unk4;
    GFxVertexInterface *unk8;
};
struct Result
{
    char *unk0;
    GFxVertexInterface *unk4;
    __forceinline Result(char *p, GFxVertexInterface *f) : unk0(p), unk4(f)
    {
    }
    __forceinline void Set(float x, float y, int other, int value) const
    {
        GFxVertexInterface *f = unk4;
        char *p = unk0;
        f->Set(p, x, y, other);
        f->SetIndex(p, value);
    }
};
struct Array
{
    unsigned unk0, unk4;
    char *unk8;
    Format *unkC;
    Result FUN_009E3590();
    __forceinline Result At(int i)
    {
        return Result(unk8 + unkC->unk4 * i, unkC->unk8);
    }
};
template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size, capacity;
    void Resize(unsigned);
};
typedef struct
{
    Array *unk0;
    GArrayDataBase<int> unk4;
    int FUN_009EC340(int, int);
} Anonymous;
// Finds or appends a vertex and links its index.
// From src/ThirdParty_Scaleform/0x009EC340_FUN_009EC340.cpp
// FUNCTION: 0x009EC340
int Anonymous::FUN_009EC340(int index, int value)
{
    Result v = unk0->At(index);
    GArrayDataBase<int> &links = unk4;
    if (links.data[index] == -1)
    {
        links.data[index] = index;
        v.unk4->SetIndex(v.unk0, value);
        return index;
    }
    if (v.unk4->GetIndex(v.unk0) == value)
        return index;
    while (links.data[index] != index)
    {
        index = links.data[index];
        v = unk0->At(index);
        if (v.unk4->GetIndex(v.unk0) == value)
            return index;
    }
    v = unk0->At(index);
    int other = v.unk4->GetOther(v.unk0);
    float x, y;
    v.unk4->Get(v.unk0, &x, &y);
    links.data[index] = unk0->unk0;
    int result = unk0->unk0;
    unsigned n = links.size + 1;
    links.Resize(n);
    links.data[n - 1] = result;
    unk0->FUN_009E3590().Set(x, y, other, value);
    return result;
}
