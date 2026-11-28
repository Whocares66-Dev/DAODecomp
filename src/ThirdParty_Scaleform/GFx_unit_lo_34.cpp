#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

class GFxFont : public GRefCountBaseImpl
{
  public:
    virtual ~GFxFont() throw();
    float unk10, unk14, unk18;
    int unk1C;
    __forceinline GFxFont() throw()
    {
        unk10 = 0.0;
        unk14 = 0.0;
        unk18 = 0.0;
        unk1C = 0;
        SetRefCountMode(1);
    }
};
template <class T, int N> class GPodBVector
{
  public:
    int unk0, unk4, unk8, unkC, unk10;
    __forceinline GPodBVector() throw() : unk0(0), unk4(0), unk8(0), unkC(0), unk10(0x100)
    {
    }
};
class Stub
{
  public:
    void SetDword_0x0(unsigned int) throw();
};
template <class T> class GFxCompactedFont : public GRefCountBaseImpl
{
  public:
    virtual ~GFxCompactedFont() throw();
    Stub unk10;
    int pad14[4];
    int unk24, unk28, unk2C;
    __forceinline GFxCompactedFont(T *p) throw()
    {
        unk10.SetDword_0x0((unsigned int)p);
        unk24 = 0;
        unk28 = 0;
        unk2C = 0;
    }
};
// The compacted glyph data's own block (both instantiations share the deleting
// destructor 0x00960550).
template <class T> GFxCompactedFont<T>::~GFxCompactedFont() throw()
{
    if (unk2C)
        GMemory::Free((void *)unk2C);
}
class GFxFontDataCompactedSwf : public GFxFont
{
  public:
    virtual ~GFxFontDataCompactedSwf() throw();
    int unk20;
    GPodBVector<unsigned char, 12> unk24;
    GFxCompactedFont<GPodBVector<unsigned char, 12> > unk38;
    int pad68[5];
    int unk7C;
    GFxFontDataCompactedSwf();
};
// Initializes the compacted SWF font and its storage.
// From src/ThirdParty_Scaleform/0x00960ED0_FUN_00960ED0.cpp
// FUNCTION: 0x00960ED0
GFxFontDataCompactedSwf::GFxFontDataCompactedSwf() : unk20(0), unk38(&unk24), unk7C(0)
{
}

template <class T> struct GPodVector
{
    unsigned size, unk04;
    T *volatile data;
};

struct FUN_0095E070_Data
{
    GPodVector<unsigned char> *volatile buffer;
    unsigned FUN_0095E070(unsigned, unsigned *);

    __forceinline unsigned char ByteAt(unsigned i) const
    {
        GPodVector<unsigned char> *b = const_cast<GPodVector<unsigned char> *&>(buffer);
        return const_cast<unsigned char *&>(b->data)[i];
    }
    __forceinline unsigned Read16(unsigned offset)
    {
        return ByteAt(offset) | (ByteAt(offset + 1) << 8);
    }

    __forceinline unsigned Read32(unsigned offset)
    {
        unsigned char *p = buffer->data + offset;
        return p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
    }
};

template <class T> struct GFxCompactedFont;

template <> struct GFxCompactedFont<GPodVector<unsigned char> >
{
    char pad[16];
    FUN_0095E070_Data decoder;
    unsigned unk14, unk18, unk1C, unk20, unk24, unk28;
    unsigned char *unk2C;
    unsigned unk30, unk34;
    float unk38, unk3C, unk40;
    unsigned FUN_009613D0(unsigned);
};

__forceinline unsigned StringLength(GPodVector<unsigned char> *b, unsigned pos)
{
    unsigned n = 0;
    if (const_cast<unsigned char *&>(b->data)[pos])
    {
        const unsigned char *p = b->data + pos;
        do
        {
            ++p;
            ++n;
        } while (*p);
    }
    return n;
}

// Reads a font record and locates its associated data.
// From src/ThirdParty_Scaleform/0x009613D0_FUN_009613D0.cpp
// FUNCTION: 0x009613D0
unsigned GFxCompactedFont<GPodVector<unsigned char> >::FUN_009613D0(unsigned pos)
{
    GPodVector<unsigned char> *initial = decoder.buffer;
    if (initial->size < pos + 15)
        return 0;

    unsigned len = StringLength(initial, pos);
    ++len;
    unk24 = 0;
    if ((unsigned)len > unk28)
    {
        if (unk2C)
            GMemory::Free(unk2C);
        unk28 = len;
        unk2C = len ? (unsigned char *)GMemory::Alloc(len) : 0;
    }
    unk24 = len;
    for (unsigned i = 0; i < unk24; ++i)
        unk2C[i] = decoder.buffer->data[pos + i];

    unsigned n = pos + unk24;
    unk30 = decoder.Read16(n);
    n += 2;
    unk34 = decoder.Read16(n);
    n += 2;
    unk38 = (short)decoder.Read16(n);
    n += 2;
    unk3C = (short)decoder.Read16(n);
    n += 2;
    unk40 = (short)decoder.Read16(n);
    n += 2;
    unk14 = decoder.Read32(n);
    n += 4;
    n += decoder.Read32(n) + 4;
    unk18 = n;
    unsigned end = n + unk14 * 8;
    end += decoder.FUN_0095E070(end, &unk1C);
    unk20 = end;
    return end + unk1C * 6 - pos;
}

struct GFxChild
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
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void SetFlag(int flag);
};
struct ChildEntry
{
    int unk0;
    GFxChild *child;
};
struct GFxSprite
{
    char pad0[0x8e];
    char flag8E;
    char pad1[0xa4 - 0x8f];
    ChildEntry *children;
    int childCount;
    void FUN_00966BA0(int flag);
};

// Sets the flag at +0x8E and forwards it to every child via virtual slot 0x9c.
// From src/ThirdParty_Scaleform/0x00966BA0_FUN_00966BA0.cpp
// FUNCTION: 0x00966BA0
void GFxSprite::FUN_00966BA0(int flag)
{
    int n = childCount;
    int i = 0;
    flag8E = (char)flag;
    for (; i < n; i++)
    {
        children[i].child->SetFlag(flag);
    }
}

struct Obj;
struct Info
{
    int unk0;
    void(__fastcall *destroy)(Obj *, void *);
};
struct Obj
{
    int unk0;
    int unk4;
    Info *info;
};
struct Block
{
    int pad[32];
    Block *next;
};
template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size;
    unsigned capacity;
    void Clear();
};
struct State
{
    Obj **current;
    Obj **last;
    int unk8;
    int unkC;
    GArrayDataBase<Block *> blocks;
    Block *freeBlocks;
    void Pop(unsigned n);
    void FUN_0096BCD0();
};
// Empties the segmented stack and releases its blocks.
// From src/ThirdParty_Scaleform/0x0096BCD0_FUN_0096BCD0.cpp
// FUNCTION: 0x0096BCD0
void State::FUN_0096BCD0()
{
    Pop((current - last) + (blocks.size - 1) * 32);
    Obj *&top = *current;
    if (top)
        top->info->destroy(top, 0);
    Block *block = blocks.data[blocks.size - 1];
    block->next = freeBlocks;
    freeBlocks = block;
    do
    {
        Block *old = freeBlocks;
        Block *next = old->next;
        GMemory::Free(old);
        freeBlocks = next;
    } while (freeBlocks);
    blocks.Clear();
}

struct EventKey
{
    unsigned type, data;
    union {
        int word;
        struct
        {
            short s;
            char b2, b3;
        };
    };
    union {
        int tail;
        struct
        {
            char b4, b5;
        };
    };
};

struct GFxHolder
{
    int pad[2];
    char *end;
    char *start;
    int pad10[3];
    int count;
};
bool FUN_00934040(GASValue *, GASValue *, void *, GFxHolder *, int, int, int);
struct Array
{
    GASValue *data;
    unsigned count;
    int capacity;
};
struct Entry
{
    EventKey key;
    Array values;
};
struct Slot
{
    int next;
    Entry entry;
};
struct TableData
{
    unsigned count;
    unsigned mask;
    Slot slots[1];
};
struct Table
{
    TableData *data;
    int FUN_0097C010(const EventKey *key, unsigned bucket) const;

    __forceinline Array *Find(const EventKey *key) const
    {
        TableData *d = data;
        if (!d)
            return 0;

        unsigned hash = key->data;
        if (key->type & 0x20000)
            hash ^= key->s;
        int index = FUN_0097C010(key, d->mask & hash);
        if (index < 0)
            return 0;

        Entry *entry = &d->slots[index].entry;
        return entry ? &entry->values : 0;
    }
};
struct GFxCharacter
{
    virtual void vf00();
    int unk4[26];
};

struct GFxASCharacter : GFxCharacter, GASObjectInterface
{
    int interfacePadding[5];
    Table table;
    bool FUN_0097E030(GFxHolder *, const EventKey *);
};

__forceinline void Invoke(GASValue *item, GFxASCharacter *self, GFxHolder *holder)
{
    GASObjectInterface *object = static_cast<GASObjectInterface *>(self);
    int top = ((holder->end - holder->start) >> 4) - 31 + holder->count * 32;
    FUN_00934040(item, 0, object, holder, 0, top, 0);
}

// Looks up the event's handlers and invokes each one with the character as its
// receiver.
// From src/ThirdParty_Scaleform/0x0097E030_FUN_0097E030.cpp
// FUNCTION: 0x0097E030
bool GFxASCharacter::FUN_0097E030(GFxHolder *holder, const EventKey *value)
{
    GFxASCharacter *self = this;
    EventKey key;
    unsigned type = value->type;
    if (type == 0x40 || type == 0x80)
    {
        key.type = type;
        key.data = 0;
        key.s = 0;
        key.b2 = 0;
        key.b3 = -1;
        key.b4 = 0;
        key.b5 = 0;
    }
    else
    {
        key = *value;
    }

    Array *values = self->table.Find(&key);
    if (values)
    {
        unsigned count = values->count;
        for (unsigned j = 0; j < count; ++j)
            Invoke(&values->data[j], self, holder);
        return true;
    }
    return false;
}

struct Data
{
    signed char *bytes;
    int pad[3];
    unsigned flags;
};
int __stdcall FUN_0090E7B0(int *value);
struct Object
{
    Data *data;
    int FUN_0097FD20(int index);
};
// From src/ThirdParty_Scaleform/0x0097FD20_FUN_0097FD20.cpp
// FUNCTION: 0x0097FD20
int Object::FUN_0097FD20(int index)
{
    Data *d = data;
    if (d->flags & 0x08000000)
        return d->bytes[index];
    int i = index;
    int value = (int)d->bytes;
    int result;
    do
    {
        result = FUN_0090E7B0(&value);
        --i;
        if (!result)
            return 0;
    } while (i >= 0);
    return result;
}
