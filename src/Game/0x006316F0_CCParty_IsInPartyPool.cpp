// Candidate for 0x006316F0 CCParty::IsInPartyPool. Check: python tools/daocheck.py <this file>

class Core {
public:
    template<class T>
    bool VectorContains(T* value);
};

class Stub {
public:
    Core* GetAddress_0xC();
};

class CCParty {
public:
    int pad0[0x244 / 4];
    Stub pool;
    int IsInPartyPool(unsigned int value);
};

// FUNCTION: 0x006316F0
int CCParty::IsInPartyPool(unsigned int value)
{
    bool found = pool.GetAddress_0xC()->VectorContains<unsigned int>(&value);
    return found;
}
