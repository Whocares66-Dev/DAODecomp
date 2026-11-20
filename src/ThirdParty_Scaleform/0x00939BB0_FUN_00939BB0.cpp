#include <intrin.h>

struct GASStringNode {
    unsigned unk0[4];
    unsigned hash;
};

struct GASString {
    GASStringNode* node;
};

struct GASValue {
    unsigned unk0[4];
    void FUN_00983480(const GASValue&);
};

struct Bucket {
    int next;
    GASString key;
    GASValue value;
};

struct Table {
    unsigned count;
    unsigned mask;
    Bucket entries[1];
};

struct Iterator {
    Table** table;
    unsigned index;
};

struct Pair {
    const GASString& key;
    const GASValue& value;
    __forceinline Pair(const GASString& k, const GASValue& v) : key(k), value(v) {}
};

__forceinline bool present(Table** table) {
    if (!table || !*table)
        return false;
    _ReadWriteBarrier();
    return true;
}

struct ScaleformObject {
    Iterator* FUN_00938E40(Iterator*, const GASString&, int);
    void FUN_009388A0(const Pair&, unsigned);
    void FUN_00939BB0(const GASString&, const GASValue&, int);
};

// Updates the value for a string key or inserts the pair using the string's stored hash.
// FUNCTION: 0x00939BB0
void ScaleformObject::FUN_00939BB0(const GASString& key, const GASValue& value, int flag) {
    {
        Iterator it;
        FUN_00938E40(&it, key, flag);
        Table** table = it.table;
        if (present(table) && it.index <= (*table)->mask) {
            (*table)->entries[it.index].value.FUN_00983480(value);
            return;
        }
    }
    unsigned hash = key.node->hash;
    FUN_009388A0(Pair(key, value), hash);
}
