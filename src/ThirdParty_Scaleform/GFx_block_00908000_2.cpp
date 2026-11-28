#include "gfx/GRefCount.h"
#include "GFxStream.h" // verified class header (tools/adopt.py)
#include "GFile.h"     // verified class header (tools/adopt.py)
#include "GFxState.h"  // verified class header (tools/adopt.py)
#include <windows.h>

struct Object;
struct Operations
{
    void(__fastcall *addref)(Object *);
    void(__fastcall *release)(Object *, int);
};
struct Object
{
    int unk0, unk4;
    Operations *unk8;
};
void FUN_0090A570();
void fill_input_buffer();
void skip_input_data();
void jpeg_resync_to_restart();
namespace Stub
{
void NoOp();
}
struct Source
{
    int unk0, unk4;
    void (*unk8)();
    void (*unkC)();
    void (*unk10)();
    void (*unk14)();
    void (*unk18)();
    Object *unk1C;
    char unk20;
};
// Initializes a JPEG source and retains its input object.

struct GFileRefVt
{
    void *slot0;
    void(__fastcall *Release)(struct GFile *s, int flag);
};

struct GFxWriteBuf
{
    int unk0;
    int used;
    int unk8;
    int unkC;
    int unk10;
    GFile *stream;
    char data[0x1000];
};

struct GFxWriter
{
    char pad[0x18];
    GFxWriteBuf *buf;
};

// Flushes the pending write buffer to the stream, then releases the stream and
// frees the buffer.

typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;

int jpeg_write_scanlines(void *cinfo, JSAMPARRAY scanlines, unsigned num_lines);

class GJPEGOutputImpl_jpeglib
{
  public:
    int pad0[2];
    void vfunction2(JSAMPROW row);
};

struct GFxInterface
{
    virtual void f0();
    virtual void f1();
    virtual void Release(int);
    virtual void f3();
    virtual void f4();
    virtual bool f5(int, int *);
};
struct Pair
{
    GFxInterface *object;
    int value;
};
struct GFxSource
{
    virtual void f0();
    virtual Pair *Get(Pair *);
    char pad[0x18];
    Pair pair;
};
struct EntryValue
{
    int flag;
    GFxSource *source;
};
// Retrieves a pair and invokes its interface when both operands are valid.

// Hash table lookup: finds the index of the entry whose key equals *key,
// starting at its home bucket.
struct HashEntry
{
    unsigned next;
    unsigned key;
};
struct HashTable
{
    unsigned count;
    unsigned mask;
    HashEntry entries[1];
};
struct HashSet
{
    HashTable *table;
    unsigned FindIndex(const unsigned *key, unsigned hash) const;
};

struct PairOut
{
    void *first;
    unsigned second;
};
struct RangeOwner
{
    unsigned *data;
    void Get(PairOut *out);
};

// From src/ThirdParty_Scaleform/0x0090AB80_FUN_0090AB80.cpp
// FUNCTION: 0x0090AB80
Source *__fastcall FUN_0090AB80(Source *self, int, Object *input)
{
    self->unk1C = 0;
    if (input)
        input->unk8->addref(input);
    if (self->unk1C)
        self->unk1C->unk8->release(self->unk1C, 0);
    self->unk1C = input;
    self->unk20 = 1;
    self->unk8 = FUN_0090A570;
    self->unkC = fill_input_buffer;
    self->unk10 = skip_input_data;
    self->unk14 = jpeg_resync_to_restart;
    self->unk18 = Stub::NoOp;
    self->unk4 = 0;
    self->unk0 = 0;
    return self;
}

// From src/ThirdParty_Scaleform/0x0090AD80_FUN_0090AD80.cpp
// FUNCTION: 0x0090AD80
void FUN_0090AD80(GFxWriter *w)
{
    GFxWriteBuf *b = w->buf;
    int n = 0x1000 - b->used;
    if (n > 0)
    {
        if (reinterpret_cast<int(__thiscall **)(GFile *, const void *, int)>(*reinterpret_cast<void ***>(b->stream))[9](
                b->stream, b->data, n) != n)
            return;
    }
    GFile *s = b->stream;
    if (s)
        s->Release();
    GMemory::Free(b);
    w->buf = 0;
}

// From src/ThirdParty_Scaleform/0x0090AF60_FUN_0090AF60.cpp
// FUNCTION: 0x0090AF60
void GJPEGOutputImpl_jpeglib::vfunction2(JSAMPROW row)
{
    jpeg_write_scanlines((char *)this + 8, (JSAMPARRAY)&row, 1);
}

// From src/ThirdParty_Scaleform/0x0090B110_FUN_0090B110.cpp
// FUNCTION: 0x0090B110
bool __fastcall FUN_0090B110(EntryValue *self, void *, int *arg)
{
    if (!self->flag)
    {
        Pair local;
        Pair *pair = self->source->Get(&local);
        bool result;
        if (pair->object && *arg)
            result = pair->object->f5(pair->value, arg);
        else
            result = false;
        if (local.object)
            local.object->Release(local.value);
        return result;
    }
    Pair *pair = &self->source->pair;
    if (pair->object && *arg)
        return pair->object->f5(pair->value, arg);
    return false;
}

// From src/ThirdParty_Scaleform/0x0090B2B0_FUN_0090B2B0.cpp
// FUNCTION: 0x0090B2B0
unsigned HashSet::FindIndex(const unsigned *key, unsigned hash) const
{
    const HashTable *t = table;
    const HashEntry *e = &t->entries[hash];
    unsigned idx = hash;
    if (e->next != 0xFFFFFFFE && ((e->key >> 6 ^ e->key) & t->mask) == hash)
    {
        for (;;)
        {
            unsigned k = e->key;
            if (((k >> 6 ^ k) & t->mask) == hash && k == *key)
                return idx;
            idx = e->next;
            if (idx == 0xFFFFFFFF)
                break;
            e = &t->entries[idx];
        }
    }
    return 0xFFFFFFFF;
}

// From src/ThirdParty_Scaleform/0x0090B7F0_FUN_0090B7F0.cpp
// FUNCTION: 0x0090B7F0
bool __fastcall FUN_0090B7F0(long *p)
{
    long *count = p + 1;
    long value = *count;
    while (value != 0)
    {
        if (InterlockedCompareExchange(count, value + 1, value) == value)
            return true;
        value = *count;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x0090B8C0_FUN_0090B8C0.cpp
// FUNCTION: 0x0090B8C0
void RangeOwner::Get(PairOut *out)
{
    unsigned count = 0;
    unsigned *p = data;
    if (p == 0)
    {
        out->first = 0;
        out->second = 0;
        return;
    }
    unsigned limit = p[1];
    p += 2;
    while (count <= limit && *p == 0xfffffffe)
    {
        p += 2;
        ++count;
    }
    out->first = this;
    out->second = count;
}
