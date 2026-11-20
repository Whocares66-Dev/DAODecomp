struct LookupOwner
{
    unsigned int* table;
    int FUN_009798A0(unsigned int* key, unsigned int mask);
    int* FUN_0097A850(unsigned int* key);
};

// Checks the table, hashes the key, and returns the matching entry payload.
// FUNCTION: 0x0097A850
int* LookupOwner::FUN_0097A850(unsigned int* key)
{
    if (table != 0)
    {
        unsigned int hash = ((*key >> 6) ^ key[2] ^ *key) & table[1];
        int index = FUN_009798A0(key, hash);
        if (index >= 0)
        {
            int* result = (int*)table + index * 5 + 3;
            if (result != 0)
                return result + 3;
        }
    }
    return 0;
}
