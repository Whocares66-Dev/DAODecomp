struct Source { unsigned first, second; };
struct Record { int next; int count, limit; unsigned unkC; };
struct Table { unsigned unk0, mask, unk8; Record entries[1]; };
struct FUN_00938840_Class {
    Table* records;
    int FUN_00935BE0(unsigned*, unsigned);
    void FUN_00938840(Source**);
};
struct Array { FUN_00938840_Class* data; int size; void FUN_00936DD0(int); };
struct FUN_00939400_Class {
    int pad[42]; Array array;
    bool FUN_00939400(int index, unsigned key, int limit);
};
// Increments a count for a key, inserting it if absent.
// FUNCTION: 0x00939400
bool FUN_00939400_Class::FUN_00939400(int index, unsigned key, int limit) {
    if (index >= array.size) array.FUN_00936DD0(index + 1);
    FUN_00938840_Class* slot = &array.data[index];
    Table* t = slot->records;
    int* count = 0;
    if (t) {
        int n = slot->FUN_00935BE0(&key, t->mask & key);
        if (n >= 0) {
            Record* record = &t->entries[n];
            if (record) count = &record->count;
        }
    }
    if (!count) {
        Source value = {1, limit};
        Source* args[2] = {(Source*)&key, &value};
        slot->FUN_00938840(args);
        return true;
    } else {
        if (*count >= count[1]) return false;
        ++*count;
        return true;
    }
}


