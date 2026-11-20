#include <string.h>
namespace GMemory {
void* __stdcall Alloc(unsigned int size);
void __stdcall Free(void* ptr);
}
struct ChunkedByteBuffer {
    int unk0;
    int unk4;
    unsigned int unk8;
    void** unkC;
    int unk10;
    void FUN_009D79A0(unsigned int index);
};
// Allocates a 0x1000-byte page at the requested index, growing the pointer table if needed.
// FUNCTION: 0x009D79A0
void ChunkedByteBuffer::FUN_009D79A0(unsigned int index)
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
    unkC[index] = GMemory::Alloc(0x1000);
    unk4++;
}
