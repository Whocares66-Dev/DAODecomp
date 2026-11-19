// Candidate for 0x00796A50 CreatureProperties::~CreatureProperties.

class CreatureProperty;

namespace std {
template <class T>
struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    void DeleteAllVirtual(bool freeStorage);
    int unk0;
    int unk4;
    int unk8;
    int unkC;
};
}

class CreatureProperties {
public:
    ~CreatureProperties();
    std::vector<void*> properties;
    std::vector<void*> heroicProperties;
    bool dirty;
    static int s_instanceCount;
    static ECBase::ECDynArray<CreatureProperty*> s_defaultProperties;
    static ECBase::ECDynArray<CreatureProperty*> s_partyProperties;
};

// FUNCTION: 0x00796A50
CreatureProperties::~CreatureProperties()
{
    ((ECBase::ECDynArray<CreatureProperty*>*)this)->DeleteAllVirtual(false);
    s_instanceCount = s_instanceCount - 1;
    if (s_instanceCount == 0) {
        s_defaultProperties.DeleteAllVirtual(false);
        s_partyProperties.DeleteAllVirtual(false);
    }
}
