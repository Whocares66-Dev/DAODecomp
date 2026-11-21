#include <math.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct RefObj { int pad[3]; int unkC; unsigned unk10; void FUN_009802B0(); };
struct Entry { int value; RefObj* object; int pad; };
struct Header { unsigned count; unsigned mask; Entry entries[1]; };
struct Owner { Header* entries; void FUN_009536D0(); void FUN_00955160(RefObj**, unsigned); void FUN_00953890(unsigned); };
// Resizes the table and reinserts its occupied entries.
// FUNCTION: 0x00953890
void Owner::FUN_00953890(unsigned size) {
    if (size <= 0) { FUN_009536D0(); return; }
    unsigned capacity;
    if (size < 8) capacity = 8;
    else {
        float x = (float)log((float)(size - 1));
        x = (float)(x / 0.6931471824645996);
        x = (float)(x + 1.0);
        capacity = 1 << (unsigned)x;
    }
    Owner temp;
    temp.entries = 0;
    temp.entries = (Header*)GMemory::Alloc(capacity * 12 + 8);
    temp.entries->count = 0;
    temp.entries->mask = capacity - 1;
    for (unsigned i = 0; i < capacity; ++i) temp.entries->entries[i].value = -2;
    if (entries) {
        unsigned count = entries->mask;
        unsigned offset = 0; for (unsigned i = 0; i <= count; ++i) {
            Entry* e = &entries->entries[offset];
            if (e->value != -2) {
                temp.FUN_00955160(&e->object, e->object->unk10);
                RefObj* obj = e->object;
                if (--obj->unkC == 0) obj->FUN_009802B0();
                e->value = -2;
            }
        offset++;
        }
        GMemory::Free(entries);
    }
    entries = temp.entries;
    temp.entries = 0;
    temp.FUN_009536D0();
}





