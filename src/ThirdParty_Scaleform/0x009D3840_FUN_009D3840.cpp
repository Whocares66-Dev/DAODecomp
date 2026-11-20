#include <string.h>

class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
};

// The two record types have not been identified by name.
struct Entry {
    int unk0[0x54];
    Entry(const Entry&);
};

struct Array {
    Entry* data;
    unsigned size;
    unsigned capacity;

    Array() : data(0), size(0), capacity(0) {}

    static __forceinline void* operator new(unsigned size) throw() {
        return GMemory::Alloc(size);
    }

    void FUN_009D19D0(unsigned size);

    __forceinline void Append(const Entry& value) {
        unsigned newSize = size + 1;
        FUN_009D19D0(newSize);
        data[newSize - 1].Entry::Entry(value);
    }
};

struct Item {
    int unk0, unk4, unk8, unkC, index;

    Item() { unkC = unk8 = unk4 = unk0 = 0; }
    Item(const Item& other) { memcpy(this, &other, sizeof(Item)); }
};

struct ItemArray {
    Item* data;
    unsigned size;
    unsigned capacity;

    void FUN_009D1890(unsigned size);

    __forceinline void Append(const Item& value) {
        unsigned newSize = size + 1;
        FUN_009D1890(newSize);
        data[newSize - 1].Item::Item(value);
    }
};

// The owning type is identified by the destructor at 0x009D41C0,
// which destroys the same arrays at +0x4C and +0x60.
class GFxMeshSet {
public:
    virtual void vf00();
    char pad4[0x10];
    bool unk14;
    bool unk15;
    char pad16[0x36];
    ItemArray unk4C;
    char pad58[8];
    Array* unk60;

    void FUN_009D3840(const Entry&);
};

// Appends an entry and records its index in the item array.
// FUNCTION: 0x009D3840
void GFxMeshSet::FUN_009D3840(const Entry& value) {
    if (!unk60)
        unk60 = new Array;

    Item item;
    item.index = unk60->size;
    unk60->Append(value);
    unk4C.Append(item);
    unk15 = !unk14;
}
