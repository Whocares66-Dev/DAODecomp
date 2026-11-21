struct Pair { unsigned short a, b; };
struct Entry { unsigned index; unsigned count; };
struct PageTable {
    unsigned size, capacity, unk8;
    void** pages;
    void FUN_009D7930(unsigned);
    void FUN_009F1100(unsigned);
};
// Appends an index/count pair and a pair of 16-bit values to page tables.
// FUNCTION: 0x009F13E0
void __fastcall FUN_009F13E0(void* object, void*, unsigned short a, unsigned short b) {
    Entry item; item.count = 1; item.index = ((PageTable*)((char*)object + 0x18))->size;
    Pair packed = { a, b };
    PageTable* second = (PageTable*)((char*)object + 0x18);
    PageTable* first = (PageTable*)((char*)object + 4);
    unsigned index = ((PageTable*)((char*)object + 4))->size >> 6;
    if (index >= first->capacity) first->FUN_009D7930(index);
    Entry* page = (Entry*)first->pages[index];
    page[first->size & 63] = item;
    ++first->size;
    index = second->size >> 6;
    if (index >= second->capacity) second->FUN_009F1100(index);
    ((Pair*)second->pages[index])[second->size & 63] = packed;
    ++second->size;
}

