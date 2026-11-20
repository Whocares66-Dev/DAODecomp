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
    void FUN_009E4CB0(unsigned int index);
};
// Allocates a 0x3000-byte page, growing the page pointer table if needed.
// FUNCTION: 0x009E4CB0
void PageTable::FUN_009E4CB0(unsigned int index)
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
    pages[index] = GMemory::Alloc(0x3000);
    count++;
}
