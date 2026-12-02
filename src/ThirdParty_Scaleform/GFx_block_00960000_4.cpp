#include "gfx/GContainers.h"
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
