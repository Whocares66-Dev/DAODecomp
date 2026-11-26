// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR

struct FeslElem88 {
    char data[0x88];
};

struct FeslIter88 {
    FeslElem88* ptr;
    FeslIter88(FeslElem88* p) : ptr(p) {}
};

struct FeslTag {
    char c;
};

void* __stdcall FUN_0041CE80(unsigned size, int unused);
FeslIter88 __cdecl FUN_0043CB70(FeslElem88* first, FeslElem88* last, FeslElem88* dest, FeslTag tag);

struct FeslAllocTag {
    char c;
};

struct FeslVec88 {
    FeslElem88* first;
    FeslElem88* last;
    FeslElem88* end;
    FeslAllocTag alloc;

    FeslElem88* FUN_0043F290(unsigned count, FeslElem88* srcFirst, FeslElem88* srcLast);
};

// Allocates storage for count elements of 0x88 bytes and uninitialized-copies [srcFirst, srcLast).
// FUNCTION: 0x0043F290
FeslElem88* FeslVec88::FUN_0043F290(unsigned count, FeslElem88* srcFirst, FeslElem88* srcLast) {
    FeslElem88* p = count ? (FeslElem88*)((void* (__thiscall*)(FeslAllocTag*, unsigned, int))FUN_0041CE80)(&alloc, count * sizeof(FeslElem88), 0) : 0;
    FeslTag tag;
    FUN_0043CB70(srcFirst, srcLast, p, tag);
    return p;
}
