struct RefObj { int pad[3]; int refs; unsigned hash; void FUN_009802B0(); };
struct Value { int data[4]; };
Value* __fastcall FUN_00982A50(Value*, void*, const Value*);
void __fastcall FUN_00983480(Value*, void*, const Value*);
struct Entry { unsigned next; RefObj* key; Value value; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct Pair { RefObj* key; Value value; };
struct HashTable { Table* table; };
void __fastcall FUN_00936650(HashTable*, void*, unsigned);
// Inserts a key and value into the hash table, relocating a displaced entry if needed.
// FUNCTION: 0x009374A0
void __fastcall FUN_009374A0(HashTable* self, void*, const Pair* pair, unsigned hash)
{
    Table* table = self->table;
    if (!table) ((void (__thiscall *)(HashTable*, unsigned))FUN_00936650)(self, 8);
    else if (table->count * 5 > table->mask * 4 + 4) ((void (__thiscall *)(HashTable*, unsigned))FUN_00936650)(self, ((volatile Table*)table)->mask * 2 + 2);
    table = self->table;
    unsigned index = *(volatile unsigned*)&hash; index &= table->mask;
    ++table->count;
    Entry* entry = &self->table->entries[index];
    if (entry->next == 0xfffffffe) {
        entry->next = 0xffffffff;
        entry->key = pair->key;
        ++entry->key->refs;
        ((Value* (__thiscall *)(Value*, const Value*))FUN_00982A50)(&entry->value, &pair->value);
        return;
    }
    table = self->table;
    unsigned freeIndex = index;
    do { ++freeIndex; freeIndex &= table->mask; } while (table->entries[freeIndex].next != 0xfffffffe);
    Entry* freeEntry = &table->entries[freeIndex];
    int home = entry->key->hash; home &= table->mask;
    if (home == index) {
        if (freeEntry) {
            freeEntry->next = entry->next;
            freeEntry->key = entry->key;
            ++freeEntry->key->refs;
            ((Value* (__thiscall *)(Value*, const Value*))FUN_00982A50)(&freeEntry->value, &entry->value);
        }
        RefObj* key = pair->key;
        ++key->refs;
        RefObj* oldKey = entry->key;
        if (--oldKey->refs == 0) oldKey->FUN_009802B0();
        entry->key = key;
        ((void (__thiscall *)(Value*, const Value*))FUN_00983480)(&entry->value, &pair->value);
        entry->next = freeIndex;
    } else {
        Entry* previous = &table->entries[entry->key->hash & table->mask];
        while (previous->next != index) {
            previous = &table->entries[previous->next];
        }
        if (freeEntry) {
            freeEntry->next = entry->next;
            freeEntry->key = entry->key;
            ++freeEntry->key->refs;
            ((Value* (__thiscall *)(Value*, const Value*))FUN_00982A50)(&freeEntry->value, &entry->value);
        }
        previous->next = freeIndex;
        RefObj* key = pair->key;
        ++key->refs;
        RefObj* oldKey = entry->key;
        if (--oldKey->refs == 0) oldKey->FUN_009802B0();
        entry->key = key;
        ((void (__thiscall *)(Value*, const Value*))FUN_00983480)(&entry->value, &pair->value);
        entry->next = 0xffffffff;
    }
}
















