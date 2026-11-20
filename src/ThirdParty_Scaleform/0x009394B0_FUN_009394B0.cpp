#include <intrin.h>

struct GASStringNode {
    unsigned unk0[4];
    unsigned hash;
};

struct GASString {
    GASStringNode* node;
};

struct GASValue {
    unsigned unk0[3];
    void FUN_00980E50(const GASValue&);
};

struct Bucket {
    int next;
    GASString key;
    GASValue value;
};

struct Buckets {
    unsigned count;
    unsigned mask;
    Bucket entries[1];
};

struct Table;
struct FindResult {
    Table* table;
    unsigned index;
};

struct Pair {
    const GASString& key;
    const GASValue& value;
    __forceinline Pair(const GASString& k, const GASValue& v) : key(k), value(v) {}
};

struct Table {
    Buckets* buckets;
    FindResult FUN_00938EC0(const GASString& key, bool flag);
    void FUN_009372E0(const Pair&, unsigned hash);
    void FUN_009394B0(const GASString& key, const GASValue& value, bool flag);
};

__forceinline bool present(Table* table) {
    if (!table || !table->buckets)
        return false;
    _ReadWriteBarrier();
    return true;
}

// Assigns an existing entry's value or inserts the key and value using the string node's hash.
// FUNCTION: 0x009394B0
void Table::FUN_009394B0(const GASString& key, const GASValue& value, bool flag) {
    {
        FindResult it = FUN_00938EC0(key, flag);
        Table* table = it.table;
        if (present(table) && it.index <= table->buckets->mask) {
            table->buckets->entries[it.index].value.FUN_00980E50(value);
            return;
        }
    }
    unsigned hash = key.node->hash;
    FUN_009372E0(Pair(key, value), hash);
}
