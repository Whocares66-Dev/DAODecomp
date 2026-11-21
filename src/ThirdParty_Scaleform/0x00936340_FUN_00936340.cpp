#include <math.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct Object;
struct State { Object* unk0; Object* unk4; unsigned char unk8; };
struct RefObj { int unk0[3]; int unkC; unsigned unk10; void FUN_009802B0(); };
struct Entry { int marker; RefObj* ref; State state; };
struct Array { unsigned count; unsigned mask; Entry entries[1]; };
struct GMemory { static void* __stdcall Alloc(unsigned); static void __stdcall Free(void*); };
void __fastcall FUN_00980BF0(State*);
struct Holder { Array* entries; void FUN_009357B0(); void FUN_00934F30(RefObj**, unsigned); void FUN_00936340(unsigned); };
// Resizes the entry array and transfers its live entries.
// FUNCTION: 0x00936340
void Holder::FUN_00936340(unsigned size) {
    if (size <= 0) { FUN_009357B0(); return; }
    unsigned n;
    if (size < 8) n = 8;
    else {
        float f = (float)log((float)(size - 1));
        f = (float)(f / 0.6931471824645996);
        f = (float)(f + 1.0);
        n = 1 << (unsigned)f;
    }
    Holder temp;
    temp.entries = 0;
    temp.entries = (Array*)GMemory::Alloc(n * 20 + 8);
    temp.entries->count = 0;
    temp.entries->mask = n - 1;
    for (unsigned i = 0; i < n; ++i) temp.entries->entries[i].marker = -2;
    if (entries) {
        unsigned mask = entries->mask;
        _ReadWriteBarrier();
        unsigned count = mask + 1;
        unsigned i = 0; do {
            Entry* e = &entries->entries[i];
            if (e->marker != -2) {
                RefObj** slot = &e->ref;
                temp.FUN_00934F30(slot, (*slot)->unk10);
                FUN_00980BF0((State*)(slot + 1));
                RefObj* ref = *slot;
                if (--ref->unkC == 0) ref->FUN_009802B0();
                e->marker = -2;
            }
        } while (++i, --count);
        GMemory::Free(entries);
    }
    entries = temp.entries;
    temp.entries = 0;
    temp.FUN_009357B0();
}




