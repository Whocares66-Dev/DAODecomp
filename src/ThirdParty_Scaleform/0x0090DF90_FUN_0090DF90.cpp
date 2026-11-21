struct StringData { unsigned length; unsigned unk4; unsigned unk8; unsigned char text[1]; };
struct Table { unsigned unk0; unsigned mask; };
struct GHash { Table* table; int FUN_0090DBC0(StringData***, unsigned); void* FUN_0090DF90(StringData**); };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
struct HashArgs { unsigned length; const unsigned char* text; };
__forceinline unsigned HashText(HashArgs a) { return FUN_0090F100(a.text, a.length, 0x1505); }
// Hashes a key and returns the matching entry's payload.
// FUNCTION: 0x0090DF90
void* GHash::FUN_0090DF90(StringData** key) {
    StringData** saved = key;
    if (table) {
        StringData* record = *saved;
        unsigned length = record->length & 0x7fffffff;
        HashArgs args = {length, record->text};
        unsigned hash = HashText(args);
        unsigned mask = table->mask;
        int index = FUN_0090DBC0(&saved, mask & hash);
        if (index >= 0) {
            char* result = (char*)table + index * 0x14 + 0xc;
            if (result) return result + 4;
        }
    }
    return 0;
}


