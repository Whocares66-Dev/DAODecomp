#include <windows.h>
#include <math.h>
class GMemory { public: static void* __stdcall Alloc(unsigned); static void __stdcall Free(void*); };
struct Ref { unsigned length; int unk4; LONG refs; unsigned char text[1]; };
struct Entry { int next; Ref* value; int unk8; };
struct Table { unsigned unk0; unsigned mask; Entry entries[1]; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
void __fastcall FUN_00918EF0(Table**);
void FUN_0091A5F0();
typedef void (__thiscall *InsertFn)(Table**, Ref**, unsigned);
// Resizes a hash table and transfers its occupied entries.
// FUNCTION: 0x009197F0
void __fastcall FUN_009197F0(Table** table, void*, unsigned size)
{
    unsigned i = 0;
    if (!(size > 0)) { FUN_00918EF0(table); return; }
    unsigned count;
    if (size < 8) count = 8;
    else {
        float f = (float)log((float)(size - 1));
        f = (float)(f / 0.6931471824645996);
        f = (float)(f + 1.0);
        count = 1 << (unsigned)f;
    }
    Table* newTable = 0;
    newTable = (Table*)GMemory::Alloc(count * 12 + 8);
    newTable->unk0 = 0;
    newTable->mask = count - 1;
    for (unsigned j = 0; j < count; ++j) newTable->entries[j].next = -2;
    if (*table) {
        unsigned remaining = (*table)->mask + 1;
        do {
            Entry* entry = &(*table)->entries[i];
            if (entry->next != -2) {
                Ref** ref = &entry->value;
                Ref* value = *ref;
                unsigned length = value->length & 0x7fffffff;
                const unsigned char* __restrict text = value->text;
                unsigned hash = FUN_0090F100(text, length, 0x1505);
                ((InsertFn)FUN_0091A5F0)(&newTable, ref, hash);
                Ref* p = *ref;
                if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p);
                entry->next = -2;
            }
            ++i;
        } while (--remaining);
        GMemory::Free(*table);
    }
    *table = newTable;
    newTable = 0;
    FUN_00918EF0(&newTable);
}




