// Candidate for 0x00760940 PartyFollow::LeaderPerceives.

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

namespace std {
template<class K>
struct set {
    bool Contains(const K* key);
};
}

class PartyFollow {
public:
    static bool __stdcall LeaderPerceives(void* leader, void* follower);
    float slotLength[11];
    int pad0[(0xc18 - 11 * 4) / 4];
    std::set<unsigned int> seen;
};

// FUNCTION: 0x00760940
bool __stdcall PartyFollow::LeaderPerceives(void* leader, void* follower)
{
    if (leader != 0 && follower != 0) {
        unsigned int key = ((SmartData::Attribute*)((char*)follower + 4))->Get();
        if (!((PartyFollow*)leader)->seen.Contains(&key))
            return false;
    }
    return true;
}
