struct Owner;
void __fastcall FUN_009252B0(Owner* self);
struct Ref { int pad[4]; unsigned hash; };
struct Object { int next; Ref* ref; int payload[7]; Object* FUN_0099B830(const Object&); };
struct Table { int count; unsigned mask; Object entries[1]; };
struct HashTable { Table* table; void FUN_0099BC40(Ref** key); };
// Removes a matching reference from the chained hash table.
// FUNCTION: 0x0099BC40
void HashTable::FUN_0099BC40(Ref** key) {
    Table* t = table;
    if (!t) return;
    Ref* k = *key;
    unsigned mask = t->mask;
    unsigned hash = k->hash & mask;
    unsigned i = hash;
    Object* e = &t->entries[i];
    if (e->next == -2 || (e->ref->hash & mask) != hash) return;
    *(volatile unsigned*)&key = hash;
    unsigned prev = -1;
    while ((e->ref->hash & mask) != (unsigned)key || e->ref != k) {
        prev = i;
        i = e->next;
        if (i == -1) return;
        e = &t->entries[i];
    }
    if ((unsigned)key == i) {
        unsigned next = e->next;
        if (next != -1) {
            Object* n = &t->entries[next];
            FUN_009252B0((Owner*)e);
            e->FUN_0099B830(*n);
            e = n;
        }
    } else t->entries[prev].next = e->next;
    FUN_009252B0((Owner*)e);
    --table->count;
}
