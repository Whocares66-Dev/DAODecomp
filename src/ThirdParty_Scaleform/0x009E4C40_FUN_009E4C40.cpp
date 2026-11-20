#include <string.h>
namespace GMemory {
void* __stdcall Alloc(unsigned int size);
void __stdcall Free(void* ptr);
}
// Allocates a page at the requested slot, expanding the page table when necessary.
// FUNCTION: 0x009E4C40
void __fastcall FUN_009E4C40(unsigned int* self, void*, unsigned int index)
{
    if (index >= self[2]) {
        unsigned int newCap = self[4] + self[2];
        void** newPages = (void**)GMemory::Alloc(newCap * sizeof(void*));
        if (self[3]) {
            memcpy(newPages, (void*)self[3], self[1] * 4);
            if (self[3])
                GMemory::Free((void*)self[3]);
        }
        self[2] += self[4];
        self[3] = (unsigned int)newPages;
    }
    ((void**)self[3])[index] = GMemory::Alloc(0x400);
    self[1]++;
}
