struct HashText { unsigned hash; int unk4, unk8; unsigned char text[1]; };
struct HashEntry { HashText* value; };
struct HashKey { HashEntry* entry; };
struct Pair { HashEntry* key; int* value; };
struct HashTable;
struct Result { HashTable* owner; unsigned index; __forceinline bool IsEnd() const; __forceinline int& Value() const; };
struct HashTable {
    struct Entry { int unk0, unk4, value; };
    struct Data { unsigned unk0, mask; Entry entries[1]; };
    Data* unk0;
    Result* FUN_00919010(Result*, HashKey*);
    void FUN_0091B2F0(void*, unsigned);
    void FUN_0091D190(HashEntry*, int*);
};
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
__forceinline unsigned Hash(const unsigned char* text, unsigned length) { return FUN_0090F100(text, length, 0x1505); }
__forceinline bool Result::IsEnd() const { return !owner || !owner->unk0 || index > owner->unk0->mask; }
__forceinline int& Result::Value() const { return owner->unk0->entries[index].value; }
__forceinline void Insert(HashTable* table, Pair* pair, HashEntry* key, int* value, const unsigned char* text, unsigned length) {
    pair->key = key; pair->value = value;
    unsigned hash = Hash(text, length);
    table->FUN_0091B2F0(pair, hash);
}
// Updates an existing entry or inserts the key and value using its hash.
// FUNCTION: 0x0091D190
void HashTable::FUN_0091D190(HashEntry* key, int* value) {
    HashEntry* original = key;
    union { Result result; Pair pair; };
    *(HashEntry* volatile*)&key = original;
    FUN_00919010(&result, (HashKey*)&key);
    if (!result.IsEnd()) {
        result.Value() = *value;
        return;
    }
    Insert(this, &pair, original, value, original->value->text, original->value->hash & 0x7fffffff);
}
