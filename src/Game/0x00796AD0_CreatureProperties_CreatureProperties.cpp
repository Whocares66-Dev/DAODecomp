class CreatureProperty;

namespace std {
template <class T>
struct vector {
    vector(unsigned int count = 0);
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
    CreatureProperties();
    ~CreatureProperties();
    void CloneDefaultProperties();
    static void LoadDefinitions();
    std::vector<void*> properties;
    std::vector<void*> heroicProperties;
    bool dirty;
    static int s_instanceCount;
    static ECBase::ECDynArray<CreatureProperty*> s_defaultProperties;
    static ECBase::ECDynArray<CreatureProperty*> s_partyProperties;
};

// FUNCTION: 0x00796AD0
CreatureProperties::CreatureProperties()
{
    dirty = true;
    if (s_instanceCount == 0) {
        LoadDefinitions();
    }
    s_instanceCount = s_instanceCount + 1;
    CloneDefaultProperties();
}
