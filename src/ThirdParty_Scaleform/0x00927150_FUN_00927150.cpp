struct RefObject;
struct RefMethods { void (__thiscall *addref)(RefObject*); void (__fastcall *release)(RefObject*, int); };
struct RefObject { int unk0, unk4; RefMethods* unk8; };
struct Value { unsigned unk0, unk4; RefObject* unk8; };
struct Pair { unsigned key; RefObject* value; };
struct HashObject { unsigned unk0, unk4; RefObject* unk8; unsigned FUN_00961670(unsigned); };
struct Table { unsigned count, mask; HashObject entries[1]; };
Value* __fastcall FUN_009869A0(Value*, void*, const Value*);
struct TableRef { Table* table; void FUN_00926410(unsigned); void FUN_00927150(Pair*, unsigned); };
// Inserts a pair into the hash table, relocating an existing entry on collision.
// FUNCTION: 0x00927150
void TableRef::FUN_00927150(Pair* pair, unsigned hash) {
    if (!table) FUN_00926410(8);
    else if (table->count * 5 > table->mask * 4 + 4) FUN_00926410(table->mask * 2 + 2);
    hash &= table->mask;
    ++table->count;
    Table* t = table;
    HashObject* entry = &t->entries[hash];
    if (entry->unk0 == 0xfffffffe) {
        entry->unk0 = -1;
        entry->unk4 = pair->key;
        RefObject* p = pair->value; if (p) p->unk8->addref(p);
        entry->unk8 = pair->value;
        return;
    }
    unsigned mask = t->mask;
    unsigned freeIndex = hash;
    do { freeIndex = (freeIndex + 1) & mask; } while (t->entries[freeIndex].unk0 != 0xfffffffe);
    HashObject* freeEntry = &t->entries[freeIndex];
    unsigned count = 4, h = 0x1505;
    do { h *= 0x1003f; --count; h += *((unsigned char*)entry + count + 4); } while (count > 0);
    if ((h & mask) == hash) {
        if (freeEntry) ((Value* (__thiscall *)(Value*, const Value*))FUN_009869A0)((Value*)freeEntry, (Value*)entry);
        entry->unk4 = pair->key;
        RefObject* p = pair->value; if (p) p->unk8->addref(p);
        if (entry->unk8) entry->unk8->unk8->release(entry->unk8, 0);
        ((volatile HashObject*)entry)->unk8 = pair->value;
        ((volatile HashObject*)entry)->unk0 = freeIndex;
    } else {
        unsigned pos = entry->FUN_00961670(mask);
        HashObject* prev = &t->entries[pos];
        while (prev->unk0 != hash) prev = &t->entries[prev->unk0];
        if (freeEntry) ((Value* (__thiscall *)(Value*, const Value*))FUN_009869A0)((Value*)freeEntry, (Value*)entry);
        prev->unk0 = freeIndex;
        entry->unk4 = pair->key;
        RefObject* p = pair->value; if (p) p->unk8->addref(p);
        if (entry->unk8) entry->unk8->unk8->release(entry->unk8, 0);
        ((volatile HashObject*)entry)->unk8 = pair->value;
        ((volatile HashObject*)entry)->unk0 = -1;
    }
}




