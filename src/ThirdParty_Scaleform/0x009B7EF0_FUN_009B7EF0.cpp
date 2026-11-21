#include <intrin.h>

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
