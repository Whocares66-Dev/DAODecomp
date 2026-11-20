#include <intrin.h>
namespace DirtySDK {
struct LockerEntry { int pad[100]; int unk190; };
struct LockerApiRef { int pad0[0x22c/4]; int unk22C; int pad230[3]; LockerEntry entries[1001]; int pad62DF0[0xa0/4]; int unk62E90; volatile int unk62E94; };
int FUN_00A1C780(const void*, const void*, void*);
void MergeSort(void*, void*, int, int, int (*)(const void*, const void*, void*));
// FUNCTION: 0x00A1D9D0
void LockerApiSortDirectory(LockerApiRef* ref, int a, int b) {
    if (ref->unk22C >= 2) {
        ref->unk62E90 = a;
        ref->unk62E94 = b;
        MergeSort(ref, ref->entries, (volatile int&)ref->unk22C, 0x194, FUN_00A1C780);
        for (int i = 0; i < ref->unk22C; ++i)
            ref->entries[i].unk190 = i;
    }
}
}


