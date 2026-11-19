// Variant 2: Core is a class; VectorContains<T> is its member function template (__thiscall, ecx = Core*).

class Core {
public:
    template <class T>
    bool VectorContains(T *value);
};

class CCParty {
public:
    int pad0[0x260 / 4];
    Core nonPartyFollowerIds;
    int IsNonPartyFollower(unsigned int id);
};

// FUNCTION: 0x00631870
int CCParty::IsNonPartyFollower(unsigned int id)
{
    return this->nonPartyFollowerIds.VectorContains<unsigned int>(&id);
}
