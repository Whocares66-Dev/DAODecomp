struct StringData { unsigned length; int unk4, unk8; unsigned char text[1]; };
struct Entry { int next; StringData* str; int unk8, unkC, unk10; };
struct Table { int unk0; unsigned mask; Entry entries[1]; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
int __stdcall FUN_0090F000(char*, char*);
struct HashArgs { unsigned length; const unsigned char* text; };
__forceinline unsigned HashText(HashArgs a) { return FUN_0090F100(a.text, a.length, 0x1505); }
__forceinline unsigned HashEntry(Entry* e, unsigned mask) { StringData* str = e->str; unsigned length = str->length & 0x7fffffff; HashArgs a = {length, str->text}; return HashText(a) & mask; }
struct GHash { Table* table; int FUN_0090DBC0(StringData*** key, unsigned bucket); };
// Searches the hash chain for a matching string.
// FUNCTION: 0x0090DBC0
int GHash::FUN_0090DBC0(StringData*** key, unsigned bucket) {
    unsigned index = bucket;
    Entry* entry = &table->entries[index];
    if (entry->next != -2 && HashEntry(entry, table->mask) == bucket) {
        do {
            if (HashEntry(entry, table->mask) == bucket) { char* rhs = (char*)(**key)->text; char* lhs = (char*)entry->str->text; if (!FUN_0090F000(lhs, rhs)) return index; }
            index = entry->next;
            if (index == -1) break;
            entry = &table->entries[index];
        } while (true);
    }
    return -1;
}






