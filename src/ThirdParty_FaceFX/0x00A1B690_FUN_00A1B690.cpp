namespace OC3Ent { namespace Face { void FxFree(void*, unsigned); } }
struct Entry { void* data; unsigned capacity; unsigned count; int unkC; };
struct Bucket { Entry* volatile entries; volatile unsigned capacity; volatile unsigned count; };
struct State { int unk0, unk4, unk8, unkC; Bucket buckets[2048]; };
// Frees each bucket and its entries, then clears the state.
// FUNCTION: 0x00A1B690
void __fastcall FUN_00A1B690(State* state) {
    unsigned* bucket = (unsigned*)&state->buckets[0].count;
    int remaining = 0x800;
    do {
        Entry* entries = ((Bucket*)(bucket - 2))->entries;
        ((Bucket*)(bucket - 2))->entries = 0;
        unsigned capacity = ((Bucket*)(bucket - 2))->capacity;
        ((Bucket*)(bucket - 2))->capacity = 0;
        unsigned count = ((Bucket*)(bucket - 2))->count;
        ((Bucket*)(bucket - 2))->count = 0;
        Entry* end = entries + count;
        for (Entry* entry = entries; entry != end; ++entry) {
            if (entry) {
                OC3Ent::Face::FxFree(entry->data, entry->capacity);
                entry->data = 0;
                entry->count = 0;
                entry->capacity = 0;
            }
        }
        OC3Ent::Face::FxFree(entries, capacity * 16);
        bucket += 3;
    } while (--remaining);
    state->unk0 = 0;
    state->unk4 = 0;
    state->unk8 = 0;
    state->unkC = 0;
}


