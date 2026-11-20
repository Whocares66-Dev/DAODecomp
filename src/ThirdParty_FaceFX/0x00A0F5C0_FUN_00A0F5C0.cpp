namespace OC3Ent { namespace Face { void __cdecl FxFree(void*, unsigned); } }
struct Entry { void* p; unsigned capacity; unsigned count; unsigned unkC; };
struct Array { Entry* volatile p; volatile unsigned capacity; volatile unsigned count; };
struct Data {
    unsigned unk0, unk4, unk8, unkC;
    Array arrays[128];

};
// Frees each array and its elements, then clears the leading fields.
// FUNCTION: 0x00A0F5C0
void __fastcall FUN_00A0F5C0(Data* self) {
    for (int i = 0; i < 128; ++i) {
        Array& a = self->arrays[i];
        Entry* p = a.p; a.p = 0;
        unsigned capacity = a.capacity; a.capacity = 0;
        unsigned count = a.count; a.count = 0; Entry* end = p + count;
        for (Entry* e = p; e != end; ++e) {
            if (e) {
                OC3Ent::Face::FxFree(e->p, e->capacity);
                e->p = 0; e->count = 0; e->capacity = 0;
            }
        }
        OC3Ent::Face::FxFree(p, capacity * sizeof(Entry));
    }
    self->unk0 = 0; self->unk4 = 0; self->unk8 = 0; self->unkC = 0;
}



