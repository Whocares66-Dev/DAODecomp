#include <new>
#include "gfx/GMemory.h"

struct RefCountedObject;
void __fastcall FUN_00948990(RefCountedObject *);

struct Data
{
    struct Element
    {
        RefCountedObject *ptr;

        Element() : ptr(0)
        {
        }
        ~Element()
        {
            if (ptr)
                FUN_00948990(ptr);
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
    void FUN_00960580(unsigned count);
};

// Resizes the pointer array, releasing removed references and clearing new
// entries.

struct PageTable
{
    int pad0[3];
    unsigned char **pages;
};

struct Reader
{
    PageTable *object;
    unsigned GetByte(unsigned index) const;
};

class PagedByteReader
{
  public:
    PagedByteReader(PageTable *p);
    void FUN_0095F1A0(unsigned idx);

    PageTable *obj;
    unsigned unk04;
    short unk08, unk0A, unk0C, unk0E;
    int pad10[6];
};

struct HorizontalBounds
{
    short left, right;
};

template <class T, int N> class GPodBVector;

// This is the font member at GFxFontDataCompactedSwf + 0x38.
template <class T> struct GFxCompactedFont
{
    char pad0[0x10];
    Reader reader;
    unsigned unk14;
    unsigned unk18;

    __forceinline HorizontalBounds ReadHorizontalBounds(unsigned idx)
    {
        HorizontalBounds bounds;
        PagedByteReader decoder(reader.object);
        unsigned entry = unk18 + idx * 8;
        decoder.FUN_0095F1A0(reader.GetByte(entry + 4));

        bounds.left = decoder.unk08;
        bounds.right = decoder.unk0C;
        if (bounds.left >= bounds.right || decoder.unk0A >= decoder.unk0E)
        {
            unsigned char **pages = reader.object->pages;
            unsigned offset = entry + 2;
            bounds.left = 0;
            unsigned short width = (unsigned short)(pages[(offset + 1) >> 12][(offset + 1) & 0xfff] << 8);
            width |= pages[offset >> 12][offset & 0xfff];
            bounds.right = (short)width;
        }
        return bounds;
    }

    float FUN_009606C0(unsigned idx);
};

// Returns the width of the rectangle for entry idx.

struct Edge
{
    unsigned type;
    int x, y, cx, cy;
};
typedef struct
{
    int unk0, unk4, unk8, unkC, unk10, unk14, unk18, unk1C, unk20;
    unsigned char unk24;
    int FUN_0095F3D0(int, Edge *);
    void FUN_00960A50(Edge *);
} Unnamed;
// Decodes an edge and accumulates its coordinates.

struct Buffer
{
    int pad[2];
    unsigned char *data;
};
struct FUN_0095F310_Data
{
    int pad0[2];
    short a, b, c, d;
    int pad1[6];
    void SetDword_0x0(Buffer *);
    void FUN_0095F220(unsigned);
    void Convert(float *);
};
struct FUN_00960B20_Data
{
    int pad[4];
    Buffer *buffer;
    int unk14;
    int offset;
    void FUN_00960B20(int index, float *out);
};
// Reads a rectangle and converts its coordinates to floats.

class ScaleformReader
{
  public:
    int unk0, unk4, unk8, unkC, unk10, unk14, unk18, unk1C, unk20;
    char unk24;
    int FUN_0095F9A0(int, int *);
    void FUN_00960C10(int *);
};
// Updates the coordinates and stream position from a decoded command.

struct HEntry
{
    int next;
    unsigned short key;
    unsigned short pad;
};
struct HTable
{
    int unk0;
    unsigned mask;
    HEntry e[1];
};

struct HashIndex
{
    HTable *t;
    unsigned FUN_00960E10(const unsigned short *k, unsigned idx);
};

// Looks up key *k in a chained hash table, starting at bucket idx; returns
// entry index or -1.

struct HashObject
{
    unsigned FUN_00961670(unsigned mask);
};

struct DAOHashNode
{
    unsigned next;
    struct Key
    {
        short first;
        short second;
    } key;
    unsigned unk8;

    __forceinline unsigned MaskedHash(unsigned mask) const
    {
        unsigned count = sizeof(key);
        unsigned hash = 0x1505;
        const unsigned char *bytes = reinterpret_cast<const unsigned char *>(&key);
        do
        {
            hash *= 0x1003f;
            --count;
            hash += bytes[count];
        } while (count > 0);
        return hash & mask;
    }
};

struct DAOHashTable
{
    int unk0;
    unsigned mask;
    DAOHashNode nodes[1];
};

class DAOHashOwner
{
  public:
    DAOHashTable *table;
    unsigned FUN_009617F0(const DAOHashNode::Key &key, unsigned bucket);
};

// Searches the bucket chain for the index of a matching pair of 16-bit keys.

struct HashEntry
{
    unsigned next;
    unsigned value;
    unsigned unk8;
    unsigned unkC;

    __forceinline unsigned Hash() const
    {
        unsigned count = sizeof(value);
        unsigned hash = 0x1505;
        const unsigned char *bytes = reinterpret_cast<const unsigned char *>(&value);
        do
        {
            hash = hash * 0x1003f + bytes[--count];
        } while (count > 0);
        return hash;
    }
};

struct HashTableData
{
    unsigned unk0;
    unsigned mask;
    HashEntry entries[1];
};

struct HashTable
{
    HashTableData *data;
    unsigned FUN_00961B90(const unsigned *const *key, unsigned index) const;
};

// Searches a bucket chain and returns the matching entry's index or -1.

// From src/ThirdParty_Scaleform/0x00960580_FUN_00960580.cpp
// FUNCTION: 0x00960580
void Data::FUN_00960580(unsigned count)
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

// From src/ThirdParty_Scaleform/0x009606C0_FUN_009606C0.cpp
// FUNCTION: 0x009606C0
template <> float GFxCompactedFont<GPodBVector<unsigned char, 12> >::FUN_009606C0(unsigned idx)
{
    HorizontalBounds bounds = ReadHorizontalBounds(idx);
    return (float)(bounds.right - bounds.left);
}

// From src/ThirdParty_Scaleform/0x00960A50_FUN_00960A50.cpp
// FUNCTION: 0x00960A50
void Unnamed::FUN_00960A50(Edge *e)
{
    unk20 += FUN_0095F3D0(unk20, e);
    switch (e->type)
    {
    case 0:
        unk10 += e->x;
        e->type = 2;
        e->x = unk10;
        e->y = unk14;
        break;
    case 1:
        unk14 += e->x;
        e->type = 2;
        e->x = unk10;
        e->y = unk14;
        break;
    case 2:
        unk10 += e->x;
        unk14 += e->y;
        e->x = unk10;
        e->y = unk14;
        break;
    case 3:
        unk10 += e->x;
        unk14 += e->y;
        e->x = unk10;
        e->y = unk14;
        unk10 += e->cx;
        unk14 += e->cy;
        e->cx = unk10;
        e->cy = unk14;
    }
    if (unk1C)
        --unk1C;
    if (!unk1C && unk24)
        unk4 = unk20;
}

// From src/ThirdParty_Scaleform/0x00960B20_FUN_00960B20.cpp
// FUNCTION: 0x00960B20
void FUN_00960B20_Data::FUN_00960B20(int index, float *out)
{
    FUN_0095F310_Data rect;
    rect.SetDword_0x0(buffer);
    int pos = offset + index * 8;
    unsigned char *p = buffer->data + pos + 4;
    unsigned v = (((p[3] << 8) | p[2]) << 8 | p[1]) << 8 | p[0];
    rect.FUN_0095F220(v);
    if (rect.a >= rect.c || rect.b >= rect.d)
    {
        rect.d = 0;
        rect.b = 0;
        rect.a = 0;
        p = buffer->data + pos + 2;
        rect.c = (p[1] << 8) | p[0];
    }
    rect.Convert(out);
}

// From src/ThirdParty_Scaleform/0x00960C10_FUN_00960C10.cpp
// FUNCTION: 0x00960C10
void ScaleformReader::FUN_00960C10(int *p)
{
    unk20 += FUN_0095F9A0(unk20, p);
    switch (*p)
    {
    case 0:
        unk10 += p[1];
        *p = 2;
        p[1] = unk10;
        p[2] = unk14;
        break;
    case 1:
        unk14 += p[1];
        *p = 2;
        p[1] = unk10;
        p[2] = unk14;
        break;
    case 2:
        unk10 += p[1];
        unk14 += p[2];
        p[1] = unk10;
        p[2] = unk14;
        break;
    case 3:
        unk10 += p[1];
        unk14 += p[2];
        p[1] = unk10;
        p[2] = unk14;
        unk10 += p[3];
        unk14 += p[4];
        p[3] = unk10;
        p[4] = unk14;
        break;
    }
    if (unk1C)
        --unk1C;
    if (!unk1C && unk24)
        unk4 = unk20;
}

// From src/ThirdParty_Scaleform/0x00960E10_FUN_00960E10.cpp
// FUNCTION: 0x00960E10
unsigned HashIndex::FUN_00960E10(const unsigned short *k, unsigned idx)
{
    HTable *tb = t;
    HEntry *e = &tb->e[idx];
    unsigned r = idx;
    if (e->next != -2 && (e->key & tb->mask) == idx)
    {
        for (;;)
        {
            if ((e->key & tb->mask) == idx && e->key == *k)
                return r;
            r = e->next;
            if (r == 0xffffffff)
                return 0xffffffff;
            e = &tb->e[r];
        }
    }
    return 0xffffffff;
}

// From src/ThirdParty_Scaleform/0x00961670_FUN_00961670.cpp
// FUNCTION: 0x00961670
unsigned HashObject::FUN_00961670(unsigned mask)
{
    unsigned count = 4;
    unsigned result = 0x1505;
    do
    {
        result *= 0x1003f;
        --count;
        result += *((unsigned char *)this + count + 4);
    } while (count > 0);
    return result & mask;
}

// From src/ThirdParty_Scaleform/0x009617F0_FUN_009617F0.cpp
// FUNCTION: 0x009617F0
unsigned DAOHashOwner::FUN_009617F0(const DAOHashNode::Key &key, unsigned bucket)
{
    const DAOHashTable *t = table;
    unsigned result = bucket;
    const DAOHashNode *node = &t->nodes[bucket];
    const unsigned mask = t->mask;
    if (node->next != static_cast<unsigned>(-2) && node->MaskedHash(mask) == bucket)
    {
        for (;;)
        {
            if (node->MaskedHash(mask) == bucket && node->key.first == key.first && node->key.second == key.second)
                return result;
            result = node->next;
            if (result == 0xffffffff)
                break;
            node = &t->nodes[result];
        }
    }
    return 0xffffffff;
}

// From src/ThirdParty_Scaleform/0x00961B90_FUN_00961B90.cpp
// FUNCTION: 0x00961B90
unsigned HashTable::FUN_00961B90(const unsigned *const *key, unsigned index) const
{
    const HashTableData *table = data;
    unsigned result = index;
    const HashEntry *entry = &table->entries[index];
    const unsigned mask = table->mask;
    if (entry->next != -2)
    {
        unsigned hash = entry->Hash();
        if ((hash & mask) == index)
        {
            for (;;)
            {
                hash = entry->Hash();
                if ((hash & mask) == index && entry->value == **key)
                    return result;
                result = entry->next;
                if (result == -1)
                    break;
                entry = &table->entries[result];
            }
        }
    }
    return -1;
}
