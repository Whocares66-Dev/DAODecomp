#include <windows.h>
struct GMemory { static void __stdcall Free(void*); };
struct RCNode { unsigned length; int unk4; volatile LONG refCount; unsigned char text[1]; };
struct RCPtr { RCNode* p; __forceinline RCPtr(RCNode* n):p(n) { InterlockedExchangeAdd(&n->refCount,1); } void Assign(const RCPtr&); };
struct Object009188C0 { int next; RCPtr value; char flag; Object009188C0(const Object009188C0&); __forceinline Object009188C0(RCNode* n,char f):next(-1),value(n),flag(f) {} };
struct Table { unsigned count; unsigned mask; Object009188C0 entries[1]; };
struct Input { RCPtr* value; char* flag; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
void __fastcall FUN_009197F0(Table**, void*, unsigned);
typedef void (__thiscall *ResizeFn)(Table**, unsigned);
__forceinline unsigned HashValue(const RCPtr& v) { unsigned length = v.p->length & 0x7fffffff; const unsigned char* __restrict text = v.p->text; return FUN_0090F100(text, length, 0x1505); }
// Inserts a value into a chained hash table, relocating an existing entry if needed.
// FUNCTION: 0x0091B4B0
void __fastcall FUN_0091B4B0(Table** self, void*, Input* input, unsigned hash) {
    struct { Object009188C0* entry; unsigned mask; char flag; } state;
    (volatile unsigned&)state.mask = 0;
    Table* table = *self;
    if (!table) ((ResizeFn)FUN_009197F0)(self, 8);
    else if (table->count * 5 > table->mask * 4 + 4) ((ResizeFn)FUN_009197F0)(self, ((volatile Table*)table)->mask * 2 + 2);
    table = (Table* volatile&)*self;
    unsigned index = (volatile unsigned&)hash; index &= table->mask;
    ++table->count;
    table = *self;
    state.entry = &table->entries[index];
    if (state.entry->next == -2) {
        RCNode* node = input->value->p;
        InterlockedExchangeAdd(&node->refCount, 1);
        state.flag = *input->flag;
        state.entry->Object009188C0::Object009188C0(node, state.flag);
        if (InterlockedExchangeAdd(&node->refCount, -1) - 1 == 0) GMemory::Free(node);
    } else {
        unsigned freeIndex = index;
        state.mask = table->mask;
        do { freeIndex = (freeIndex + 1) & state.mask; } while (table->entries[freeIndex].next != -2);
        Object009188C0* dest = &table->entries[freeIndex];
        RCPtr* value = &state.entry->value;
        RCNode* node = value->p;
        if ((HashValue(*value) & state.mask) == index) {
            if (dest) dest->Object009188C0::Object009188C0(*state.entry);
            value->Assign(*input->value);
            *((char*)value + 4) = *input->flag;
            state.entry->next = freeIndex;
        } else {
            unsigned mask2 = (*self)->mask;
            node = value->p;
            unsigned home = HashValue(*value) & mask2;
            table = *self;
            Object009188C0* prev = &table->entries[home];
            while (prev->next != index) prev = &table->entries[prev->next];
            if (dest) dest->Object009188C0::Object009188C0(*state.entry);
            prev->next = freeIndex;
            value->Assign(*input->value);
            *((char*)value + 4) = *input->flag;
            state.entry->next = -1;
        }
    }
}




