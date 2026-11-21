struct RefThing { int refCount; void FUN_00924950(); };
struct Inner { int value; };
struct WrapperSource { Inner* inner; RefThing** ref; };
struct Wrapper { int value; RefThing* ref; void Assign(const WrapperSource&); };
struct Entry { unsigned next; Wrapper value; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct HashTable { Table* table; void FUN_00993BF0(unsigned); void FUN_009944D0(const WrapperSource&, unsigned); };
// Inserts an entry into the table, relocating an existing collision when needed.
// FUNCTION: 0x009944D0
void HashTable::FUN_009944D0(const WrapperSource& source, unsigned hash) {
    volatile int unused = 0;
    if (!table) FUN_00993BF0(8);
    else if (table->count * 5 > table->mask * 4 + 4) FUN_00993BF0(table->mask * 2 + 2);
    Table* current = *(Table* volatile*)&table; unsigned index = *(volatile unsigned*)&hash; index &= current->mask;
    ++current->count;
    Table* t = table;
    Entry* e = &t->entries[index];
    if (e->next == (unsigned)-2) {
        Inner* inner = source.inner; int value = inner->value; RefThing** refs = source.ref;
        RefThing* p = *refs;
        if (p) ++p->refCount;
        p = *refs;
        e->next = -1;
        e->value.value = value;
        if (p) ++p->refCount;
        e->value.ref = p;
        if (p) p->FUN_00924950();
    } else {
        unsigned freeIndex = index;
        do { freeIndex = (freeIndex + 1) & t->mask; } while (t->entries[freeIndex].next != (unsigned)-2);
        Entry* dest = &t->entries[freeIndex];
        Wrapper* value = &e->value;
        unsigned home = value->value & t->mask;
        if (home == index) {
            if (dest) { dest->next = e->next; dest->value.value = value->value; RefThing* r = value->ref; if (r) ++r->refCount; dest->value.ref = value->ref; }
            value->Assign(source);
            e->next = freeIndex;
        } else {
            Entry* prev = &t->entries[home];
            while (prev->next != index) prev = &t->entries[prev->next];
            if (dest) { dest->next = e->next; dest->value.value = value->value; RefThing* r = value->ref; if (r) ++r->refCount; dest->value.ref = value->ref; }
            prev->next = freeIndex;
            value->Assign(source);
            e->next = -1;
        }
    }
}


