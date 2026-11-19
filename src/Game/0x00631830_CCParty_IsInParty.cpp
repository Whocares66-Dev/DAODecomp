// Candidate for 0x00631830 CCParty::IsInParty. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Core {
public:
    template<class T> bool VectorContains(T* value);
};

class CCParty {
public:
    int pad0[0x234 / 4];
    Core members;
    int IsInParty(unsigned int id);
};

// FUNCTION: 0x00631830
int CCParty::IsInParty(unsigned int id)
{
    return members.VectorContains<unsigned int>(&id);
}
