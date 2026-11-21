struct Index { unsigned value; __forceinline Index(unsigned v) : value(v) {} };
__forceinline Index PageOffset(unsigned count) { return Index((count - 1) << 5); }
struct Value { unsigned char type; char pad[15]; void FUN_00983360(); };
struct Page { char pad[0x200]; Page* next; };
template<class T> struct GArrayDataBase { T* data; unsigned size; unsigned capacity; void Clear(); };
class GMemory { public: static void __stdcall Free(void*); };
struct FUN_00936CD0_Class {
    Value* current;
    Value* begin;
    int unk8, unkC;
    GArrayDataBase<Page*> pages;
    Page* freePages;
    void FUN_00936CD0(unsigned count);
    void FUN_0096BC60();
};
// Releases the remaining items and frees the allocated pages.
// FUNCTION: 0x0096BC60
void FUN_00936CD0_Class::FUN_0096BC60() {
    FUN_00936CD0((current - begin) + PageOffset(pages.size).value);
    if (current->type >= 5) current->FUN_00983360();
    Page* page = pages.data[pages.size - 1];
    page->next = freePages;
    freePages = page;
    do {
        Page* pageToFree = freePages;
        Page* next = pageToFree->next;
        GMemory::Free(pageToFree);
        freePages = next;
    } while (freePages);
    pages.Clear();
}
