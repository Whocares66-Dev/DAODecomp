#include "gfx/GMemory.h"
#include <new>
#include <intrin.h>

class GASObject {
public:
    int vftable0;
    int pad04[3];
    int vftable10;
    int pad14[7];
    GASObject(int);
};
class GASInput {
public:
    int pad0[30];
    struct { int pad0[4]; int* value; }* field78;
};
class GASStringObject : public GASObject {
public:
    int* unk30;
    GASStringObject(int);
    void FUN_009B4C10(int);
    static int vftable;
    static int vftable_at_10;
};

struct GASValue {
    int unk0, unk4;
    unsigned char unk8;

    void FUN_00980BA0(void*, unsigned char);
    void FUN_00980BF0();

    __forceinline GASValue() throw() { FUN_00980BA0(0, 0); }
    __forceinline ~GASValue() throw() { FUN_00980BF0(); }
};

struct Entry {
    int unk0, unk4;
    GASValue value;
    int unk14, unk18;
};

struct Data {
    Entry* entries;
    unsigned size;
    unsigned packedCapacity;

    __forceinline void ReserveZero(unsigned requested) {
        unsigned mode = packedCapacity >> 30;
        if (mode) {
            if ((unsigned char)(mode >> 1) & 1) {
                if (requested < (packedCapacity & 0x3fffffff)) return;
            }
            if (mode & 1) return;
        }
        static_cast<volatile unsigned&>(packedCapacity) = packedCapacity & 0xc0000000;
        Entry* ptr = static_cast<Entry* volatile&>(entries);
        if (ptr) GMemory::Free(ptr);
        entries = 0;
    }

    void FUN_00972A10(unsigned);
    void FUN_009B6690(unsigned);
};

// Resizes the entry array, destroying removed values and constructing new ones.

class GArrayDataBase {
public:
    int* data;
    void Resize(unsigned int newSize);
};
struct ArrayOwner {
    int pad[13];
    GArrayDataBase array;
    int count;
};

struct GASValue;
struct Entry;
struct GASEnvironment;

struct Collection {
    Entry* unk0;
    unsigned unk4, unk8;
    void FUN_009B6780(const Collection&);
    Collection(const Collection& other) : unk0(0), unk4(0), unk8(0) {
        FUN_009B6780(other);
    }
};

struct Record {
    void* unk0;
    void* unk4;
    GASEnvironment* unk8;
    unsigned unkC;
    Collection unk10;
    __forceinline Record(void* first, const Record& other) :
        unk0((_ReadWriteBarrier(), first)), unk4(other.unk4), unk8(other.unk8),
        unkC(other.unkC), unk10(other.unk10) {}
};

struct Pair {
    GASValue** data;
    unsigned count;
    __forceinline explicit Pair(GASValue** p) : data(p) {}
};

void FUN_009B7C30(Pair*, Record, int);

struct GASArrayObject {
    int pad0[13];
    GASValue** values;
    unsigned size;
    void FUN_009B7EF0(const Record&);
};

// Sorts the stored values using a copy of the supplied comparator when nonempty.

// From src/ThirdParty_Scaleform/0x009B56C0_FUN_009B56C0.cpp
// FUNCTION: 0x009B56C0
GASStringObject::GASStringObject(int value) : GASObject(0)
{
    vftable0 = (int)&GASStringObject::vftable;
    vftable10 = (int)&GASStringObject::vftable_at_10;
    GASInput* input = (GASInput*)value;
    unk30 = input->field78->value;
    ++unk30[3];
    FUN_009B4C10(value);
}

// From src/ThirdParty_Scaleform/0x009B6690_FUN_009B6690.cpp
// FUNCTION: 0x009B6690
void Data::FUN_009B6690(unsigned requested)
{
    const unsigned newSize = requested;
    const unsigned oldSize = size;
    size = newSize;

    for (unsigned i = newSize; i < oldSize; ++i)
        entries[i].~Entry();

    const unsigned capacity = packedCapacity & 0x3fffffff;
    if (!requested) {
        ReserveZero(requested);
    } else if (size > capacity || size <= (capacity >> 1)) {
        FUN_00972A10((size >> 2) + size);
    }

    for (unsigned i = oldSize; i < newSize; ++i)
        new (entries + i) Entry;
}

// From src/ThirdParty_Scaleform/0x009B6FB0_FUN_009B6FB0.cpp
// FUNCTION: 0x009B6FB0
void __fastcall FUN_009B6FB0(ArrayOwner* self)
{
    unsigned int newSize = self->count + 1;
    self->array.Resize(newSize);
    self->array.data[newSize - 1] = 0;
}

// From src/ThirdParty_Scaleform/0x009B7EF0_FUN_009B7EF0.cpp
// FUNCTION: 0x009B7EF0
void GASArrayObject::FUN_009B7EF0(const Record& comparator) {
    unsigned n = size;
    if (n > 0) {
        Pair range(values);
        void* first = comparator.unk0;
        // Keep the first comparator load ahead of the count store in VC8.
        _ReadWriteBarrier();
        range.count = n;
        FUN_009B7C30(&range, Record(first, comparator), 0);
    }
}
