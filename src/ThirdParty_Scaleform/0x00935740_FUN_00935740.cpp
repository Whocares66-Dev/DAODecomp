namespace GMemory { void __stdcall Free(void*); }
struct Item { int* ref; int unk4; };
struct Array { Item* items; unsigned size; void FUN_00924580(unsigned); };
// Copies reference-counted entries from another array.
// FUNCTION: 0x00935740
void __fastcall FUN_00935740(Array* self, void*, const Array* other) {
    self->FUN_00924580(other->size);
    for (unsigned i = 0; i < self->size; ++i) {
        Item* dst = &self->items[i];
        Item* src = &other->items[i];
        int* p = src->ref;
        if (p) ++*p;
        p = dst->ref;
        if (p && --*p == 0) GMemory::Free(p);
        dst->ref = src->ref;
        dst->unk4 = src->unk4;
    }
}

