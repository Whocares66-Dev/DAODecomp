#include <windows.h>
struct GMemory { static void __stdcall Free(void*); };
struct Ref { unsigned length; int unk4; volatile LONG refs; unsigned char text[1]; };
struct RCPtr {
 Ref* p;
 void Assign(const RCPtr&);
 __forceinline RCPtr(const RCPtr& q) throw(): p(q.p) { InterlockedExchangeAdd(&p->refs,1); }
 __forceinline ~RCPtr() throw() { if (InterlockedExchangeAdd(&p->refs,-1)-1==0) GMemory::Free(p); }
};
struct Arg { RCPtr* value; int* other; };
struct Pair {
 RCPtr value; int other;
 __forceinline Pair(const Arg& q) throw():value(*q.value), other(*q.other) {}
 __forceinline Pair(const Pair& q) throw():value(q.value), other(q.other) {}
 __forceinline void Assign(const Arg& q) { value.Assign(*q.value); other=*q.other; }
};
__forceinline void* operator new(unsigned, void* p) { return p; }
struct Object { int next; Pair data; void* FUN_00918890(const int*);
 __forceinline Object(int n,const Pair& p) throw():next(n),data(p) {}
};
struct Table { unsigned count, mask; Object entries[1]; };
struct PtrArg { Arg* p; };
struct HashArg { unsigned value; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
void __fastcall FUN_00919500(Table**, void*, unsigned);
// Inserts a reference and its associated value into a hash table.
// FUNCTION: 0x0091B2F0
void __fastcall FUN_0091B2F0(Table** table, PtrArg arg, volatile HashArg hash)
{
    { volatile unsigned zero = 0; }
    unsigned mask = 0;
    if (!*table) ((void (__thiscall *)(Table**, unsigned))FUN_00919500)(table, 8);
    else if ((*table)->count * 5 > (*table)->mask * 4 + 4) ((void (__thiscall *)(Table**, unsigned))FUN_00919500)(table, (*table)->mask * 2 + 2);
    Table* data = *(Table* volatile*)table;
    unsigned index = hash.value;
    index &= data->mask;
    ++data->count;
    Object* entry = &(*table)->entries[index];
    if (entry->next == -2) {
        Pair p(*arg.p);
        new(entry) Object(-1,p);
    } else {
        unsigned empty = index;
        mask = (*table)->mask;
        do { empty = (empty + 1) & mask; } while ((*table)->entries[empty].next != -2);
        Object* dest = &(*table)->entries[empty];
        Pair* value = &entry->data;
        unsigned len = value->value.p->length & 0x7fffffff; const unsigned char* text = value->value.p->text; unsigned h = FUN_0090F100(text, len, 0x1505) & mask;
        if (h == index) {
            if (dest) dest->FUN_00918890((int*)entry);
            value->Assign(*arg.p);

            entry->next = empty;
        } else {
            mask = (*table)->mask;
            len = value->value.p->length & 0x7fffffff; text = value->value.p->text; unsigned h2 = FUN_0090F100(text, len, 0x1505) & mask;
            Object* prev = &(*table)->entries[h2];
            while (prev->next != index) prev = &(*table)->entries[prev->next];
            if (dest) dest->FUN_00918890((int*)entry);
            prev->next = empty;
            value->Assign(*arg.p);

            entry->next = -1;
        }
    }
}


