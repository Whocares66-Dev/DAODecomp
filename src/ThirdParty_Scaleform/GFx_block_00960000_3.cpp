#include "GFxResource.h" // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"
#include <math.h>

template <class T> struct GPodVector
{
    unsigned size;
    unsigned capacity;
    T *data;

    __forceinline const T &operator[](unsigned index) const
    {
        return data[index];
    }
};

typedef GPodVector<unsigned char> Data;

struct Reader
{
    Data *data;
    unsigned pos;
    short x1, y1, x2, y2;
    int pad10[6];

    __declspec(noalias) Reader(Data *);
    __declspec(noalias) void FUN_0095F220(int);
};

template <class T> struct GFxCompactedFont
{
    int pad0[4];
    T *data;
    int unk14;
    unsigned unk18;

    __forceinline void ReadBounds(Reader &r, unsigned index) const
    {
        unsigned off = unk18 + index * 8;
        const unsigned char *p = data->data + off + 4;
        unsigned v = (unsigned(p[3]) << 24) | (unsigned(p[2]) << 16) | (unsigned(p[1]) << 8) | p[0];
        r.FUN_0095F220(v);
        if (r.x1 >= r.x2 || r.y1 >= r.y2)
        {
            r.x1 = 0;
            p = data->data + off + 2;
            r.x2 = short((unsigned(p[1]) << 8) | p[0]);
        }
    }

    float FUN_009607E0(unsigned index) const;
};

// Computes the glyph width from its decoded bounds, using the advance for empty
// bounds.

class SlotOwner
{
  public:
    void FUN_0090D660(void *, unsigned);
    GFxResource *FUN_00960910(int *);
};
struct ResourceResult
{
    GFxResource *resource;
    int unk4;
};
// Returns the resource selected by a tagged input, releasing the temporary
// reference.

struct Value
{
    unsigned short key, value;
};
struct Entry
{
    int next;
    Value data;
};
struct Table
{
    unsigned count, mask;
    Entry entries[1];
};
void __fastcall FUN_0090B3D0(Table **);
struct HashTable
{
    Table *table;
    void FUN_00960CE0(unsigned);
    void FUN_009618A0(const Value &, unsigned);
};
// Resizes the hash table and reinserts its occupied entries.

// From src/ThirdParty_Scaleform/0x009607E0_FUN_009607E0.cpp
// FUNCTION: 0x009607E0
template <> float GFxCompactedFont<Data>::FUN_009607E0(unsigned index) const
{
    Reader r(data);
    ReadBounds(r, index);
    return float(int(r.x2) - int(r.x1));
}

// From src/ThirdParty_Scaleform/0x00960910_FUN_00960910.cpp
// FUNCTION: 0x00960910
GFxResource *SlotOwner::FUN_00960910(int *param)
{
    GFxResource *result;
    if (*param)
    {
        result = (GFxResource *)param[1];
        ResourceResult local = {0, 0};
        FUN_0090D660(&local, (unsigned)result);
        result = local.resource;
        if (result)
            result->Release();
    }
    else
        result = (GFxResource *)param[1];
    return result;
}

// From src/ThirdParty_Scaleform/0x00960CE0_FUN_00960CE0.cpp
// FUNCTION: 0x00960CE0
void HashTable::FUN_00960CE0(unsigned size)
{
    if (size <= 0)
    {
        FUN_0090B3D0(&table);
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
    HashTable newTable;
    newTable.table = 0;
    newTable.table = (Table *)GMemory::Alloc(n * 8 + 8);
    newTable.table->count = 0;
    newTable.table->mask = n - 1;
    for (unsigned i = 0; i < n; ++i)
        newTable.table->entries[i].next = -2;
    if (table)
    {
        unsigned mask = table->mask;
        unsigned i = 0;
        do
        {
            Entry *e = &table->entries[i];
            if (e->next != -2)
            {
                newTable.FUN_009618A0(e->data, e->data.key);
                e->next = -2;
            }
            ++i;
        } while (i <= mask);
        GMemory::Free(table);
    }
    table = newTable.table;
}
