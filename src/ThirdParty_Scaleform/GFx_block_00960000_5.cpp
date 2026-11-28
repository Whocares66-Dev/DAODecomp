#include "GRefCountBaseImpl.h"
#include "GFxResource.h"

struct PageTable
{
    int pad[3];
    unsigned char **pages;
};
struct Reader
{
    PageTable *object;
    int pad04;
    unsigned GetByte(unsigned index) const;
};
struct Decoder
{
    PageTable *table;
    unsigned unk04;
    unsigned short unk08, unk0A, unk0C, unk0E;
    int decode(unsigned value, unsigned *out);
    void FUN_0095F1A0(unsigned idx);
    void FUN_0095E000();
};
struct FUN_00960A10_owner
{
    int pad0[4];
    Reader reader;
    unsigned unk18;
    void FUN_00960A10(unsigned index, Decoder *decoder);
};

template <class T> struct GPodVector
{
    unsigned size, capacity;
    T *data;

    __forceinline const T &operator[](unsigned i) const
    {
        return data[i];
    }
};

template <class Buffer> struct FUN_0095E070_Data
{
    const Buffer *buffer;

    __forceinline unsigned Read32(unsigned offset) const
    {
        unsigned value = unsigned((*buffer)[offset + 3]) << 24;
        value |= unsigned((*buffer)[offset + 2]) << 16;
        value |= unsigned((*buffer)[offset + 1]) << 8;
        value |= (*buffer)[offset];
        return value;
    }
};

struct FUN_0095F310_Data
{
    void FUN_0095F370(int start);
};

template <class Buffer> struct GFxCompactedFont : GRefCountBaseImpl
{
    FUN_0095E070_Data<Buffer> decoder;
    unsigned glyphCount;
    unsigned glyphTableOffset;

    void FUN_00960BD0(unsigned index, FUN_0095F310_Data *reader) const;
};

// Reads the glyph's little-endian offset and initializes its contour decoder.

struct RefPayload
{
    int count;
    GFxResource *object;
};
struct RefInput
{
    void ***base;
    RefPayload *payload;
};
class ResourceRef
{
  public:
    void *vtable;
    int unk4;
    GFxResource *unk8;
    void Assign(const RefInput &);
};
struct HashObject
{
    unsigned FUN_00961670(unsigned);
};
struct GFxRecord4
{
    int unk0;
    ResourceRef value;
    GFxRecord4 &operator=(const GFxRecord4 &);
};
struct Table
{
    unsigned count, mask;
    GFxRecord4 entries[1];
};
class FUN_00961DC0_Context
{
  public:
    Table *table;
    void FUN_00961DC0(unsigned);
    void FUN_00963600(const RefInput &, unsigned);
};
// Inserts a resource reference into the hash table.

struct ResourceValue
{
    int unk0;
    GFxResource *unk4;
};
struct HashEntry
{
    unsigned next;
    unsigned value;
    ResourceValue resource;
};
struct HashTableData
{
    unsigned unk0;
    unsigned mask;
    HashEntry entries[1];
};
struct HashArg
{
    const unsigned *key;
    ResourceValue *value;
};
struct HashTable
{
    HashTableData *data;
    unsigned FUN_00961B90(const unsigned *const *, unsigned) const;
    void FUN_00963600(HashArg *, unsigned);
    void FUN_00963CF0(HashArg *);
};
// Inserts or replaces a resource value for a hashed key.

// From src/ThirdParty_Scaleform/0x00960A10_FUN_00960A10.cpp
// FUNCTION: 0x00960A10
void FUN_00960A10_owner::FUN_00960A10(unsigned index, Decoder *decoder)
{
    unsigned value = reader.GetByte(unk18 + index * 8 + 4);
    decoder->FUN_0095F1A0(value);
    unsigned *out = (unsigned *)((char *)decoder + 0x18);
    decoder->unk04 += decoder->decode(decoder->unk04, out);
    decoder->FUN_0095E000();
}

// From src/ThirdParty_Scaleform/0x00960BD0_FUN_00960BD0.cpp
// FUNCTION: 0x00960BD0
template <>
void GFxCompactedFont<GPodVector<unsigned char> >::FUN_00960BD0(unsigned index, FUN_0095F310_Data *reader) const
{
    reader->FUN_0095F370(decoder.Read32(glyphTableOffset + index * 8 + 4));
}

// From src/ThirdParty_Scaleform/0x00963600_FUN_00963600.cpp
// FUNCTION: 0x00963600
void FUN_00961DC0_Context::FUN_00963600(const RefInput &input, unsigned index)
{
    GFxRecord4 *empty;
    *(GFxRecord4 *volatile *)&empty = 0;
    if (!table)
        FUN_00961DC0(8);
    else if (table->count * 5 > table->mask * 4 + 4)
        FUN_00961DC0(table->mask * 2 + 2);
    index &= table->mask;
    ++table->count;
    Table *t = table;
    GFxRecord4 *entry = &t->entries[index];
    if (entry->unk0 == -2)
    {
        void *key = *input.base;
        int count = input.payload->count;
        GFxResource *obj = input.payload->object;
        if (!count && obj)
            obj->AddRef();
        entry->unk0 = -1;
        entry->value.vtable = key;
        entry->value.unk4 = count;
        entry->value.unk8 = (GFxResource *)obj;
        if (!count && obj)
        {
            obj->AddRef();
            ((GFxResource *)obj)->Release();
        }
    }
    else
    {
        unsigned next = index;
        do
        {
            next = (next + 1) & t->mask;
        } while (t->entries[next].unk0 != -2);
        empty = &t->entries[next];
        unsigned mask = t->mask;
        unsigned n = 4;
        unsigned char *bytes = (unsigned char *)&entry->value;
        unsigned hash = 0x1505;
        do
        {
            hash = hash * 0x1003f + bytes[--n];
        } while (n > 0);
        if ((hash & mask) == index)
        {
            if (empty)
                *empty = *entry;
            entry->value.Assign(input);
            entry->unk0 = next;
        }
        else
        {
            unsigned h = ((HashObject *)entry)->FUN_00961670(mask);
            GFxRecord4 *prev = &t->entries[h];
            while (prev->unk0 != index)
                prev = &t->entries[prev->unk0];
            if (empty)
                *empty = *entry;
            prev->unk0 = next;
            entry->value.Assign(input);
            entry->unk0 = -1;
        }
    }
}

// From src/ThirdParty_Scaleform/0x00963CF0_FUN_00963CF0.cpp
// FUNCTION: 0x00963CF0
void HashTable::FUN_00963CF0(HashArg *arg)
{
    unsigned count = 4;
    const unsigned *key = arg->key;
    unsigned hash = 0x1505;
    const unsigned char *bytes = reinterpret_cast<const unsigned char *>(key);
    do
    {
        hash = hash * 0x1003f + bytes[--count];
    } while (count > 0);
    HashTableData *table = data;
    if (table)
    {
        int index = FUN_00961B90(&arg->key, table->mask & hash);
        if (index >= 0)
        {
            unsigned *entry = &table->entries[index].value;
            entry[0] = *key;
            ResourceValue *value = arg->value;
            if (value->unk0 == 0 && value->unk4)
                reinterpret_cast<GFxResource *>(value->unk4)->AddRef();
            if (((ResourceValue *)(entry + 1))->unk0 == 0 && ((ResourceValue *)(entry + 1))->unk4)
                ((ResourceValue *)(entry + 1))->unk4->Release();
            ((ResourceValue *)(entry + 1))->unk0 = value->unk0;
            ((ResourceValue *)(entry + 1))->unk4 = value->unk4;
            return;
        }
    }
    FUN_00963600(arg, hash);
}
