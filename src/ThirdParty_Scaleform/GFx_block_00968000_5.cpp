
struct FUN_009DB770_This { void FUN_009DB770(); };
struct GFxSprite {
    char pad0[0x1b4];
    FUN_009DB770_This* unk1B4;
    void FUN_00966B30(bool);
    void FUN_00969080();
};
// Calls the sprite helper, then forwards to the object at offset 0x1b4.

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

struct Pair8 { unsigned a, b; };
class GFxSpriteDef {
public:
    int pad0[7];
    volatile int count;
    Pair8* data;
    void vfunction14(const Pair8& value);
};

// From src/ThirdParty_Scaleform/0x00969080_FUN_00969080.cpp
// FUNCTION: 0x00969080
void GFxSprite::FUN_00969080() {
    FUN_00966B30(true);
    unk1B4->FUN_009DB770();
}

// From src/ThirdParty_Scaleform/0x0096BC60_FUN_0096BC60.cpp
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

// From src/ThirdParty_Scaleform/0x0096BE80_FUN_0096BE80.cpp
// FUNCTION: 0x0096BE80
void GFxSpriteDef::vfunction14(const Pair8& value) {
    Pair8* dst = data + count;
    *dst = value;
}
