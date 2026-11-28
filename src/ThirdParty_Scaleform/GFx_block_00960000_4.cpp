#include "GFxResource.h" // verified class header (tools/adopt.py)
#include "gfx/GRefCount.h"
#include <math.h>

template <class T> struct GPodVector;
struct Reader
{
    GPodVector<unsigned char> *data;
    unsigned pos;
    short unk8, unkA, unkC, unkE;
    int pad[6];
    Reader(GPodVector<unsigned char> *);
    void FUN_0095F220(int);
};
template <class T> struct GPodVector
{
    unsigned size, capacity;
    T *data;
    __forceinline const T &operator[](unsigned index) const
    {
        return data[index];
    }
};
typedef GPodVector<unsigned char> Data;
struct BufferReader
{
    Data *data;
    __forceinline unsigned Read(unsigned offset) const
    {
        return ((((*data)[offset + 3] << 8) | (*data)[offset + 2]) << 8 | (*data)[offset + 1]) << 8 | (*data)[offset];
    }
};
template <class T> struct GFxCompactedFont
{
    int pad[4];
    BufferReader reader;
    int unk14;
    int unk18;
    float FUN_00960880(int index);
};
// Decodes a record and returns its vertical extent when its bounds are valid.

struct ResourceResult;
class SlotOwner
{
  public:
    void FUN_0090D660(GFxResource **, unsigned);
};
struct ResourceResult
{
    GFxResource *resource;
    int unk4;
};
__forceinline GFxResource *Resolve(SlotOwner *param, unsigned id)
{
    ResourceResult result = {0, 0};
    param->FUN_0090D660((GFxResource **)&result, id);
    GFxResource *resource = result.resource;
    if (resource)
        resource->Release();
    return resource;
}
// Resolves a resource and returns its field at offset 0xC.

struct Entry
{
    int hash;
    unsigned key;
    int unk8;
    GFxResource *resource;
};
struct Table
{
    unsigned count;
    unsigned mask;
    Entry entries[1];
};
class FUN_00961DC0_Context
{
  public:
    Table *table;
    void FUN_00918B90();
    void FUN_009624F0(unsigned *, unsigned);
    void FUN_00961DC0(unsigned);
};
// Resizes a hash table and transfers its occupied entries.

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct HashObject
{
    unsigned next;
    unsigned key;
    float value;

    unsigned FUN_00961670(unsigned mask);

    __forceinline HashObject &operator=(const HashObject &rhs)
    {
        next = rhs.next;
        key = rhs.key;
        value = rhs.value;
        return *this;
    }
};

struct HashTableData
{
    unsigned count;
    unsigned mask;
    HashObject entries[1];
};

struct HashTable
{
    struct KeyValueRefs
    {
        const unsigned *key;
        const float *value;
    };

    HashTableData *data;
    void FUN_009616A0(unsigned capacity);
    void FUN_00962380(const KeyValueRefs *pair, unsigned hash);
};

// Inserts a key and value into the hash table, relocating an occupied slot if
// needed.

// From src/ThirdParty_Scaleform/0x00960880_FUN_00960880.cpp
// FUNCTION: 0x00960880
template <> float GFxCompactedFont<Data>::FUN_00960880(int index)
{
    Reader r(reader.data);
    int offset = this->unk18 + index * 8 + 4;
    unsigned value = this->reader.Read(offset);
    r.FUN_0095F220(value);
    if (r.unk8 < r.unkC)
    {
        if (r.unkA < r.unkE)
            goto done;
    }
    r.unkA = r.unkE = 0;
done:
    return float(int(r.unkE) - int(r.unkA));
}

// From src/ThirdParty_Scaleform/0x00960E70_FUN_00960E70.cpp
// FUNCTION: 0x00960E70
int __fastcall FUN_00960E70(int *self, void *, SlotOwner *param)
{
    GFxResource *resource = !self[4] ? (GFxResource *)self[5] : Resolve(param, self[5]);
    return resource ? ((int *)resource)[3] : 0;
}

// From src/ThirdParty_Scaleform/0x00961DC0_FUN_00961DC0.cpp
// FUNCTION: 0x00961DC0
void FUN_00961DC0_Context::FUN_00961DC0(unsigned size)
{
    if (size <= 0)
    {
        FUN_00918B90();
        return;
    }
    unsigned n;
    if (size < 8)
        n = 8;
    else
    {
        float x = (float)log((float)(size - 1));
        x = (float)(x / 0.6931471824645996);
        x = (float)(x + 1.0);
        n = 1 << (unsigned)x;
    }
    FUN_00961DC0_Context tmp;
    tmp.table = 0;
    tmp.table = (Table *)GMemory::Alloc(n * 16 + 8);
    tmp.table->count = 0;
    tmp.table->mask = n - 1;
    for (unsigned i = 0; i < n; ++i)
        tmp.table->entries[i].hash = -2;
    if (table)
    {
        unsigned count = table->mask;
        unsigned i = 0;
        for (; i <= count;)
        {
            Entry *e = &table->entries[i];
            if (e->hash != -2)
            {

                unsigned char *bytes = (unsigned char *)&e->key;
                unsigned j = 4;
                unsigned hash = 0x1505;
                do
                {
                    unsigned char c = bytes[--j];
                    hash = hash * 0x1003f + c;
                } while (j > 0);
                tmp.FUN_009624F0(&e->key, hash);
                if (!e->unk8 && e->resource)
                    e->resource->Release();
                e->hash = -2;
            }
            ++i;
        }
        GMemory::Free(table);
    }
    table = tmp.table;
    tmp.table = 0;
    tmp.FUN_00918B90();
}

// From src/ThirdParty_Scaleform/0x00962380_FUN_00962380.cpp
// FUNCTION: 0x00962380
void HashTable::FUN_00962380(const KeyValueRefs *pair, volatile unsigned hash)
{
    if (!data)
    {
        FUN_009616A0(8);
    }
    else if (data->count * 5 > data->mask * 4 + 4)
    {
        FUN_009616A0(data->mask * 2 + 2);
    }

    HashTableData *current = data;
    unsigned index = hash;
    index &= current->mask;
    ++current->count;
    HashTableData *table = data;
    HashObject *entry = &table->entries[index];
    if (entry->next == 0xfffffffe)
    {
        const unsigned *keyPtr = pair->key;
        float value = *pair->value;
        unsigned key = *keyPtr;
        volatile struct
        {
            unsigned key;
            float value;
        } temp;
        temp.value = value;
        static_cast<volatile HashObject *>(entry)->next = 0xffffffff;
        entry->value = temp.value;
        entry->key = key;
        return;
    }

    unsigned mask = table->mask;
    unsigned freeIndex = index;
    do
    {
        freeIndex = (freeIndex + 1) & mask;
    } while (table->entries[freeIndex].next != 0xfffffffe);
    HashObject *freeEntry = &table->entries[freeIndex];

    unsigned count = sizeof(entry->key);
    unsigned h = 0x1505;
    do
    {
        h *= 0x1003f;
        --count;
        h += *(reinterpret_cast<const unsigned char *>(entry) + count + 4);
    } while (count > 0);

    if ((h & mask) == index)
    {
        if (freeEntry)
        {
            *freeEntry = *entry;
        }
        entry->key = *pair->key;
        entry->value = *pair->value;
        _ReadWriteBarrier();
        entry->next = freeIndex;
        return;
    }

    unsigned home = entry->FUN_00961670(mask);
    HashObject *prev = &table->entries[home];
    while (prev->next != index)
    {
        prev = &table->entries[prev->next];
    }
    if (freeEntry)
    {
        *freeEntry = *entry;
    }
    prev->next = freeIndex;
    entry->key = *pair->key;
    entry->value = *pair->value;
    static_cast<volatile HashObject *>(entry)->next = 0xffffffff;
}
