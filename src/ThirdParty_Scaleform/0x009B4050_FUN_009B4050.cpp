namespace GMemory { void __stdcall Free(void*); }
struct RefThing { int* FUN_00419080(); };
struct Entry { int* ptr; RefThing* value; };
struct ArrayData { Entry* data; unsigned count, capacity; void FUN_00924580(unsigned); };
struct State { char pad[0x67c]; ArrayData array; void FUN_009B4050(RefThing*); };
void __fastcall FUN_009B3F90(State*);
// Adds a reference to the array unless it is already present.
// FUNCTION: 0x009B4050
void State::FUN_009B4050(RefThing* value) {
    FUN_009B3F90(this);
    unsigned count = array.count;
    for (unsigned i = 0; i < count; ++i) {
        Entry* e = &array.data[i];
        if (e->value && !*((char*)e->ptr + 4)) {
            int* p = e->ptr;
            if (p && --*p == 0) GMemory::Free(p);
            e->ptr = 0;
            e->value = 0;
        }
        if (e->value == value) return;
    }
    int* p = value ? value->FUN_00419080() : 0;
    ArrayData* a = &array;
    unsigned n = a->count + 1;
    a->FUN_00924580(n);
    Entry* e = &a->data[n-1];
    if (p) ++*p;
    int* old = e->ptr;
    if (old && --*old == 0) GMemory::Free(old);
    e->ptr = p;
    e->value = value;
    if (p && --*p == 0) GMemory::Free(p);
}

