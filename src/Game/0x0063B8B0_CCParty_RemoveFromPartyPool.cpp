#include "CGameObject.h"  // verified class header (tools/adopt.py)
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


class CCCreatureStats {
public:
    void UnregisterAttributes();
};

class CCCreature {
public:
    int pad0[0x7c4 / 4];
    SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> stats;
    unsigned char charType;
    void DestroyTactics();
    void CreateBackpack();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;


class CCParty : public CGameObject {
public:
    int pad0[(0x1F8 - sizeof(CGameObject)) / 4];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> hero;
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
        CCCreatureStats* s = reinterpret_cast<CCCreatureStats*>(creature->stats.Get());
        s->UnregisterAttributes();
    }
    if (this->hero.Get() == id) {
        this->hero.vf54(-1);
    }
    this->vf64();
    return 1;
}

