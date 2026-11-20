namespace OC3Ent { namespace Face { void FxFree(void*, int); } }
struct Entry { void* data; int size; int capacity; };
void FUN_00A133A0(Entry*, Entry*);
struct EntryArray {
    Entry* data; int size; int capacity;
    void FUN_00A133E0(EntryArray*);
    EntryArray* FUN_00A13A90(EntryArray*);
};
// Copies the source array and releases the previous contents.
// FUNCTION: 0x00A13A90
EntryArray* EntryArray::FUN_00A13A90(EntryArray* source) {
    EntryArray local;
    local.FUN_00A133E0(source);
    Entry* p = data; data = local.data;
    int s = size; size = local.size; (volatile int&)local.size = s;
    int c = capacity; capacity = local.capacity; local.capacity = c;
    local.data = p;
    FUN_00A133A0(local.data, local.data + local.capacity);
    OC3Ent::Face::FxFree(local.data, local.size * 12);
    return this;
}

