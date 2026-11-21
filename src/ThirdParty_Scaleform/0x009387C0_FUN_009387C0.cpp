struct Pair { unsigned* key; unsigned* value; };
struct Table { unsigned unk0; unsigned mask; };
struct HashContainer {
    Table* table;
    int FUN_00936560(Pair*, unsigned);
    void FUN_00937030(Pair*, unsigned);
    void FUN_009387C0(Pair*);
};
// Hashes a four-byte key and updates or inserts its associated value.
// FUNCTION: 0x009387C0
void HashContainer::FUN_009387C0(Pair* pair)
{
    unsigned i = 4;
    unsigned* key = pair->key;
    unsigned hash = 0x1505;
    do { hash = hash * 0x1003f + ((unsigned char*)key)[--i]; } while (i > 0);
    Table* t = table;
    if (t) {
        int index = FUN_00936560(pair, t->mask & hash);
        if (index >= 0) {
            unsigned* entry = (unsigned*)t + index * 3 + 3;
            entry[0] = *key;
            entry[1] = *pair->value;
            return;
        }
    }
    FUN_00937030(pair, hash);
}
