#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
typedef int Entry[4];
struct Comparator {};
unsigned FUN_009201A0(Entry** sequence, int* key, const Comparator&) {
    int count = ((int*)sequence)[1];
    int index = 0;
    if (count > 0) {
        Entry* entries = *sequence;
        int value = *key;
        do {
            int half = count >> 1;
            int middle = index + half;
            if (entries[middle][1] - value < 0) {
                index = middle + 1;
                count += -1 - half;
            } else { count = half; }
        } while (count > 0);
    }
    return index;
}
__forceinline int* KeyAddress(int& key) { _ReadWriteBarrier(); return &key; }
class FUN_009228F0 { public: int pad0[5]; Entry* unk14; unsigned unk18; Entry* Find(int key); };
// Finds a 16-byte entry whose second word equals the supplied key.
// FUNCTION: 0x009228F0
Entry* FUN_009228F0::Find(int key) {
    Comparator compare;
    unsigned index = FUN_009201A0(&unk14, KeyAddress(key), compare);
    if (index < unk18 && unk14[index][1] == key)
        return unk14 + index;
    return 0;
}
