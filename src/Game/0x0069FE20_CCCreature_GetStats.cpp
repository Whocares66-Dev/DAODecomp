// Candidate for 0x0069FE20 CCCreature::GetStats.

class CCCreatureStats {
public:
    int pad0[0x1b4 / 4];
    int unk1B4;
};

namespace SmartData {
template <class T>
class Attribute {
public:
    T Get();
};
}

class CCCreature {
public:
    int pad0[0x7C4 / 4];
    SmartData::Attribute<CCCreatureStats*> stats;  // 0x7C4
    CCCreatureStats* GetStats();
};

// FUNCTION: 0x0069FE20
CCCreatureStats* CCCreature::GetStats()
{
    CCCreatureStats* s = stats.Get();
    if (s->unk1B4 != 0)
    {
        return stats.Get();
    }
    return 0;
}
