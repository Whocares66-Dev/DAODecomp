// Candidate for 0x00631850 CCParty::IndexOfActiveMember. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Core {
public:
    int VectorIndexOf(unsigned int* value);
};

class CCParty {
public:
    int pad0[0x234 / 4];
    Core activeMembers;
    int IndexOfActiveMember(unsigned int value);
};

// FUNCTION: 0x00631850
int CCParty::IndexOfActiveMember(unsigned int value)
{
    return activeMembers.VectorIndexOf(&value);
}
