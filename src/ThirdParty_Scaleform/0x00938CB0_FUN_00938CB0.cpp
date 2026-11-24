struct Entry { unsigned next; int hash, count, unkC; };
struct Table { unsigned unk0, mask; Entry entries[1]; };
struct Bucket {
    Table* table;
    int FUN_00935BE0(unsigned*, unsigned);
    void FUN_009364A0(unsigned*);
};
static struct {
    char pad0[0xa8];
    Bucket* buckets;
    // Decrements the reference count for a matching hash and removes it when it reaches zero.
    // FUNCTION: 0x00938CB0
    __declspec(noinline) void FUN_00938CB0(int index, unsigned key) {
        Bucket* bucket = &buckets[index];
        Table* table = bucket->table;
        if (table) {
            int found = bucket->FUN_00935BE0(&key, table->mask & key);
            if (found >= 0) {
                Entry* entry = (Entry*)((char*)table + 12 + found * 16);
                if (entry) {
                    int* count = &entry->hash;
                    if (count && --*count == 0)
                        buckets[index].FUN_009364A0(&key);
                }
            }
        }
    }
} object;


void use(int i, unsigned k) { object.FUN_00938CB0(i, k); }


