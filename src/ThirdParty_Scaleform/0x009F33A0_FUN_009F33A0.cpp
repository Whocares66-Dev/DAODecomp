extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Entry { unsigned a, b, c; };
struct Key { unsigned a, b, c; };
struct IndexArray { unsigned count; int unk4; unsigned* data; };
struct Table { int unk0, unk4, unk8; Entry** chunks; };
struct Object {
    int pad0[5];
    Table entries;
    int pad24[6];
    IndexArray index;
    unsigned FUN_009F33A0(unsigned i);
};
struct TableRef { Table* data; };
int FUN_009F27A0(IndexArray*, Key*, int, TableRef);
// Finds the entry whose key is the reverse of the indexed entry's first two fields.
// FUNCTION: 0x009F33A0
unsigned Object::FUN_009F33A0(unsigned i)
{
    volatile Entry& e = entries.chunks[i >> 6][i & 63];
    unsigned b = e.b;
    unsigned a = e.a;
    _ReadWriteBarrier();
    Key key; key.a = b; key.b = a;
    TableRef table = {&entries};
    unsigned pos = FUN_009F27A0(&index, &key, (int)this, table);
    if (pos < index.count) {
        unsigned j = index.data[pos];
        Entry& found = entries.chunks[j >> 6][j & 63];
        if (found.a == b && found.b == a)
            return found.c;
    }
    return -1;
}


