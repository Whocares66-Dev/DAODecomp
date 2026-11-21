struct TableData { int unk0; unsigned mask; };
class Table {
public:
    TableData* table;
    unsigned FUN_00918C50(const unsigned* key, unsigned bucket);
    unsigned FUN_00918FC0(const unsigned* key);
};
// Hashes the four key bytes and searches the selected bucket.
// FUNCTION: 0x00918FC0
unsigned Table::FUN_00918FC0(const unsigned* key)
{
    TableData* t = table;
    if (!t) return -1;
    unsigned i = 4;
    unsigned h = 0x1505;
    do {
        --i;
        h = h * 0x1003f + ((const unsigned char*)key)[i];
    } while (i > 0);
    return FUN_00918C50(key, t->mask & h);
}
