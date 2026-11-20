#include <stdlib.h>
struct Entry { int unk0, unk4, unk8; };
struct Unnamed {
    Entry* unk0;
    int unk4;
    int unk8;
    void FUN_008DA260(int count);
};
// Resizes the allocation and copies the existing entries.
// FUNCTION: 0x008DA260
void Unnamed::FUN_008DA260(int count) {
    unk8 = count;
    Entry* old = unk0;
    unk0 = (Entry*)malloc(count * sizeof(Entry));
    for (int i = 0; i < unk4; ++i)
        unk0[i] = old[i];
    if (old) free(old);
}
