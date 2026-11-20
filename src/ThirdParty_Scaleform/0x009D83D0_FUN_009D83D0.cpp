struct DAOHashTable { int unk0; unsigned mask; };
class DAOHashOwner {
public:
    DAOHashTable* table;
    int FUN_009D8190(const unsigned char* key, unsigned bucket);
    int FUN_009D83D0(const unsigned char* key);
};
// FUNCTION: 0x009D83D0
int DAOHashOwner::FUN_009D83D0(const unsigned char* key)
{
    DAOHashTable* t = table;
    if (t == 0) return -1;
    unsigned i = 2;
    unsigned h = 0x1505;
    do {
        --i;
        h = h * 0x1003f + key[i];
    } while (i > 0);
    return FUN_009D8190(key, t->mask & h);
}
