#include <string.h>

namespace GMemory {
void* __stdcall Alloc(unsigned int size);
void __stdcall Free(void* ptr);
}

struct PageTable {
    int unk0;
    int count;
    unsigned int capacity;
    void** pages;
    int growBy;

    void FUN_009E1890(unsigned int index);
};

// Allocates a 0x4000-byte page at slot `index`, growing the page pointer table first if needed.
// FUNCTION: 0x009E1890
void PageTable::FUN_009E1890(unsigned int index)
{
    if (index >= capacity) {
        unsigned int newCap = growBy + capacity;
        void** newPages = (void**)GMemory::Alloc(newCap * sizeof(void*));
        if (pages) {
            memcpy(newPages, pages, count * 4);
            if (pages)
                GMemory::Free(pages);
        }
        capacity += growBy;
        pages = newPages;
    }
    pages[index] = GMemory::Alloc(0x4000);
    count++;
}
