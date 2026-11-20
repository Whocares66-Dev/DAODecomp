unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
struct StringData { unsigned length; int unk4; int unk8; unsigned char text[1]; };
struct Key { StringData* data; };
struct Entry { int unk0; int value; int unk8; };
struct Table { int unk0; unsigned mask; int unk8; Entry entries[1]; };
struct HashTable {
    Table* table;
    int FUN_00918A20(Key** key, unsigned hash);
    bool FUN_00919FA0(Key* input, int* out);
};
// Looks up a string key and optionally copies its associated value.
// FUNCTION: 0x00919FA0
bool HashTable::FUN_00919FA0(Key* input, int* out) {
    Key* key = input;
    if (table) {
        StringData* data = key->data;
        unsigned length = data->length & 0x7fffffff;
        const unsigned char* __restrict text = data->text;
        unsigned hash = FUN_0090F100(text, length, 0x1505);
        unsigned bucket = table->mask & hash;
        int index = FUN_00918A20(&key, bucket);
        if (index >= 0) {
            Entry* entry = &table->entries[index];
            if (entry) {
                if (out) *out = entry->value;
                return true;
            }
        }
    }
    return false;
}




