struct Holder;
struct VTable { void* slots[16]; void (__thiscall *release)(void*, void*, int); };
struct Object { VTable* vtable; };
struct Pair { Object* ptr; int value; };
struct Holder { void* data; void* unk4; unsigned unk8, unkC; void* unk10; unsigned unk14, unk18; Pair pair; char unk24, unk25; };
void __fastcall FUN_00972C10(Holder*);
namespace GMemory { void __stdcall Free(void*); }
__forceinline bool TestFlag(int flags) { union { int signedValue; unsigned value; } word; word.signedValue = flags; return ((word.value >> 1) & 1) ? true : false; }
// Clears the stored objects and frees owned arrays.
// FUNCTION: 0x00973F10
void __fastcall FUN_00973F10(Holder* h) {
    if (h->pair.ptr) h->pair.ptr->vtable->release(h->pair.ptr, &h->pair, 3);
    Pair* pair = &h->pair; pair->ptr = 0; pair->value = 0;
    FUN_00972C10(h);
    unsigned v = h->unkC; h->unk8 = 0;
    if (!(v >> 30) || (!TestFlag(v >> 30) || (v & 0x3fffffff) <= 0) && !((v >> 30) & 1)) {
        h->unkC = v & 0xc0000000;
        if (h->unk4) GMemory::Free(h->unk4);
        h->unk4 = 0;
    }
    v = h->unk18; h->unk14 = 0;
    if (!(v >> 30) || (!TestFlag(v >> 30) || (v & 0x3fffffff) <= 0) && !((v >> 30) & 1)) {
        h->unk18 = v & 0xc0000000;
        if (h->unk10) GMemory::Free(h->unk10);
        h->unk10 = 0;
    }
    h->unk24 = 0; h->unk25 = 0;
}



