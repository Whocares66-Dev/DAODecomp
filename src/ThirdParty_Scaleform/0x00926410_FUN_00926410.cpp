#include <math.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct EntryObject;
struct EntryMethods { void* unk0; void (__fastcall *release)(EntryObject*, int); };
struct EntryObject { int unk0, unk4; EntryMethods* unk8; };
struct Entry { int unk0, unk4; EntryObject* unk8; };
struct Table { unsigned unk0, unk4; Entry entries[1]; };
void __fastcall FUN_009151B0(Table**);
struct TableRef { Table* table; void FUN_00927150(int*, unsigned); void FUN_00926410(unsigned); };
// Resizes a hash table and transfers its occupied entries.
// FUNCTION: 0x00926410
void TableRef::FUN_00926410(unsigned n) {
    if (n <= 0) { FUN_009151B0(&table); return; }
    unsigned size;
    if (n < 8) size = 8;
    else {
        float f = (float)log((float)(n - 1));
        f = (float)(f / 0.6931471824645996);
        f = (float)(f + 1.0);
        size = 1 << (unsigned)f;
    }
    Table* next = 0;
    next = (Table*)GMemory::Alloc(size * 12 + 8);
    next->unk0 = 0;
    next->unk4 = size - 1;
    for (unsigned i = 0; i < size; ++i) next->entries[i].unk0 = -2;
    if (table) {
        unsigned mask = table->unk4; _ReadWriteBarrier(); unsigned count = mask + 1;
        unsigned offset = 0; do {
            Entry* entry = &table->entries[offset];
            if (entry->unk0 != -2) {
                unsigned char* p = (unsigned char*)&entry->unk4;
                unsigned j = 4;
                unsigned hash = 0x1505; do { hash = hash * 0x1003f + p[--j]; } while (j > 0);
                ((TableRef*)&next)->FUN_00927150(&entry->unk4, hash);
                if (entry->unk8) entry->unk8->unk8->release(entry->unk8, 0);
                entry->unk0 = -2;
            }
            ++offset;
        } while (--count);
        GMemory::Free(table);
    }
    table = next;
    next = 0;
    FUN_009151B0(&next);
}




