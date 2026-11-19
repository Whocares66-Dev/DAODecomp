// Candidate for 0x006B8D20 CCCreature::ForScript_ClearPerceptionList.

namespace std {
template<class K>
struct set {
    void clear();
};
template<class T>
struct vector {
    void FUN_005198D0(int);
};
}

class CCCreature {
public:
    int pad0[0xC18 / 4];                 // 0x000 - 0xC17
    std::set<unsigned int> perceivedIds; // 0xC18 (stand-in)
    char pad1[0xC28 - 0xC18 - sizeof(std::set<unsigned int>)];
    std::vector<unsigned int> pendingHostilityChanged; // 0xC28
    void ForScript_ClearPerceptionList();
};

// FUNCTION: 0x006B8D20
void CCCreature::ForScript_ClearPerceptionList()
{
    perceivedIds.clear();
    pendingHostilityChanged.FUN_005198D0(0);
}
