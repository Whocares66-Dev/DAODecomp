class GMemory {
public:
    static void __stdcall Free(void*);
};

struct Handler {
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2C();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3C();
    virtual void f40(void*, int);
    virtual void f44();
    virtual void f48();
    virtual void f4C();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5C();
    virtual void f60();
    virtual void f64();
    virtual void f68();
    virtual void f6C();
    virtual void f70();
    virtual void f74();
    virtual void f78();
    virtual void f7C();
    virtual void f80(void*);
};

struct Pair {
    Handler* pointer;
    unsigned value;

    __forceinline void Clear() {
        pointer = 0;
        value = 0;
    }
};

struct Array {
    void* data;
    unsigned size;
    unsigned capacityAndFlags;

    __forceinline void Clear() {
        unsigned flags = capacityAndFlags;
        unsigned mode = flags >> 30;
        size = 0;
        bool hasCapacity = (flags & 0x3fffffff) > 0;
        bool highBit = (mode >> 1) & 1 ? true : false;
        if (mode == 0 || ((!highBit || !hasCapacity) && (mode & 1) == 0)) {
            capacityAndFlags = flags & 0xc0000000;
            if (data) GMemory::Free(data);
            data = 0;
        }
        if (data) GMemory::Free(data);
    }
};

struct Bucket {
    int next;
    unsigned key[2];
    unsigned value[4];
};

struct Table {
    unsigned count;
    unsigned mask;
    Bucket entries[1];
};

struct Entry {
    Table* table;
    Array unk4;
    Array unk10;
    Pair unk1C;
};

struct Node;
struct Link {
    Node* previous;
    Node* next;
};
struct Node : Link {
    Entry* entry;
};

struct Object;
void __fastcall FUN_009DEF50(Object*);

struct ListOwner {
    Handler* unk0;
    unsigned pad4[2];
    unsigned unkC[2];
    bool unk14;
    char pad15[0x1b];
    Link list;
};

// Releases each list entry's arrays and hash table, then cleans up the owner.
// FUNCTION: 0x00974E70
void __fastcall FUN_00974E70(ListOwner* self) {
    Node* node = self->list.next;
    if (node != &self->list) do {
        Entry* entry = node->entry;
        if (entry) {
            if (entry->unk1C.pointer)
                entry->unk1C.pointer->f40(&entry->unk1C, 3);
            entry->unk1C.Clear();
            entry->unk10.Clear();
            entry->unk4.Clear();
            if (entry->table) {
                unsigned mask = entry->table->mask;
                for (unsigned i = 0; i <= mask; ++i) {
                    Bucket& bucket = entry->table->entries[i];
                    if (bucket.next != -2)
                        bucket.next = -2;
                }
                GMemory::Free(entry->table);
                entry->table = 0;
            }
            GMemory::Free(entry);
        }
        node->entry = 0;
        node = node->next;
    } while (node != &self->list);
    FUN_009DEF50(reinterpret_cast<Object*>(&self->list + 1));
    if (self->unk0 && self->unk14) {
        self->unk0->f80(self->unkC);
        self->unk0 = 0;
    }
}
