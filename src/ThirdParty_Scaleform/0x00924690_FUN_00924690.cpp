#include <string.h>
struct StringData { unsigned length; int unk4, unk8; char text[1]; };
struct Entry { int next; StringData* value; int unk8; };
struct Table { int unk0; unsigned mask; Entry entries[1]; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
__forceinline unsigned Hash(const unsigned char* text, unsigned length, unsigned mask) { return FUN_0090F100(text, length & 0x7fffffff, 0x1505) & mask; }
// Searches a chained hash bucket for a matching string.
// FUNCTION: 0x00924690
int __fastcall FUN_00924690(Table** self, void*, StringData*** key, unsigned index) {
    unsigned current = index;
    Entry* entry = &(*self)->entries[index];
    unsigned mask;
    if (entry->next == -2 || Hash((unsigned char*)entry->value->text, entry->value->length, (*self)->mask) != index) return -1;
    do {

        if (Hash((unsigned char*)entry->value->text, entry->value->length, (*self)->mask) == index && strcmp(entry->value->text, (**key)->text) == 0) return current;
        current = entry->next;
        if (current == -1) return -1;
        entry = &(*self)->entries[current];
    } while (true);
}





