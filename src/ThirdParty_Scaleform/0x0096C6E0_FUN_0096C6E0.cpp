struct StringData { unsigned length; int unk4; int unk8; unsigned char text[1]; };
struct RCPtr { StringData* data; void Assign(const RCPtr&); };
struct Pair { RCPtr* key; int* value; };
struct Entry { RCPtr key; int value; int unk8; };
struct Table { int unk0; unsigned mask; int unk8; Entry entries[1]; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
__forceinline unsigned Hash(const unsigned char* text, unsigned length) { return FUN_0090F100(text, length & 0x7fffffff, 0x1505); }
struct HashTable {
    Table* table;
    int FUN_00924690(Pair*, unsigned);
    void FUN_0091B2F0(Pair*, unsigned);
    void FUN_0096C6E0(Pair*);
};
// Updates an existing entry or inserts the supplied pair.
// FUNCTION: 0x0096C6E0
void HashTable::FUN_0096C6E0(Pair* pair) {
    unsigned hash = Hash(pair->key->data->text, pair->key->data->length);
    if (table) {
        unsigned bucket = table->mask; bucket &= hash; int index = FUN_00924690(pair, bucket);
        if (index >= 0) {
            Entry* entry = &table->entries[index];
            entry->key.Assign(*pair->key);
            entry->value = *pair->value;
            return;
        }
    }
    FUN_0091B2F0(pair, hash);
}





