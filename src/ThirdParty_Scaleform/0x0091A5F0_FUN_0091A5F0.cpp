#include <windows.h>
struct Ref { unsigned length; int unk4; long refs; unsigned char text[1]; };
struct RCPtr { Ref* p; void Assign(const RCPtr&); };
struct Value { RCPtr ptr; char flag; };
struct Object009188C0 { unsigned next; Value value; Object009188C0(const Object009188C0&); };
struct Table { unsigned count; unsigned mask; Object009188C0 entries[1]; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
void __fastcall FUN_009197F0(Table**, void*, unsigned);
inline void* operator new(unsigned, void* p) { return p; }
__forceinline unsigned HashValue(const Value& v) { unsigned n = v.ptr.p->length & 0x7fffffff; const unsigned char* __restrict text = v.ptr.p->text; return FUN_0090F100(text,n,0x1505); }
// Inserts a value into the hash table, relocating an occupied bucket when needed.
// FUNCTION: 0x0091A5F0
void __fastcall FUN_0091A5F0(Table** self, void*, const Value& value, unsigned hash) {
    Table* t = *self;
    if (!t) ((void (__thiscall *)(Table**, unsigned))FUN_009197F0)(self, 8);
    else if (t->count * 5 > t->mask * 4 + 4) ((void (__thiscall *)(Table**, unsigned))FUN_009197F0)(self, ((volatile Table*)t)->mask * 2 + 2);
    t = *(Table* volatile*)self;
    unsigned index = *(volatile unsigned*)&hash;
    index &= t->mask;
    ++t->count;
    t = *self;
    Object009188C0* entry = &t->entries[index];
    if (entry->next == 0xfffffffe) {
        entry->next = 0xffffffff;
        entry->value.ptr.p = value.ptr.p;
        InterlockedExchangeAdd(&entry->value.ptr.p->refs, 1);
        entry->value.flag = value.flag;
        return;
    }
    unsigned freeIndex = index;
    unsigned mask = t->mask;
    do { freeIndex = (freeIndex + 1) & mask; } while (t->entries[freeIndex].next != 0xfffffffe);
    Object009188C0* freeEntry = &t->entries[freeIndex];
    Value* p = &entry->value;
    unsigned home = HashValue(*p) & mask;
    if (home == index) {
        if (freeEntry) new (freeEntry) Object009188C0(*entry);
        p->ptr.Assign(value.ptr);
        p->flag = value.flag;
        entry->next = freeIndex;
        return;
    } else {
        mask = (*self)->mask;
        home = HashValue(*p) & mask;
        t = *self;
        Object009188C0* prev = &t->entries[home];
        while (prev->next != index) prev = &t->entries[prev->next];
        if (freeEntry) new (freeEntry) Object009188C0(*entry);
        prev->next = freeIndex;
        p->ptr.Assign(value.ptr);
        p->flag = value.flag;
        entry->next = 0xffffffff;
        return;
    }
}



