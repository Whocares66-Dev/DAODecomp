#include <string.h>
namespace GMemory {
void* __stdcall Alloc(unsigned int size);
void __stdcall Free(void* ptr);
}
struct Storage {
    int unk0;
    int unk4;
    unsigned int unk8;
    void** unkC;
    int unk10;
    void FUN_009E27D0(unsigned int index);
};
// Allocates a 0x1c00-byte block at an index, growing the pointer table if needed.
// FUNCTION: 0x009E27D0
void Storage::FUN_009E27D0(unsigned int index)
{
    if (index >= unk8) {
        unsigned int newCap = unk10 + unk8;
        void** newPages = (void**)GMemory::Alloc(newCap * sizeof(void*));
        if (unkC) {
            memcpy(newPages, unkC, unk4 * 4);
            if (unkC)
                GMemory::Free(unkC);
        }
        unk8 += unk10;
        unkC = newPages;
    }
    unkC[index] = GMemory::Alloc(0x1c00);
    unk4++;
}
