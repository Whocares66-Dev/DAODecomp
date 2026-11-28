#include <intrin.h>
#include <math.h>
#include <new>

#pragma intrinsic(_ReadWriteBarrier)
namespace GMemory
{
void *__stdcall Alloc(unsigned);
void __stdcall Free(void *);
} // namespace GMemory
struct Holder;
void __fastcall FUN_0099E960(Holder *);
struct Entry
{
    int unk0;
    int unk4;
    unsigned short value;
    unsigned short unkA;
};
struct Table
{
    unsigned count;
    unsigned mask;
    Entry entries[1];
};
struct HashTable
{
    Table *table;
    void FUN_009D8080(const unsigned short *, unsigned);
    void FUN_009D8570(unsigned);
};
// Resizes the hash table and rehashes its occupied entries.

struct ChunkedByteBuffer
{
    unsigned int pos, count, capacity;
    unsigned char **pages;
    void FUN_009D79A0(unsigned int);
};
__forceinline void writeByteVol(ChunkedByteBuffer *p, unsigned char b)
{
    unsigned int page = p->pos >> 12;
    if (page >= p->count)
    {
        p->FUN_009D79A0(page);
        b = (volatile unsigned char &)b;
    }
    unsigned char x = b;
    unsigned int offset = p->pos & 0xfff;
    unsigned char *dest = p->pages[page];
    dest[offset] = x;
    ++p->pos;
}
__forceinline void writeByte(ChunkedByteBuffer *p, unsigned char b)
{
    unsigned int page = p->pos >> 12;
    if (page >= p->count)
        p->FUN_009D79A0(page);
    p->pages[page][p->pos & 0xfff] = b;
    ++p->pos;
}
__forceinline void lastByte(ChunkedByteBuffer *p, unsigned char b)
{
    unsigned int page = p->pos >> 12;
    unsigned char byte = b;
    if (page >= p->count)
        p->FUN_009D79A0(page);
    p->pages[page][p->pos & 0xfff] = byte;
    ++p->pos;
}
// Writes a 32-bit value as four bytes into the chunked buffer.

struct RefCountedObject;
void __fastcall FUN_009449A0(unsigned int *p);
void __fastcall FUN_00948990(RefCountedObject *p);
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
class GFxShapeWithStyles
{
  public:
    GFxShapeWithStyles(unsigned int value) throw();
};
struct GFxDrawingContext
{
    int unk0, unk4, unk8, unkC;
    GFxShapeWithStyles *unk10;
    int pad14[0x78 / 4];
    unsigned char unk8C;
    void Clear();
};

struct Temp28
{
    int v[7];
    void FUN_00946330(void *a, int *b);
};
struct Result24
{
    void *p[6];
    unsigned char unk18;
    volatile unsigned char unk19;
    short pad;
    void FUN_00947A50(int flag);
};
unsigned int *__fastcall FUN_0094CA60(unsigned int *p);
namespace GMemory
{
void __stdcall Free(void *ptr);
}
struct Frame
{
    Temp28 local;
    Result24 result;
};
struct Obj
{
    int pad[12];
};
// Initializes temporary state, processes two fields, and releases the result
// buffer.

struct Rect
{
    float a, b, c, d;
};
struct Matrix
{
    float v[6];
};
struct Color
{
    int v[8];
};
struct Context
{
    int a, b, c;
    Matrix m;
    Color color;
    int d, e, f;
};
struct GFxShapeBase
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void bounds(Rect *);
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void render(Context *);
    Rect rect;
    char pad14[0x18];
    unsigned char flags;
    char pad2d[0x33];
    int unk60;
    char pad64[8];
    int unk6c;
    void Display(Context *, int, int);
};
struct Object
{
    char pad[0x10];
    GFxShapeBase *shape;
    void FUN_009DBC80(int);
    void FUN_009DBD30(int, Matrix *, Color *, int, int);
};
// Updates the shape bounds and displays it using the supplied rendering state.

struct Stub9DBE60
{
    int unk0;
    unsigned unk4;
    unsigned unk8;
    bool Check() const;
};

struct FUN_009DBFD0_Entry
{
    int pad0[9];
    unsigned char flags;
    unsigned char pad25[3];
};

struct FUN_009DBFD0_Object
{
    FUN_009DBFD0_Entry *items;
    unsigned count;
    int pad8[4];
    unsigned char pad18;
    unsigned char state;

    bool Check();
};

// Scans entries until one has a low flag bit set and caches the result in
// state.

// From src/ThirdParty_Scaleform/0x009D8570_FUN_009D8570.cpp
// FUNCTION: 0x009D8570
void HashTable::FUN_009D8570(unsigned size)
{
    unsigned offset = 0;
    if (size <= offset)
    {
        FUN_0099E960((Holder *)this);
        return;
    }
    unsigned n;
    if (size < 8)
        n = 8;
    else
    {
        float f = (float)log((float)(size - 1));
        f = (float)(f / 0.6931471824645996);
        f = (float)(f + 1.0);
        n = 1 << (unsigned)f;
    }
    Table *replacement = 0;
    replacement = (Table *)GMemory::Alloc(n * 12 + 8);
    replacement->count = 0;
    replacement->mask = n - 1;
    for (unsigned i = 0; i < n; ++i)
        replacement->entries[i].unk0 = -2;
    if (table)
    {
        unsigned mask = table->mask;
        _ReadWriteBarrier();
        unsigned count = mask + 1;
        do
        {
            Entry *e = (Entry *)((char *)table + offset * 12 + 8);
            if (e->unk0 != -2)
            {
                const unsigned char *p = (const unsigned char *)&e->value;
                unsigned j = 2;
                unsigned hash = 0x1505;
                do
                {
                    hash = hash * 0x1003f + p[--j];
                } while (j > 0);
                ((HashTable *)&replacement)->FUN_009D8080(&e->value, hash);
                e->unk0 = -2;
            }
            ++offset;
        } while (--count);
        GMemory::Free(table);
    }
    table = replacement;
}

// From src/ThirdParty_Scaleform/0x009D88D0_FUN_009D88D0.cpp
// FUNCTION: 0x009D88D0
void __fastcall FUN_009D88D0(ChunkedByteBuffer **self, void *, unsigned int value)
{
    writeByte(*self, (unsigned char)value);
    writeByteVol(*self, (unsigned char)(value >> 8));
    writeByteVol(*self, (unsigned char)(value >> 16));
    lastByte(*self, (unsigned char)(value >> 24));
}

// From src/ThirdParty_Scaleform/0x009DB820_FUN_009DB820.cpp
// FUNCTION: 0x009DB820
void GFxDrawingContext::Clear()
{
    FUN_009449A0((unsigned int *)((char *)this + 0x14));
    GFxShapeWithStyles *shape;
    void *memory = GMemory::Alloc(0x88);
    if (memory != 0)
    {
        shape = new (memory) GFxShapeWithStyles(0x1fe2);
    }
    else
    {
        shape = 0;
    }
    if (unk10)
        FUN_00948990((RefCountedObject *)unk10);
    unk10 = shape;
    unk8C = 0;
}

// From src/ThirdParty_Scaleform/0x009DBC30_FUN_009DBC30.cpp
// FUNCTION: 0x009DBC30
void __fastcall FUN_009DBC30(Obj *self)
{
    Frame frame;
    FUN_0094CA60((unsigned int *)&frame.local);
    frame.result.unk19 = 1;
    frame.local.FUN_00946330((char *)self + 0x30, (int *)((char *)self + 0x3c));
    frame.result.FUN_00947A50(0);
    if (frame.result.p[0])
        GMemory::Free(frame.result.p[0]);
}

// From src/ThirdParty_Scaleform/0x009DBD30_FUN_009DBD30.cpp
// FUNCTION: 0x009DBD30
void Object::FUN_009DBD30(int a, Matrix *m, Color *c, int d, int e)
{
    FUN_009DBC80(0);
    GFxShapeBase *s = shape;
    if (s->unk60 || s->unk6c)
    {
        if (!(s->flags & 0x10))
        {
            Rect r;
            s->bounds(&r);
            float b = r.b, c = r.c, d = r.d;
            Rect *dest = &shape->rect;
            dest->a = r.a;
            dest->b = b;
            dest->c = c;
            dest->d = d;
            shape->flags |= 0x10;
        }
        Context ctx;
        ctx.a = a;
        ctx.b = 0;
        ctx.c = 0;
        ctx.m.v[0] = m->v[0];
        ctx.m.v[1] = m->v[1];
        ctx.m.v[2] = m->v[2];
        ctx.m.v[3] = m->v[3];
        ctx.m.v[4] = m->v[4];
        ctx.m.v[5] = m->v[5];
        ctx.color = *c;
        ctx.d = d;
        ctx.e = 0;
        ctx.f = 0;
        shape->render(&ctx);
        shape->Display(&ctx, e, 0);
    }
}

// From src/ThirdParty_Scaleform/0x009DBFD0_FUN_009DBFD0.cpp
// FUNCTION: 0x009DBFD0
bool FUN_009DBFD0_Object::Check()
{
    if (state == 0)
    {
        unsigned n = count;
        state = 0xff;
        for (unsigned i = 0; i < n; ++i)
        {
            if (items[i].flags & 7)
            {
                state = 1;
                break;
            }
        }
    }
    return state == 1;
}
