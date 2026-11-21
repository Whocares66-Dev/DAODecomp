struct EntryValue {
    char pad0[0x10];
    unsigned hash;
};

struct Entry {
    int next;
    EntryValue* value;
};

struct Table {
    unsigned count;
    unsigned mask;
    Entry entries[1];
};

struct FUN_00980080_Class {
    Table* table;

    void FUN_00980180(unsigned size);
    void FUN_00980080(EntryValue* const& value, unsigned hash);
};

// Inserts a value at its hash bucket, relocating the previous entry and updating its chain.
// FUNCTION: 0x00980080
void FUN_00980080_Class::FUN_00980080(EntryValue* const& value, unsigned hash) {
    if (!table) {
        FUN_00980180(8);
    } else if (table->count * 5 > (table->mask + 1) * 4) {
        FUN_00980180((table->mask + 1) * 2);
    }

    Table* t = table;
    hash &= table->mask;
    ++table->count;
    t = (Table* volatile&)table;
    unsigned index = hash;
    Entry& slot = t->entries[index];
    int next = slot.next;
    if (next == -2) {
        slot.next = -1;
        slot.value = value;
        return;
    }

    unsigned freeIndex = index;
    do {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != -2);

    Entry* freeEntry = &t->entries[freeIndex];
    unsigned home = slot.value->hash & t->mask;
    if (home == index) {
        if (freeEntry) {
            freeEntry->next = next;
            freeEntry->value = slot.value;
        }
        slot.value = value;
        slot.next = freeIndex;
        return;
    }

    Entry* prev = &t->entries[home];
    while (prev->next != index) {
        prev = &t->entries[prev->next];
    }
    if (freeEntry) {
        freeEntry->next = next;
        freeEntry->value = slot.value;
    }
    prev->next = freeIndex;
    slot.value = value;
    slot.next = -1;
}
