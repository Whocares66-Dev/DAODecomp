// Candidate for 0x009CE260 FUN_009CE260. Check: python tools/daocheck.py <this file>

// Stand-in for the class whose table entries are 8 bytes each.
struct HashEntry {
    unsigned char key;      // +0
    unsigned char pad1[3]; // +1
    unsigned int value;     // +4
};

class HashedTable {
public:
    unsigned char pad0[0x11];      // +0
    unsigned char seedByte;        // +0x11
    unsigned short count;          // +0x12
    HashEntry* entries;            // +0x14
    unsigned int Hash() const;
};

// FUNCTION: 0x009CE260
unsigned int HashedTable::Hash() const {
    unsigned int h = seedByte;
    unsigned int n = count;
    if (n > 0) {
        HashEntry* e = entries;
        do {
            unsigned int v = e->value;
            h ^= (v >> 16) ^ e->key ^ v;
            e = e + 1;
            n = n - 1;
        } while (n != 0);
    }
    return h;
}
