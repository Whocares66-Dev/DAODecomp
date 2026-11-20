#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned int); void __stdcall Free(void*); }
typedef struct {
    int unk0;
    unsigned int unk4;
    unsigned int unk8;
    void** unkC;
    unsigned int unk10;
    void FUN_00979670(unsigned int index);
} Unnamed;
// Allocates a block at the specified index, growing the pointer array as needed.
// FUNCTION: 0x00979670
void Unnamed::FUN_00979670(unsigned int index) {
    if (index >= unk8) {
        unsigned int n = unk10 + unk8;
        void** p = (void**)GMemory::Alloc(n * 4);
        if (unkC) {
            memcpy(p, unkC, unk4 * 4);
            if (unkC) GMemory::Free(unkC);
        }
        unk8 += unk10;
        unkC = p;
    }
    unkC[index] = GMemory::Alloc(0xc00);
    ++unk4;
}
