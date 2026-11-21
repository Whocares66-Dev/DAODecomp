#include <math.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct Entry { int hash; unsigned value; };
struct Table { unsigned count, mask; Entry entries[1]; };
void __fastcall FUN_0090B3D0(Table**);
void __fastcall FUN_0090B620(Table**);
// The concrete set class is unknown; express its ABI with an explicit this pointer.
typedef void (__thiscall *InsertFunction)(Table**, unsigned*, unsigned);
// Resizes the table and reinserts its occupied entries.
// FUNCTION: 0x0090B900
void __fastcall FUN_0090B900(Table** self, void*, unsigned size) {
    if (size <= 0) { FUN_0090B3D0(self); return; }
    unsigned capacity;
    if (size < 8) capacity = 8;
    else {
        float f = (float)log((float)(size - 1));
        f = (float)(f / 0.6931471824645996);
        f = (float)(f + 1.0);
        capacity = 1 << (unsigned)f;
    }
    Table* newTable = 0;
    newTable = (Table*)GMemory::Alloc(capacity * 8 + 8);
    newTable->count = 0;
    newTable->mask = capacity - 1;
    for (unsigned i = 0; i < capacity; ++i) newTable->entries[i].hash = -2;
    if (*self) {
        unsigned mask = (*self)->mask;
        for (unsigned i = 0; i <= mask; ++i) {
            Entry* entry = &(*self)->entries[i];
            if (entry->hash != -2) {
                ((InsertFunction)FUN_0090B620)(&newTable, &entry->value, (entry->value >> 6) ^ entry->value);
                entry->hash = -2;
            }
        }
        GMemory::Free(*self);
    }
    *self = newTable;
}




