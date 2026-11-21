void __fastcall FUN_00924950(int* p);

struct Value {
    unsigned key;
    int* volatile ptr;

    __forceinline int* operator=(const Value& source) {
        static_cast<volatile Value*>(this)->key = source.key;

        int* p = source.ptr;
        if (p)
            ++*p;
        int* old = ptr;
        if (old)
            FUN_00924950(old);

        p = source.ptr;
        ptr = p;
        return p;
    }
};

struct Entry {
    unsigned next;
    Value value;

    __forceinline void CopyInto(Entry* dest) const {
        dest->next = next;
        dest->value.key = static_cast<const volatile Entry*>(this)->value.key;
        int* p = value.ptr;
        if (p)
            ++*p;
        dest->value.ptr = value.ptr;
    }
};

struct Table {
    unsigned count;
    unsigned mask;
    Entry entries[1];
};

struct HashTable {
    Table* table;
    void FUN_00993BF0(unsigned capacity);
    int* FUN_009942A0(const Value& value, unsigned hash);
};

// Inserts a value into the hash table, relocating an occupied bucket when needed.
// FUNCTION: 0x009942A0
int* HashTable::FUN_009942A0(const Value& value, volatile unsigned hash) {
    const unsigned empty = 0xfffffffe;
    const unsigned end = 0xffffffff;
    if (!table)
        FUN_00993BF0(8);
    else if (table->count * 5 > table->mask * 4 + 4)
        FUN_00993BF0(table->mask * 2 + 2);

    Table* current = table;
    unsigned index = hash;
    index &= current->mask;
    ++current->count;
    Entry* __restrict entry = &table->entries[index];
    if (entry->next == empty) {
        static_cast<volatile Entry*>(entry)->next = end;
        entry->value.key = static_cast<const volatile Value&>(value).key;
        int* p = value.ptr;
        if (p)
            ++*p;
        entry->value.ptr = value.ptr;
        return p;
    }

    unsigned freeIndex = index;
    do {
        freeIndex = (freeIndex + 1) & table->mask;
    } while (table->entries[freeIndex].next != empty);
    Entry* freeEntry = &table->entries[freeIndex];
    unsigned home = entry->value.key & table->mask;

    if (home == index) {
        if (freeEntry)
            entry->CopyInto(freeEntry);
        int* result = (entry->value = value);
        entry->next = freeIndex;
        return result;
    } else {
        Entry* prev = &table->entries[home];
        while (prev->next != index)
            prev = &table->entries[prev->next];
        if (freeEntry)
            entry->CopyInto(freeEntry);
        prev->next = freeIndex;
        int* result = (entry->value = value);
        entry->next = end;
        return result;
    }
}