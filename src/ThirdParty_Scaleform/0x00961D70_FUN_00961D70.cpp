// Candidate for 0x00961D70 FUN_00961D70. Check: python tools/daocheck.py <this file>
// Hash-table lookup front end: hashes the 4 key bytes (djb-style), masks with the table's mask and calls the bucket search.

struct DAOHashTable {
    int unk0;
    unsigned mask;     // +4
};

class DAOHashOwner {
public:
    DAOHashTable* table;   // +0

    int FUN_009617F0(const unsigned char* key, unsigned bucket);
    int Lookup(const unsigned char* key);
};

// FUNCTION: 0x00961D70
int DAOHashOwner::Lookup(const unsigned char* key)
{
    DAOHashTable* t = table;
    if (t == 0) {
        return -1;
    }
    unsigned i = 4;
    unsigned h = 0x1505;
    do {
        --i;
        h = h * 0x1003f + key[i];
    } while (i > 0);
    return FUN_009617F0(key, t->mask & h);
}
