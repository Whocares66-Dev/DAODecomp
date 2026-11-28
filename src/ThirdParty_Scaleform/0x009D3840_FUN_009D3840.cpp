#include <string.h>
#include "GFxMeshSet.h" // verified class header (tools/adopt.py)

void *__stdcall FUN_00419220(unsigned size);

// The two record types have not been identified by name.
struct Entry
{
    int unk0[0x54];
    Entry(const Entry &);
};

struct Array
{
    Entry *data;
    unsigned size;
    unsigned capacity;

    Array() : data(0), size(0), capacity(0)
    {
    }

    static __forceinline void *operator new(unsigned size) throw()
    {
        return FUN_00419220(size);
    }

    void FUN_009D19D0(unsigned size);

    __forceinline void Append(const Entry &value)
    {
        unsigned newSize = size + 1;
        FUN_009D19D0(newSize);
        data[newSize - 1].Entry::Entry(value);
    }
};

struct Item
{
    int unk0, unk4, unk8, unkC, index;

    Item()
    {
        unkC = unk8 = unk4 = unk0 = 0;
    }
    Item(const Item &other)
    {
        memcpy((void *)this, &other, sizeof(Item));
    }
};

struct ItemArray
{
    Item *data;
    unsigned size;
    unsigned capacity;

    void FUN_009D1890(unsigned size);

    __forceinline void Append(const Item &value)
    {
        unsigned newSize = size + 1;
        FUN_009D1890(newSize);
        data[newSize - 1].Item::Item(value);
    }
};

// Appends an entry and records its index in the item array.
// FUNCTION: 0x009D3840
void __fastcall FUN_009D3840(GFxMeshSet *self, void *, const Entry &value)
{
    Array *&unk60 = reinterpret_cast<Array *&>(self->p60);
    if (!unk60)
        unk60 = new Array;

    Item item;
    item.index = unk60->size;
    unk60->Append(value);
    reinterpret_cast<ItemArray &>(self->array4).Append(item);
    self->unk15 = !self->unk14;
}
