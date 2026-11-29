struct Entry
{
    int a, b, c;
};
struct Buffer
{
    int *data;
    int count;
    void FUN_00934B50(int n);
};
struct Owner
{
    char pad0[0xb4];
    Buffer entries;
    void FUN_00936C90(const Entry &value);
};
// From src/ThirdParty_Scaleform/0x00936C90_FUN_00936C90.cpp
// FUNCTION: 0x00936C90
void Owner::FUN_00936C90(const Entry &value)
{
    unsigned n = entries.count + 1;
    entries.FUN_00934B50(n);
    Entry *dst = (Entry *)entries.data + n - 1;
    *dst = value;
}

#include "gfx/GMemory.h"
#include "dao_vc8_intrin.h"

#pragma intrinsic(_ReadWriteBarrier)
struct Data
{
    void **items;
    unsigned size;
    unsigned capacity;
    void FUN_00985E80(unsigned);
};

__forceinline void ClearBuffer(Data *self, unsigned n, unsigned value)
{
    unsigned flags = value >> 30;
    if (flags)
    {
        if ((unsigned char)(flags >> 1) & 1)
        {
            if (n < (value & 0x3fffffff))
                return;
        }
        if ((flags & 1) && !n)
            return;
    }
    self->capacity = (value & 0xc0000000) | n;
    _ReadWriteBarrier();
    if (self->items)
        GMemory::Free(self->items);
    self->items = 0;
}

// Resizes the array, freeing discarded entries and initializing new ones.
// From src/ThirdParty_Scaleform/0x00936DD0_FUN_00936DD0.cpp
// FUNCTION: 0x00936DD0
void __fastcall FUN_00936DD0(Data *self, void *, unsigned n)
{
    unsigned initial = self->size;
    volatile unsigned old = initial;
    self->size = n;
    unsigned i = n;
    if (i < initial)
        do
        {
            int **slot = (int **)&self->items[i];
            int *p = *slot;
            if (p)
            {
                int count = p[1];
                for (unsigned j = 0; j <= (unsigned)count; ++j)
                {
                    int *q = (int *)((char *)*slot + j * 16 + 8);
                    if (*q != -2)
                        *q = -2;
                }
                GMemory::Free(*slot);
                *slot = 0;
            }
        } while (++i < (unsigned &)old);
    unsigned cap = self->capacity;
    unsigned c = cap & 0x3fffffff;
    if (!n)
    {
        ClearBuffer(self, 0, cap);
    }
    else if (self->size > c || self->size <= (c >> 1))
    {
        self->FUN_00985E80((self->size >> 2) + self->size);
    }
    for (unsigned j = old; j < n; ++j)
    {
        void **p = self->items + j;
        if (p)
            *p = 0;
    }
}

#include <intrin.h>

struct Object;

struct GASValue
{
    unsigned char type;
    unsigned char pad1, pad2, pad3;
    int unk4, unk8, unkC;
    GASValue *FUN_00982B90(Object *);
};

struct RefVtable
{
    void *unk0;
    void(__fastcall *release)(Object *, int);
};

struct Object
{
    int unk0;
    int unk4;
    RefVtable *unk8;
};

struct Context
{
    int pad0[4];
    int unk10[6];
    int pad28[0x268 / 4];
    Object *unk290;
};

int __fastcall FUN_0093ACF0(void *, void *, Object *, int, int, int);

struct FUN_0093CC80_Context
{
    int pad0[2];
    GASValue *unk8;
    GASValue *unkC;
    int pad10[2];
    GASValue **unk18;
    unsigned unk1C;
    int pad20[0x58 / 4];
    Context *unk78;

    GASValue *FUN_0093CC80(GASValue *, unsigned);
};

// Looks up a stack value and constructs the corresponding object value.
// From src/ThirdParty_Scaleform/0x0093CC80_FUN_0093CC80.cpp
// FUNCTION: 0x0093CC80
GASValue *FUN_0093CC80_Context::FUN_0093CC80(GASValue *out, unsigned index)
{
    GASValue *p = 0;
    unsigned count = unk8 - unkC;
    unsigned pages = unk1C;
    --pages;
    pages <<= 5;
    count += pages;
    if (index <= count)
    {
        unsigned n = count - index;
        p = unk18[n >> 5] + (n & 31);
    }

    int type;
    unsigned char v = p->type;
    switch (v)
    {
    case 2:
        type = 5;
        break;
    case 5:
        type = 3;
        break;
    default:
        switch (v)
        {
        case 3:
            type = 4;
            break;
        default:
            if (v == 4)
            {
                type = 4;
                break;
            }
            out->type = 0;
            return out;
        }
    }

    _ReadWriteBarrier();
    unsigned n = unk8 - unkC;
    n += (unk1C * 32) - 32;
    _ReadWriteBarrier();
    Context *c = unk78;
    Object *x = c->unk290;
    n -= index;
    Object *obj = (Object *)FUN_0093ACF0(this, c, x, (int)&c->unk10[type], 1, n);
    out->FUN_00982B90(obj);
    if (obj)
        obj->unk8->release(obj, 0);
    return out;
}

#include "gfx/GRefCount.h"
#include "GFxResource.h" // verified class header (tools/adopt.py)

struct GMatrix2D
{
    float a, b, c, d, e, f;
    void SetIdentity();
};
struct GFxResource;
struct State
{
    void FUN_009CEE50(int, GFxResource *, const float *);
};

int FUN_00990C10(int);
void __fastcall FUN_009449A0(unsigned *p)
{
    p[2] = 0;
    p[1] = 0;
    p[0] = 0;
    p[6] = 0;
    p[5] = 0;
    p[4] = 0;
    p[3] = 0;
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    *((unsigned char *)p + 0x34) = 0;
    *((unsigned char *)p + 0x35) = 0;
}
unsigned *__fastcall FUN_0094CA60(unsigned *p)
{
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    FUN_009449A0(p);
    return p;
}
struct GFxArrayData
{
    State *data;
    int size, capacity;
    void FUN_009478A0(unsigned);
};
struct FUN_00944980_context
{
    int a, b;
    short c, d;
    void FUN_00944980(unsigned short);
};
struct Image
{
    virtual void f0();
    virtual int width();
    virtual int height();
};
struct ImageResource : GFxResource
{
    Image *image;
};
struct Rect
{
    float x, y, w, h;
};
struct Path
{
    union {
        unsigned p[7];
        struct
        {
            int x, y, z;
        };
    };
    unsigned q[7];
    void FUN_00946840(int, int, int);
    void FUN_0094BE20(int, int, int);
    void FUN_00946330(FUN_00944980_context *, void *);
};
struct Array
{
    void *data;
    int size, capacity;
    void FUN_00947A50(unsigned);
};
struct ShapeImageHelper
{
    virtual void f0() = 0;
    virtual void f1() = 0;
    virtual void f2(Rect *) = 0;
    Rect rect;
    int pad14[6];
    unsigned char flags;
    char pad2d[15];
    int unk3c[5];
    FUN_00944980_context context;
    GFxArrayData array;
    int pad68[3];
    float unk74;
    __forceinline void SetRect(Rect *r, int w, int h)
    {
        flags |= 1;
        r->x = 0.0;
        r->y = 0.0;
        r->w = (float)(w * 20.0);
        r->h = (float)(h * 20.0);
        f2(r);
    }
    // Initializes the resource and builds its rectangular outline.
    // From src/ThirdParty_Scaleform/0x0094CF30_FUN_0094CF30.cpp
    // FUNCTION: 0x0094CF30
    __declspec(noinline) void FUN_0094CF30(GFxResource *resource, bool mode)
    {
        Image *image = static_cast<ImageResource *>(resource)->image;
        int w = image ? image->width() : 0;
        image = static_cast<ImageResource *>(resource)->image;
        int h = image ? image->height() : 0;
        array.FUN_009478A0(1);
        GMatrix2D matrix;
        matrix.SetIdentity();
        array.data->FUN_009CEE50(mode ? 0x41 : 0x43, resource, &matrix.a);
        SetRect(&rect, w, h);
        flags |= 0x10;
        unk74 = 0.0;
        context.FUN_00944980(0x20);
        flags |= 4;
        Path path;
        FUN_0094CA60(path.p);
        path.x = 0;
        path.y = 1;
        path.z = 0;
        path.FUN_00946840(0, 0, 0);
        int iw = FUN_00990C10(w);
        path.FUN_0094BE20(iw, 0, 0);
        int ih = FUN_00990C10(h);
        path.FUN_0094BE20(0, ih, 0);
        path.FUN_0094BE20(-iw, 0, 0);
        path.FUN_0094BE20(0, -ih, 0);
        path.FUN_00946330(&context, unk3c);
        Array *a = (Array *)&path.q[0];
        a->FUN_00947A50(0);
        if (a->data)
            GMemory::Free(a->data);
    }
};
void EmitShapeImage(ShapeImageHelper *p, GFxResource *r, bool b)
{
    p->FUN_0094CF30(r, b);
}

#include "gfx/GMemory.h"

struct Node;
struct NodeOps
{
    void(__fastcall *add)(Node *);
    void(__fastcall *release)(Node *, int);
};
struct Node
{
    int unk0, unk4;
    NodeOps *unk8;
};
struct Ref
{
    int count;
    char unk4;
};
struct Result
{
    Node *unk0;
    int unk4;
    float unk8, unkC, unk10, unk14;
    short unk18;
    char unk1A, unk1B;
};
class ScaleformTarget
{
  public:
    char pad0[0xab8];
    Node **unkAB8;
    unsigned unkABC;
    int unkAC0;
    Ref *unkAC4;
    Node *unkAC8;
    int unkACC;
    short unkAD0;
    char padAD2[2];
    float unkAD4, unkAD8, unkADC, unkAE0;
    void FUN_00952740();
    void FUN_00952810(Result *);
};
// Copies state and locates the referenced item in the target's array.
// From src/ThirdParty_Scaleform/0x00952810_FUN_00952810.cpp
// FUNCTION: 0x00952810
void ScaleformTarget::FUN_00952810(Result *out)
{
    if (!out->unk1B)
    {
        out->unk18 = unkAD0;
        float a = unkAD8, b = unkADC, c = unkAE0;
        out->unk8 = unkAD4;
        out->unkC = a;
        out->unk10 = b;
        out->unk14 = c;
        *(volatile char *)&out->unk1A = 0;
        FUN_00952740();
        out->unk4 = -1;
        if (unkAC8 && !unkAC4->unk4)
        {
            Ref *r = unkAC4;
            if (r && --r->count == 0)
                GMemory::Free(r);
            unkAC4 = 0;
            unkAC8 = 0;
        }
        Node *n = unkAC8;
        if (n)
        {
            n->unk8->add(n);
            n->unk8->add(n);
        }
        if (out->unk0)
            out->unk0->unk8->release(out->unk0, 0);
        out->unk0 = n;
        if (n)
        {
            n->unk8->release(n, 0);
            if (out->unk0)
            {
                unsigned count = unkABC;
                unsigned i = 0;
                if (i < count)
                {
                    Node **items = unkAB8;
                    do
                    {
                        if (*items == out->unk0)
                        {
                            out->unk4 = i;
                            break;
                        }
                        ++i;
                        ++items;
                    } while (i < count);
                }
            }
        }
        out->unk1B = 1;
    }
}

// Candidate for 0x0098B930 FUN_0098B930. Check: python tools/daocheck.py <this
// file> Allocates a 0x28-byte block with GMemory and constructs the object in
// it from (param_1, this).

#include "gfx/GMemory.h"

class GFxAllocOwner;

class GFxAllocated
{
  public:
    void *FUN_0098B550(int param_1, GFxAllocOwner *owner);
};

class GFxAllocOwner
{
  public:
    void *FUN_0098B930(int param_1);
};

// From src/ThirdParty_Scaleform/0x0098B930_FUN_0098B930.cpp
// FUNCTION: 0x0098B930
void *GFxAllocOwner::FUN_0098B930(int param_1)
{
    void *mem = GMemory::Alloc(0x28);
    if (mem != 0)
    {
        return ((GFxAllocated *)mem)->FUN_0098B550(param_1, this);
    }
    return 0;
}

#include <windows.h>
#include "GRefCountBaseImpl.h"
#include "GFxResource.h"

struct RefObject;
struct RefOps
{
    void(__thiscall *add)(RefObject *) throw();
    void(__fastcall *release)(RefObject *, int) throw();
};
struct RefObject
{
    int unk0, unk4;
    RefOps *unk8;
};
struct ScaleformWrapper
{
    void FUN_0099ED30(int) throw();
};
struct StringData
{
    int unk0, unk4;
    volatile LONG refs;
    __forceinline LONG DropRef()
    {
        return InterlockedExchangeAdd(&refs, -1) - 1;
    }
};
int **__fastcall FUN_0090F280(int **) throw();
struct GString
{
    StringData *data;
    __forceinline GString() throw()
    {
        FUN_0090F280((int **)this);
    }
    __forceinline ~GString() throw()
    {
        StringData *p = data;
        if (p->DropRef() == 0)
            GMemory::Free(p);
    }
};
struct FormatData
{
    int refs;
    ScaleformWrapper *wrapper;
    int unk8;
    StringData *string;
    int unk10;
    GFxResource *res14;
    GFxResource *res18;
};
__forceinline void SetMode(GRefCountBaseImpl *p) throw()
{
    p->SetRefCountMode(1);
}
__forceinline void ReleaseRef(RefObject *p) throw()
{
    if (p)
        p->unk8->release(p, 0);
}
__forceinline void ReleaseData(FormatData *p) throw()
{
    if (p && --p->refs == 0)
    {
        if (p->wrapper)
            p->wrapper->FUN_0099ED30((int)p);
        if (p->res18)
            p->res18->Release();
        if (p->res14)
            p->res14->Release();
        StringData *s = p->string;
        if (s->DropRef() == 0)
            GMemory::Free(s);
        GMemory::Free(p);
    }
}
struct GFxTextFormat : GRefCountBaseImpl
{
    GString unk10, unk14;
    RefObject *unk18;
    FormatData *unk1C;
    unsigned unk20;
    unsigned short unk24, unk26;
    unsigned char unk28, unk29;
    unsigned short unk2A;
    GFxTextFormat &FUN_00925AC0(const GFxTextFormat &) throw();
    GFxTextFormat *FUN_009A0EE0(GFxTextFormat *, const GFxTextFormat &) const throw();
    __forceinline GFxTextFormat() throw()
        : unk18(0), unk1C(0), unk20(0xff000000), unk24(0), unk26(0), unk28(0), unk2A(0)
    {
        SetMode(this);
    }
    __forceinline ~GFxTextFormat() throw()
    {
        ReleaseData(unk1C);
        ReleaseRef(unk18);
    }
};
struct CursorState
{
    int pad[3];
    RefObject *unkC;
    int unk10;
    struct Entries
    {
        unsigned *data;
        int count;
    } *entries;
    unsigned index;
    struct Fallback
    {
        int first;
        int count;
    } *fallback;
    unsigned cursor;
    struct Item
    {
        int unk0;
        unsigned start;
        unsigned length;
        GFxTextFormat *format;
    };
    Item *FUN_00987770() throw();
    void FUN_00987850(int) throw();
    __forceinline void Cleanup() throw()
    {
        if (unkC)
            unkC->unk8->release(unkC, 0);
    }
};
struct Target_009898A0 : CursorState
{
};
struct Owner_009898A0
{
    int pad[4];
    struct List
    {
        void FUN_0098A5B0(void *) throw();
    } list;
    int pad14[4];
    unsigned short version;
    Target_009898A0 *FUN_009898A0(Target_009898A0 *, int) throw();
    GFxTextFormat *FUN_0098B7D0(GFxTextFormat *) throw();
    void FUN_0098B960(Owner_009898A0 *, GFxTextFormat *, unsigned, unsigned);
};
GFxTextFormat *__fastcall FUN_0098B7D0(void *, void *, GFxTextFormat *volatile) throw();
struct Run
{
    unsigned start, length;
    RefObject *format;
    __forceinline void Cleanup() throw()
    {
        if (format)
            format->unk8->release(format, 0);
    }
};
// Applies a text format to a range of runs.
// From src/ThirdParty_Scaleform/0x0098B960_FUN_0098B960.cpp
// FUNCTION: 0x0098B960
void Owner_009898A0::FUN_0098B960(Owner_009898A0 *owner, GFxTextFormat *format, unsigned start, unsigned end)
{
    Owner_009898A0 *volatile self = this;
    Target_009898A0 cursor;
    FUN_009898A0(&cursor, start);
    if (end < start)
        end = start;
    int remaining;
    if (end == 0xffffffff)
        remaining = 0x7fffffff;
    else
    {
        remaining = end - start;
        if (remaining <= 0)
            goto finish;
    }
    do
    {
        if (cursor.cursor >= (unsigned)cursor.fallback->count)
            break;
        CursorState::Item *item = cursor.FUN_00987770();
        unsigned pos = item->start, length = item->length;
        unsigned from = start;
        if (from <= pos)
            from = pos;
        int storage[11];
        GFxTextFormat &temp = *(GFxTextFormat *)storage;
        temp.GFxTextFormat::GFxTextFormat();
        RefObject *result;
        if (item->format)
        {
            int mergedStorage[11];
            GFxTextFormat *merged = (GFxTextFormat *)mergedStorage;
            temp.FUN_00925AC0(*item->format->FUN_009A0EE0(merged, *format));
            merged->GFxTextFormat::~GFxTextFormat();
            result = (RefObject *)owner->FUN_0098B7D0(&temp);
        }
        else
            result = (RefObject *)owner->FUN_0098B7D0(format);
        unsigned count = remaining;
        unsigned available = length - from + pos;
        if (available < count)
            count = available;
        {
            Run run;
            run.start = from;
            run.length = count;
            if (result)
                result->unk8->add(result);
            run.format = result;
            Owner_009898A0 &destination = *self;
            destination.list.FUN_0098A5B0(&run);
            run.Cleanup();
        }
        remaining -= count;
        cursor.FUN_00987850(length + pos);
        if (result)
            result->unk8->release(result, 0);
        temp.GFxTextFormat::~GFxTextFormat();
    } while (remaining > 0);
finish:
    ++self->version;
    cursor.Cleanup();
}

#include <new>

struct RefObj
{
    int pad[3];
    int refs;
    unsigned hash;
    void FUN_009802B0();
};
struct Value
{
    unsigned char type, flags;
    short pad;
    int data[3];
    void FUN_00982A50(const Value &);
    void FUN_00983360();
    __forceinline Value(const Value &v)
    {
        FUN_00982A50(v);
        flags = v.flags;
    }
};
struct RefPtr
{
    RefObj *p;
};
struct Src
{
    RefPtr *ptr;
    Value *sub;
};
struct TempRef
{
    RefObj *p;
    __forceinline TempRef(RefObj *r) : p(r)
    {
        ++p->refs;
    }
};
struct Temp
{
    TempRef ref;
    Value val;
    __forceinline Temp(const Src &s) : ref(s.ptr->p), val(*s.sub)
    {
    }
};
struct Holder
{
    RefObj *ptr;
    Value sub;
    void Set(const Src &);
    __forceinline Holder(const Temp &t) : ptr(t.ref.p), sub((++t.ref.p->refs, t.val))
    {
    }
};
struct Obj
{
    int next;
    Holder value;
    Obj(const Obj &) throw();
};
struct Table
{
    unsigned count, mask;
    Obj entries[1];
};
struct Hash
{
    Table *table;
    void FUN_0099BD00(unsigned);
    void FUN_0099C2F0(const Src &, unsigned);
};
// Inserts a value into the hash table, resolving collisions.
// From src/ThirdParty_Scaleform/0x0099C2F0_FUN_0099C2F0.cpp
// FUNCTION: 0x0099C2F0
void Hash::FUN_0099C2F0(const Src &src, unsigned hash)
{
    volatile int dummy = 0;
    if (!table)
        FUN_0099BD00(8);
    else if (table->count * 5 > table->mask * 4 + 4)
        FUN_0099BD00(table->mask * 2 + 2);
    unsigned &h = hash;
    h &= table->mask;
    unsigned index = h;
    ++table->count;
    Table *t = table;
    Obj *entry = &t->entries[index];
    if (entry->next == -2)
    {
        Temp temp(src);
        entry->next = -1;
        entry->value.Holder::Holder(temp);
        if (temp.val.type >= 5)
            temp.val.FUN_00983360();
        RefObj *r = temp.ref.p;
        --r->refs;
        if (r->refs == 0)
            r->FUN_009802B0();
    }
    else
    {
        unsigned freeIndex = index;
        do
        {
            freeIndex = (freeIndex + 1) & t->mask;
        } while (t->entries[freeIndex].next != -2);
        Obj *dest = &t->entries[freeIndex];
        unsigned home = entry->value.ptr->hash & t->mask;
        Holder *holder = &entry->value;
        if (home == index)
        {
            if (dest)
                new (dest) Obj(*entry);
            holder->Set(src);
            entry->next = freeIndex;
        }
        else
        {
            Obj *prev = &t->entries[home];
            while (prev->next != index)
                prev = &t->entries[prev->next];
            if (dest)
                new (dest) Obj(*entry);
            prev->next = freeIndex;
            holder->Set(src);
            entry->next = -1;
        }
    }
}
