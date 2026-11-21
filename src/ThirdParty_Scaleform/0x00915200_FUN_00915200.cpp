#include <math.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct EntryObject;
struct EntryMethods { void* unk0; void (__fastcall *release)(EntryObject*, int); };
struct EntryObject { int unk0, unk4; EntryMethods* unk8; int unkC; unsigned unk10; };
struct Entry { int unk0, unk4; EntryObject* unk8; };
struct Table { unsigned unk0, unk4; Entry entries[1]; };
// Stand-in receiver: ECX points to its table pointer at +0; its class name is unknown.
struct TableOwner { Table* table; void FUN_00915200(unsigned size); void FUN_00914F10(EntryObject**, unsigned); };
void __fastcall FUN_009151B0(Table**);

// Resizes a table and moves its occupied entries.
// FUNCTION: 0x00915200
void TableOwner::FUN_00915200(unsigned size) {
    Table** table = &this->table;
    unsigned index = 0;
    if (size <= 0) { FUN_009151B0(table); return; }
    unsigned capacity;
    if (size < 8) capacity = 8;
    else { float n = (float)log((float)(size - 1)); n = (float)(n / 0.6931471824645996); n = (float)(n + 1.0); capacity = 1 << (unsigned)n; }
    Table* next = 0;
    next = (Table*)GMemory::Alloc(capacity * 12 + 8);
    next->unk0 = 0; next->unk4 = capacity - 1;
    for (unsigned i = 0; i < capacity; ++i) next->entries[i].unk0 = -2;
    if (*table) {
        unsigned count = (*table)->unk4;
        for (unsigned j=0; j<=count; ++j) {
            Entry* e = &(*table)->entries[index];
            if (e->unk0 != -2) {
                ((TableOwner*)&next)->FUN_00914F10(&e->unk8, e->unk8->unk10);
                if (e->unk8) e->unk8->unk8->release(e->unk8, 0);
                e->unk0 = -2;
            }
            ++index;
        }
        GMemory::Free(*table);
    }
    *table = next; next = 0; FUN_009151B0(&next);
}


