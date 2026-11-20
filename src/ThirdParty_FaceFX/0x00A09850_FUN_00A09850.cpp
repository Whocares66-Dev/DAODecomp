namespace OC3Ent { namespace Face { void FxFree(void*, unsigned); } }
struct Entry { void* data; unsigned capacity; unsigned size; unsigned unkC; };
struct Bucket { Entry* volatile data; volatile unsigned capacity; volatile unsigned size; };
struct FxState { unsigned unk0, unk4, unk8, unkC; Bucket buckets[4096]; };
// Releases each bucket and clears the state.
// FUNCTION: 0x00A09850
void __fastcall FUN_00A09850(FxState* state) {
    volatile unsigned* size = &state->buckets[0].size;
    int i = 4096;
    do {
        Entry* data = ((Bucket*)(size - 2))->data;
        ((Bucket*)(size - 2))->data = 0;
        unsigned capacity = ((Bucket*)(size - 2))->capacity;
        ((Bucket*)(size - 2))->capacity = 0;
        unsigned count = *size;
        *size = 0;
        Entry* end = data + count;
        for (Entry* p = data; p != end; ++p) {
            if (p) {
                OC3Ent::Face::FxFree(p->data, p->capacity);
                p->data = 0;
                p->size = 0;
                p->capacity = 0;
            }
        }
        OC3Ent::Face::FxFree(data, capacity * 16);
            size += 3; } while (--i);
    state->unk0 = 0; state->unk4 = 0; state->unk8 = 0; state->unkC = 0;
}






