struct Key { int a, b, c; };
struct EntryObject { bool FUN_009D8230(int, int, int); };
struct Entry { int next, hash; EntryObject* object; int unkC, value; };
struct Table { int pad[2]; Entry entries[1]; };
struct Lookup { Table* table; int FUN_009D9A30(Key*, int); };
// Finds a matching entry in a hash chain.
// FUNCTION: 0x009D9A30
int Lookup::FUN_009D9A30(Key* key, int hash) {
    Entry* e = &table->entries[hash];
    int index = hash;
    if (e->next != -2 && e->hash == hash) {
        do {
            if (e->hash == hash && e->object->FUN_009D8230(e->value, key->a, key->c)) return index;
            index = e->next;
            if (index == -1) break;
            e = &table->entries[index];
        } while (true);
    }
    return -1;
}
