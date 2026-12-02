#include "gfx/GArray.h"
#include "GFxResource.h"
#include "GFxStream.h" // verified class header (tools/adopt.py)
#include "gfx/GRefCount.h"
#include <stddef.h>
#include "GFxVirtualPathIterator.h" // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"      // verified class header (tools/adopt.py)

struct Ref
{
    int pad[3];
    int count;
};
struct Key
{
    Ref *p;
    Key(const Key &x) : p(x.p)
    {
        ++p->count;
    }
};
struct State;
void __fastcall FUN_00980BF0(State *);
struct GASValue
{
    int data[3];
    void FUN_00980E00(const GASValue *, unsigned char);
};
struct Obj;
struct Ops
{
    void(__thiscall *add)(Obj *);
    void(__fastcall *release)(Obj *, int);
};
struct Obj
{
    int pad[2];
    Ops *ops;
};
struct Entry
{
    GASValue *(__cdecl *create)(GASValue *, void *);
    Obj *object;
};
Entry *__fastcall FUN_00939010(void *, Key);
// Looks up a cached object and creates it if needed.
// From src/ThirdParty_Scaleform/0x00939590_FUN_00939590.cpp
// FUNCTION: 0x00939590
Obj *__fastcall FUN_00939590(void *self, void *, const Key &key)
{
    Entry *entry = FUN_00939010(self, key);
    if (entry)
    {
        Obj **result = &entry->object;
        if (!*result)
        {
            GASValue temp, value;
            GASValue *src = entry->create(&temp, self);
            value.FUN_00980E00(src, 0);
            FUN_00980BF0((State *)&temp);
            entry = FUN_00939010(self, key);
            Obj *p = *(Obj **)&value;
            result = &entry->object;
            if (p)
                p->ops->add(p);
            if (*result)
                (*result)->ops->release(*result, 0);
            *result = p;
            FUN_00980BF0((State *)&value);
        }
        return *result;
    }
    return 0;
}

struct ResourceEntry
{
    int tag;
    GFxResource *resource;
};

struct ResourceKey
{
    unsigned value;
    __forceinline ResourceKey(unsigned id) : value(id)
    {
    }
    __forceinline ResourceKey(const ResourceKey &key) : value(key.value)
    {
    }
};

class ResourceTable
{
  public:
    bool FUN_0091A880(ResourceEntry *entry, ResourceKey key);
};

struct Data
{
    char pad0[12];
    ResourceEntry res;
    unsigned color;
    float x, y, height;
    unsigned short font;

    void FUN_00943420(GFxStream *stream, int count, int glyphBits, int advanceBits);
    float FUN_009431F0();
};

// The text record list (an array of 0x28-byte records); AddRecord allocates, initializes and appends one.
struct GFxStaticTextRecordList
{
    GArrayDataBase<Data *> Records;
    Data *AddRecord(); // 0x00943D70
};

struct Loader
{
    char pad0[0x28];
    ResourceTable *table;
    char pad2C[4];
    char stream[0x2b4 - 0x30];
    char pad2b4[0x310 - 0x2b4];
    GFxStream *streamPtr;

    __forceinline ResourceTable *GetTable()
    {
        return table;
    }
};

void FUN_00910540(GFxStream *, const char *, ...);

class FUN_00943DB0_this
{
  public:
    char pad0[0x10];
    GRectF rect;
    GRenderer::Matrix matrix;
    GFxStaticTextRecordList array;

    void FUN_00943DB0(Loader *, int);
};

// Reads text bounds, a transform and style changes, then appends each glyph
// run.
// From src/ThirdParty_Scaleform/0x00943DB0_FUN_00943DB0.cpp
// FUNCTION: 0x00943DB0
void FUN_00943DB0_this::FUN_00943DB0(Loader *loader, int tagType)
{
    GFxStream *stream = loader->streamPtr;
    if (!stream)
        stream = (GFxStream *)loader->stream;

    stream->ReadRect(&rect);
    FUN_00910540(stream, "  TextRect = { l: %f, t: %f, r: %f, b: %f }\n", (double)rect.Left, (double)rect.Top,
                 (double)rect.Right, (double)rect.Bottom);
    stream->ReadMatrix(&matrix);
    FUN_00910540(stream, "  mat:\n");
    stream->LogParseClass(matrix);

    unsigned glyphBits = stream->ReadU8(), advanceBits = stream->ReadU8();
    FUN_00910540(stream, "begin text records\n");

    bool pending = false;
    float height = 0;
    unsigned font = 0;
    struct Point
    {
        float x, y;
    };
    Point offset;
    offset.y = 0;
    ResourceEntry current = {0, 0};
    offset.x = 0;
    unsigned color;

    for (;;)
    {
        int n = stream->ReadU8();
        if (!n)
            break;

        if (!pending)
        {
            pending = true;
            bool hasFont = (n >> 3) & 1, hasColor = (n >> 2) & 1;
            bool hasY = (n >> 1) & 1, hasX = n & 1;
            FUN_00910540(stream, "  text style change\n");

            if (hasFont)
            {
                short raw = stream->ReadU16();
                unsigned key = (unsigned short)raw;
                font = raw & 0xffff;
                FUN_00910540(stream, "  HasFont: font id = %d\n", key);

                ResourceEntry tmp = {0, 0};
                loader->GetTable()->FUN_0091A880(&tmp, ResourceKey(key));
                if (!tmp.tag && tmp.resource)
                    ((GFxResource *)tmp.resource)->AddRef();
                if (!current.tag && current.resource)
                    current.resource->Release();
                current = tmp;
                if (!tmp.tag && tmp.resource)
                    tmp.resource->Release();
            }
            if (hasColor)
            {
                if (tagType == 11)
                    stream->ReadRgb((GColor *)&color);
                else
                    stream->ReadRgba((GColor *)&color);
                FUN_00910540(stream, "  HasColor\n");
            }
            if (hasX)
            {
                offset.x = (short)stream->ReadU16();
                FUN_00910540(stream, "  XOffset = %g\n", (double)offset.x);
            }
            if (hasY)
            {
                offset.y = (short)stream->ReadU16();
                FUN_00910540(stream, "  YOffset = %g\n", (double)offset.y);
            }
            if (hasFont)
            {
                height = stream->ReadU16();
                FUN_00910540(stream, "  TextHeight = %g\n", (double)height);
            }
        }
        else
        {
            pending = false;
            Data *run = array.AddRecord();
            if (run)
            {
                run->x = offset.x;
                run->y = offset.y;
                if (!current.tag && current.resource)
                    ((GFxResource *)current.resource)->AddRef();
                if (!run->res.tag && run->res.resource)
                    run->res.resource->Release();
                run->res = current;
                (volatile float &)run->height = height;
                run->color = color;
                (volatile unsigned short &)run->font = (unsigned short)font;
                run->FUN_00943420(stream, n, glyphBits, advanceBits);
                offset.x += run->FUN_009431F0();
            }
            FUN_00910540(stream, "  GlyphRecords: count = %d\n", n);
        }
    }

    FUN_00910540(stream, "end text records\n");
    if (!current.tag && current.resource)
        current.resource->Release();
}

class GFxShapeNoStyles;
class GFxPathData;

class GFxShapeNoStyles
{
  public:
    GFxVirtualPathIterator<GFxShapeNoStyles, GFxPathData> *vfunction20();
};
// From src/ThirdParty_Scaleform/0x00948CA0_FUN_00948CA0.cpp
// FUNCTION: 0x00948CA0
GFxVirtualPathIterator<GFxShapeNoStyles, GFxPathData> *GFxShapeNoStyles::vfunction20()
{
    GFxShapeNoStyles *shape = this;
    GFxVirtualPathIterator<GFxShapeNoStyles, GFxPathData> *p =
        (GFxVirtualPathIterator<GFxShapeNoStyles, GFxPathData> *)GMemory::Alloc(0x74);
    if (p != 0)
    {
        ((unsigned int *)p)[1] = 0x56471e89;
        ((unsigned int *)p)[2] = 0x9fe1234a;
        return ::new (p) GFxVirtualPathIterator<GFxShapeNoStyles, GFxPathData>(reinterpret_cast<PathSource *>(shape));
    }
    return 0;
}

class GFxConstShapeNoStyles;
class GFxSwfPathData;

class GFxConstShapeNoStyles
{
  public:
    GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData> *vfunction20();
};
// From src/ThirdParty_Scaleform/0x0094A1E0_FUN_0094A1E0.cpp
// FUNCTION: 0x0094A1E0
GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData> *GFxConstShapeNoStyles::vfunction20()
{
    GFxConstShapeNoStyles *shape = this;
    GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData> *p =
        (GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData> *)GMemory::Alloc(0xa4);
    if (p != 0)
    {
        ((unsigned int *)p)[1] = 0x56471e89;
        ((unsigned int *)p)[2] = 0x9fe1234a;
        return ::new (p) GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData>((int)shape);
    }
    return 0;
}

struct RefOps
{
    void(__thiscall *addRef)(GRefCountBaseImpl *);
    void(__fastcall *release)(GRefCountBaseImpl *, int);
};

struct GFxTextFormat : GRefCountBaseImpl
{
};
struct Value
{
    int next;
    unsigned bucket;
    GFxTextFormat *format;
};
struct Table
{
    unsigned count, mask;
    Value entries[1];
};
Value *__fastcall FUN_009869A0(Value *, void *, const Value *);
struct TempRef
{
    GFxTextFormat *p;
    __forceinline TempRef(GFxTextFormat *q) : p(q)
    {
        if (p)
            p->AddRef();
    }
    __forceinline ~TempRef() throw()
    {
        if (p)
            p->Release();
    }
    __forceinline void Assign(GFxTextFormat *&to) const throw()
    {
        if (p)
            p->AddRef();
        if (to)
            to->Release();
        to = p;
    }
};
struct TableRef
{
    Table *p;
    void FUN_00989BD0(unsigned);
    void FUN_0098B1F0(GFxTextFormat *const *, unsigned);
};
// Inserts a text format into the hash table.
// From src/ThirdParty_Scaleform/0x0098B1F0_FUN_0098B1F0.cpp
// FUNCTION: 0x0098B1F0
void TableRef::FUN_0098B1F0(GFxTextFormat *const *value, unsigned hash)
{
    volatile unsigned unused = 0;
    if (!p)
        FUN_00989BD0(8);
    else if (p->count * 5 > p->mask * 4 + 4)
        FUN_00989BD0(p->mask * 2 + 2);
    hash &= p->mask;
    ++p->count;
    Value *entry = &p->entries[hash];
    if (entry->next == -2)
    {
        GFxTextFormat *v = *value;
        if (v)
            v->AddRef();
        entry->next = -1;
        if (v)
            v->AddRef();
        entry->format = v;
        if (v)
            v->Release();
    }
    else
    {
        unsigned freeIndex = hash;
        do
        {
            freeIndex = (freeIndex + 1) & p->mask;
        } while (p->entries[freeIndex].next != -2);
        unsigned oldBucket = entry->bucket;
        Table *table = p;
        Value *dest = &p->entries[freeIndex];
        if (oldBucket == hash)
        {
            if (dest)
                ((Value * (__thiscall *)(Value *, const Value *)) FUN_009869A0)(dest, entry);
            {
                TempRef v(*value);
                v.Assign(entry->format);
            }
            entry->next = freeIndex;
        }
        else
        {
            Value *prev = &table->entries[oldBucket];
            while (prev->next != hash)
                prev = &table->entries[prev->next];
            if (dest)
                ((Value * (__thiscall *)(Value *, const Value *)) FUN_009869A0)(dest, entry);
            prev->next = freeIndex;
            {
                TempRef v(*value);
                v.Assign(entry->format);
            }
            entry->next = -1;
        }
    }
    entry->bucket = hash;
}
