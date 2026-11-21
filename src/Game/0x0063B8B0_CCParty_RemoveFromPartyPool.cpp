class CCCreatureStats;
class CCCreature;

class Core {
public:
    int unk0;
    int begin;
    int end;
    __forceinline unsigned int size() const { return begin == 0 ? 0 : (unsigned int)((end - begin) >> 2); }
    template<class T> bool VectorContains(T* value);
    template<class T> void VectorRemoveValue(T value);
};

class Stub {
public:
    int pad[7];
    Core* GetAddress_0xC();
};

namespace stdext {
template<class K, class V> class hash_map {
public:
    int pad[0x38 / 4];
    unsigned int erase(unsigned int* key);
};
}

namespace SmartData {
template<class T> class Attribute {
public:
    virtual ~Attribute();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(int v);
    int pad[3];
    T Get();
};
}

class CCCreatureStats {
public:
    void UnregisterAttributes();
};

class CCCreature {
public:
    int pad0[0x7c4 / 4];
    SmartData::Attribute<CCCreatureStats*> stats;
    unsigned char charType;
    void DestroyTactics();
    void CreateBackpack();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CGameObject {
public:
    virtual ~CGameObject();
    virtual void SetId(unsigned int id);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
};

class CCParty : public CGameObject {
public:
    int pad0[(0x1F8 - 4) / 4];
    SmartData::Attribute<unsigned int> hero;
    int pad1[(0x244 - 0x208) / 4];
    Stub poolMembers;
    int pad2[(0x2A8 - 0x260) / 4];
    stdext::hash_map<unsigned int, int> followerStates;
    int RemoveFromPartyPool(unsigned int id, bool force);
};

// FUNCTION: 0x0063B8B0
int CCParty::RemoveFromPartyPool(unsigned int id, bool force)
{
    Core* pool = this->poolMembers.GetAddress_0xC();
    if (!pool->VectorContains(&id)) {
        return 0;
    }
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    if (!force) {
        if (pool->size() <= 1) {
            return 0;
        }
        if (creature != 0 && creature->charType == 1) {
            return 0;
        }
    }
    this->poolMembers.GetAddress_0xC()->VectorRemoveValue<void*>(&id);
    this->followerStates.erase(&id);
    if (creature != 0) {
        creature->DestroyTactics();
        creature->CreateBackpack();
        CCCreatureStats* s = creature->stats.Get();
        s->UnregisterAttributes();
    }
    if (this->hero.Get() == id) {
        this->hero.vf54(-1);
    }
    this->vf64();
    return 1;
}

