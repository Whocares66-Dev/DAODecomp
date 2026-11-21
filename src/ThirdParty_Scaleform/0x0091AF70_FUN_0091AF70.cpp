#include <windows.h>
extern "C" void _WriteBarrier();
#pragma intrinsic(_WriteBarrier)
struct GMemory { static void __stdcall Free(void*); };
struct Ref { int pad[2]; volatile LONG refs; };
struct RCPtr { Ref* p; void Assign(const RCPtr&); __forceinline RCPtr(Ref* n) : p(n) { InterlockedExchangeAdd(&p->refs, 1); } };
struct HashObject { unsigned next; unsigned key; RCPtr value; unsigned FUN_00961670(unsigned);
    __forceinline HashObject(unsigned k, Ref* p) : next(-1), key((_WriteBarrier(), k)), value(p) {}
};
struct Data { unsigned count, mask; HashObject entries[1]; };
struct Pair { unsigned* key; RCPtr* value; };
struct Table { Data* data; void FUN_00919370(unsigned); void FUN_0091AF70(Pair*, unsigned); };
unsigned HashObject::FUN_00961670(unsigned mask) {
    unsigned count = 4; unsigned result = 0x1505;
    do { result *= 0x1003f; --count; result += *((unsigned char*)this + count + 4); } while (count > 0);
    return result & mask;
}
// Inserts a key and reference-counted value into the hash table.
// FUNCTION: 0x0091AF70
void Table::FUN_0091AF70(Pair* pair, unsigned hash) {
    struct { unsigned temp; unsigned spare; } local; (volatile unsigned&)local.temp = 0;
    Data* initial = (Data* volatile&)data;
    if (!initial) FUN_00919370(8);
    else if (initial->count * 5 > initial->mask * 4 + 4) FUN_00919370((volatile unsigned&)initial->mask * 2 + 2);
    Data* current = (Data* volatile&)data;
    unsigned index = (volatile unsigned&)hash; index &= current->mask;
    ++current->count;
    Data* d = data;
    HashObject* entry = &d->entries[index];
    if (entry->next == (unsigned)-2) {
        local.temp = *pair->key;
        Ref* p = pair->value->p;
        InterlockedExchangeAdd(&p->refs, 1);
        entry->HashObject::HashObject((volatile unsigned&)local.temp, p);
        if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p);
    } else {
        unsigned empty = index;
        do { empty = (empty + 1) & d->mask; } while (d->entries[empty].next != (unsigned)-2);
        HashObject* dest = &d->entries[empty];
        unsigned mask = d->mask; unsigned i = 4; unsigned h = 0x1505;
        do { h = h * 0x1003f + ((unsigned char*)&entry->key)[--i]; } while (i > 0);
        if ((h & mask) == index) {
            if (dest) { dest->next = entry->next; dest->key = entry->key; dest->value.p = entry->value.p; InterlockedExchangeAdd(&dest->value.p->refs, 1); }
            entry->key = *pair->key;
            entry->value.Assign(*pair->value);
            entry->next = empty;
        } else {
            unsigned home = entry->FUN_00961670(mask);
            HashObject* prev = &d->entries[home];
            while (prev->next != index) prev = &d->entries[prev->next];
            if (dest) { dest->next = entry->next; dest->key = entry->key; dest->value.p = entry->value.p; InterlockedExchangeAdd(&dest->value.p->refs, 1); }
            prev->next = empty; _WriteBarrier();
            entry->key = *pair->key;
            entry->value.Assign(*pair->value);
            entry->next = -1;
        }
    }
}













