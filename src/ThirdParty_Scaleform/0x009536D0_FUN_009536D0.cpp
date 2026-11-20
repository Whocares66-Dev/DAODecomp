struct RefThing {
    int pad0[3];
    int refCount;
    void FUN_009802B0();
};
struct Header { int pad0; int count; };
struct Entry {
    int value;
    RefThing* object;
    int pad8;
};
struct Owner {
    Header* entries;
    void FUN_009536D0();
};

namespace GMemory { void __stdcall Free(void* ptr); }

// Releases occupied entries and frees the table.
// FUNCTION: 0x009536D0
void Owner::FUN_009536D0() {
    if (entries != 0) {
        unsigned count = entries->count;
        for (unsigned i = 0; i <= count; ++i) {
            Entry* entry = (Entry*)((char*)entries + i * 12 + 8);
            if (entry->value != -2) {
                RefThing* object = entry->object;
                --object->refCount;
                if (object->refCount == 0)
                    object->FUN_009802B0();
                entry->value = -2;
            }
        }
        GMemory::Free(entries);
        entries = 0;
    }
}


