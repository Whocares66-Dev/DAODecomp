extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

__forceinline void* operator new(unsigned, void* p) {
    return p;
}

struct SharedData {
    int unk0, unk4, unk8, refs;
    unsigned hash;
};

struct Payload {
    unsigned char unk0, unk1;
    unsigned short unk2;
    unsigned unk4, unk8, unkC;

    void FUN_00982A50(const Payload&);

    __forceinline Payload(const Payload& other) {
        FUN_00982A50(other);
        unk1 = other.unk1;
    }
};

struct Ptr {
    SharedData* p;

    __forceinline Ptr(const Ptr& other) : p(other.p) {
        ++p->refs;
        _ReadWriteBarrier();
    }
};

struct Value {
    Ptr ref;
    Payload payload;

    Value& operator=(const Value&);
    __forceinline Value(const Value& other) : ref(other.ref), payload(other.payload) {}
};

struct Obj {
    unsigned next;
    Value value;

    Obj(const Obj&);
    __forceinline Obj(const Value& v) : next(-1), value(v) {}
};

struct Table {
    unsigned count, mask;
    Obj entries[1];
};

struct Hash {
    Table* table;

    void FUN_0099BD00(unsigned);
    void FUN_0099C120(const Value&, volatile unsigned);
};

// Inserts a value into its hash bucket and repairs the chain if an entry is displaced.
// FUNCTION: 0x0099C120
void Hash::FUN_0099C120(const Value& value, volatile unsigned hash) {
    if (!table) {
        FUN_0099BD00(8);
    } else if (table->count * 5 > table->mask * 4 + 4) {
        FUN_0099BD00(table->mask * 2 + 2);
    }

    Table* initial = *(Table* volatile*)&table;
    unsigned index = hash;
    index &= initial->mask;
    ++initial->count;

    Table* t = table;
    Obj* entry = &t->entries[index];
    if (entry->next == -2) {
        new (entry) Obj(value);
        return;
    }

    unsigned freeIndex = index;
    do {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != -2);

    Obj* freeEntry = &t->entries[freeIndex];
    unsigned home = entry->value.ref.p->hash & t->mask;
    if (home == index) {
        new (freeEntry) Obj(*entry);
        entry->value = value;
        entry->next = freeIndex;
    } else {
        Obj* prev = &t->entries[entry->value.ref.p->hash & t->mask];
        while (prev->next != index) {
            prev = &t->entries[prev->next];
        }
        new (freeEntry) Obj(*entry);
        prev->next = freeIndex;
        entry->value = value;
        entry->next = -1;
    }
}
