#include <windows.h>
#include <math.h>
class GMemory { public: static void* __stdcall Alloc(unsigned); static void __stdcall Free(void*); };
struct Ref { unsigned length; int unk4; LONG refs; unsigned char text[1]; };
struct Entry { int next; Ref* value; int unk8; };
struct Table { unsigned unk0; unsigned mask; Entry entries[1]; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
void __fastcall FUN_00918EF0(Table**);
// Four-byte POD arguments stay on the stack under VC8 fastcall.
// This represents the observed ECX-plus-two-stack-arguments ABI without
// assigning the unnamed callee to an unevidenced class.
struct RefArg { Ref** value; };
struct HashArg { unsigned value; };
void __fastcall FUN_0091A470(Table**, RefArg, HashArg);
__forceinline unsigned HashRef(const unsigned char* text, unsigned len) { return FUN_0090F100(text, len & 0x7fffffff, 0x1505); }
// Resizes a table and reinserts its occupied entries.
// FUNCTION: 0x00919500
void __fastcall FUN_00919500(Table** table, void*, unsigned count)
{
    unsigned zero = 0;
    if (count <= zero) { FUN_00918EF0(table); return; }
    unsigned size;
    if (count < 8) size = 8;
    else {
        float f = (float)log((float)(count - 1));
        f = (float)(f / 0.6931471824645996);
        f = (float)(f + 1.0);
        size = 1 << (unsigned)f;
    }
    count = zero;
    Table*& newTable = *(Table**)&count;
    newTable = (Table*)GMemory::Alloc(size * 12 + 8);
    newTable->unk0 = zero;
    newTable->mask = size - 1;
    for (unsigned i = zero; i < size; ++i) newTable->entries[i].next = -2;
    if (*table) {
        unsigned n = (*table)->mask + 1;
        unsigned i = zero;
        do {
            Entry* e = &(*table)->entries[i];
            if (e->next != -2) {
                unsigned hash = HashRef(e->value->text, e->value->length);
                RefArg refArg = { &e->value };
                HashArg hashArg = { hash };
                FUN_0091A470(&newTable, refArg, hashArg);
                Ref* ref = e->value;
                if (InterlockedExchangeAdd(&ref->refs, -1) - 1 == 0) GMemory::Free(ref);
                e->next = -2;
            }
            ++i;
        } while (--n);
        GMemory::Free(*table);
    }
    *table = newTable;
    newTable = (Table*)zero;
    FUN_00918EF0(&newTable);
}





