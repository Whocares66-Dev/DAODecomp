struct Key { char pad[16]; unsigned hash; };
struct RefHolder { int state; Key* target; int rest[3]; void Release(); };
struct FUN_00933D40_T { FUN_00933D40_T* FUN_00933D40(const int*); };
struct Table { int count; unsigned mask; RefHolder entries[1]; };
struct FUN_00935810_T { Table* table; void FUN_00935810(Key** key); };
// Removes a matching entry from a chained hash table.
// FUNCTION: 0x00935810
void FUN_00935810_T::FUN_00935810(Key** key) {
    Table* t = table;
    if (!t) return;
    Key* k = *key;
    unsigned mask = t->mask;
    unsigned hash = k->hash & mask;
    unsigned i = hash;
    register RefHolder* entry = &t->entries[i];
    if (entry->state == -2 || (entry->target->hash & mask) != hash) return;
    *(volatile unsigned*)&key = hash;
    unsigned prev = -1;
    while ((entry->target->hash & mask) != (unsigned)key || entry->target != k) {
        prev = i;
        i = entry->state;
        if (i == -1) return;
        entry = &t->entries[i];
    }
    if ((unsigned)key == i) {
        unsigned next = entry->state;
        if (next != -1) {
            RefHolder* n = &t->entries[next];
            entry->Release();
            ((FUN_00933D40_T*)entry)->FUN_00933D40((const int*)n);
            entry = n;
        }
    } else t->entries[prev].state = entry->state;
    entry->Release();
    --table->count;
}

