#include <string.h>
#include <new>
struct RefData { unsigned length; int unk4, unk8; unsigned char text[1]; };
struct State { int unk0; RefData* unk4; void* unk8; };
struct Value { int unk0; RefData* unk4; void* unk8; Value(const Value&); };
struct Table { int count; unsigned mask; State entries[1]; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
void __fastcall FUN_00925120(State*);
struct Span { const unsigned char* text; unsigned len; };
__forceinline Span GetHashData(RefData* p) { Span s; s.len = p->length & 0x7fffffff; s.text = p->text; return s; }
__forceinline unsigned Hash(RefData* p) { Span s = GetHashData(p); return FUN_0090F100(s.text, s.len, 0x1505); }
// Removes an entry matching a reference-counted string from the table.

// FUNCTION: 0x009252F0
void __fastcall FUN_009252F0(Table** self, void*, RefData** key) {
    if (!*self) return;
    unsigned hash = Hash(*key);
    unsigned mask = (*self)->mask;
    unsigned current = mask & hash;
    State* entry = &(*self)->entries[current];
    if (entry->unk0 == -2) return;
    if ((Hash(entry->unk4) & mask) != current) return;
    unsigned index = current;
    unsigned previous = -1;
    do {
        RefData* textData = entry->unk4; Span span = GetHashData(textData); unsigned loopMask = (*self)->mask;
        if ((FUN_0090F100(span.text, span.len, 0x1505) & loopMask) == index && strcmp((const char*)entry->unk4->text, (const char*)(*key)->text) == 0) {
            if (index == current) {
                if (entry->unk0 != -1) {
                    State* next = &(*self)->entries[entry->unk0];
                    FUN_00925120(entry);
                    ((Value*)entry)->Value::Value(*(Value*)next);
                    entry = next;
                }
            } else {
                (*self)->entries[previous].unk0 = entry->unk0;
            }
            FUN_00925120(entry);
            --(*self)->count;
            return;
        }
        previous = current;
        current = entry->unk0;
        if (current == -1) return;
        entry = &(*self)->entries[current];
    } while (true);
}


