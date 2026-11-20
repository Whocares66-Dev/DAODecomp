struct StringData { unsigned length; int unk4, unk8; unsigned char text[1]; };
struct Entry { unsigned next; StringData* value; int unk8, unkC; };
struct Table { int unk0; unsigned mask; Entry entries[1]; };
struct FUN_00918960_Class { Table* table; unsigned FUN_00918960(StringData*** key, unsigned original); };
struct HashText { const unsigned char* text; };
unsigned __stdcall FUN_0090F100(HashText, unsigned, unsigned);
int __stdcall FUN_0090F000(const char*, const char*);
// Finds a string in a hash chain.
// FUNCTION: 0x00918960
unsigned FUN_00918960_Class::FUN_00918960(StringData*** key, unsigned original) {
    unsigned index = original;
    Table* t = table;
    Entry* entry = &t->entries[index];
    if (entry->next != 0xfffffffe) {
        StringData* value = entry->value;
        unsigned mask = t->mask;
        unsigned length = value->length & 0x7fffffff;
        HashText text = { value->text };
        if ((FUN_0090F100(text, length, 0x1505) & mask) == original) {
            do {
                value = entry->value;
                length = value->length & 0x7fffffff;
                mask = table->mask;
                text.text = value->text;
                if ((FUN_0090F100(text, length, 0x1505) & mask) == original) {
                    const char* rhs = (char*)(**key)->text;
                    const char* lhs = (char*)entry->value->text;
                    if (FUN_0090F000(lhs, rhs) == 0) return index;
                }
                index = entry->next;
                if (index == 0xffffffff) break;
                entry = &table->entries[index];
            } while (true);
        }
    }
    return 0xffffffff;
}

