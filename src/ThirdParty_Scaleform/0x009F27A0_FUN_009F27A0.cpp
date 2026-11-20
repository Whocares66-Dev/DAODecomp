// Binary search (lower bound) over an index array into a chunked table of 12-byte entries, keyed by (a, b).
struct Entry { unsigned a; unsigned b; unsigned c; };
struct Table { int unk0; int unk4; int unk8; Entry** chunks; };
struct IndexArray { int count; int unk4; unsigned* data; };
struct Key { unsigned a; unsigned b; };

static __forceinline bool KeyLess(const Entry& e, const Key& k)
{
    if (e.a != k.a)
        return e.a < k.a;
    return e.b < k.b;
}

// FUNCTION: 0x009F27A0
int FUN_009F27A0(IndexArray* idx, Key* key, int unused, Table* table)
{
    int lo = 0;
    int n = idx->count;
    while (n > 0) {
        int half = n >> 1;
        unsigned i = idx->data[lo + half];
        if (KeyLess(table->chunks[i >> 6][i & 0x3f], *key)) {
            lo = lo + half + 1;
            n = n - half - 1;
        } else {
            n = half;
        }
    }
    return lo;
}
