struct IndexCollection {
    int unk0;
    int count;
};

struct IndexRef {
    IndexCollection* collection;
    int index;
};

// Checks whether this index is outside its collection.
// FUNCTION: 0x00986060
int __fastcall FUN_00986060(IndexRef* ref) {
    if (ref->index < 0 || (unsigned)ref->index >= (unsigned)ref->collection->count)
        return 1;
    return 0;
}
