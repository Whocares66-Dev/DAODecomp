struct DAOHashNode {
    unsigned next;
    struct Key {
        short first;
        short second;
    } key;
    unsigned unk8;

    __forceinline unsigned MaskedHash(unsigned mask) const
    {
        unsigned count = sizeof(key);
        unsigned hash = 0x1505;
        const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&key);
        do {
            hash *= 0x1003f;
            --count;
            hash += bytes[count];
        } while (count > 0);
        return hash & mask;
    }
};

struct DAOHashTable {
    int unk0;
    unsigned mask;
    DAOHashNode nodes[1];
};

class DAOHashOwner {
public:
    DAOHashTable* table;
    unsigned FUN_009617F0(const DAOHashNode::Key& key, unsigned bucket);
};

// Searches the bucket chain for the index of a matching pair of 16-bit keys.
// FUNCTION: 0x009617F0
unsigned DAOHashOwner::FUN_009617F0(const DAOHashNode::Key& key, unsigned bucket)
{
    const DAOHashTable* t = table;
    unsigned result = bucket;
    const DAOHashNode* node = &t->nodes[bucket];
    const unsigned mask = t->mask;
    if (node->next != static_cast<unsigned>(-2) && node->MaskedHash(mask) == bucket) {
        for (;;) {
            if (node->MaskedHash(mask) == bucket &&
                node->key.first == key.first && node->key.second == key.second)
                return result;
            result = node->next;
            if (result == 0xffffffff)
                break;
            node = &t->nodes[result];
        }
    }
    return 0xffffffff;
}
