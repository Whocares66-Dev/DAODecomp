// Candidate for 0x007C38D0 CCCombatData::~CCCombatData.

namespace ECBase {
template <class T>
class ECDynArray {
public:
    void DeleteAllVirtual(unsigned char freeStorage);
};
}

namespace std {
template <class T>
class vector {
public:
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace NameRegistry {
class Entry40 {
public:
    int pad[0x3C / 4];
    ~Entry40();
};
}

class ThreatTable {
public:
    int pad[0x10 / 4];
    ~ThreatTable();
};

class CCCombatData {
public:
    int pad0[3];
    ThreatTable threatTable;
    NameRegistry::Entry40 weaponSetRecord;
    int pad1[4];
    std::vector<void*> impactEffects;
    ~CCCombatData();
};

// FUNCTION: 0x007C38D0
CCCombatData::~CCCombatData()
{
    ((ECBase::ECDynArray<void*>*)&impactEffects)->DeleteAllVirtual(0);
}
