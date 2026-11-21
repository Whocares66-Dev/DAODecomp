#include "CGameObject.h"

class CCCreatureStats;
class CCCreature;
class CCObject;
class Inventory;
typedef SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> CreatureStatsAttribute;

class Stub {
public:
    void* GetAddress_0xC();
    unsigned char GetByte_0xC();
};

class Core {
public:
    template<class T> bool VectorContains(T* value);
};

class LocString {
public:
    void* GetText();
    int pad[8];
};

namespace ECBase { class ECString {
public:
    bool operator==(const wchar_t* text);
    int pad[0x1c / 4];
}; }

class CCCreatureStats {
public:
    unsigned int GetAutoLevelUp();
    void GuiAbilitiesAddIfNotOwner(unsigned int arg, CCCreature* creature);
    void EnsureCreatureAbilities();
    void ForScript_SetAutoLevelUp(int value);
};

namespace std {
template<class T> class vector { public: void push_back(const T& value); };
class wstring {
public:
    void operator=(void* s);
    int pad[7];
};
}

struct InsertResult { unsigned int iterator; bool inserted; };
namespace stdext { template<class K, class V> class hash_map { public: InsertResult insert(const void* value); }; }
namespace ECBase { template<class K, class V> class ECHashMap {
public:
    stdext::hash_map<K,V> map;
    int pad[0x34 / 4];
    void* Find(void* key);
}; }

struct FollowerInfo;
class CCCreature {
public:
    int pad0[0xb8 / 4];
    ECBase::ECString name;
    LocString locName;
    int pad1[(0x7c4 - 0xd4 - 0x20) / 4];
    CreatureStatsAttribute stats;
    unsigned char charType;
    int pad2[0x10];
    void EnsurePartyTactics();
    void JoinPartyInventory(Inventory* partyInventory);
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

struct FollowerFlags { unsigned char a, b, c, d; };
struct FollowerInfo { int state; int zero; FollowerFlags flags;
    FollowerInfo() : zero(0) { flags.a=0; flags.b=1; }
};
struct FollowerPair { unsigned int key; FollowerInfo info;
    FollowerPair(const unsigned int& k, const FollowerInfo& i) : key(k), info(i) {}
};

class CCParty : public CGameObject {
public:
    int pad0[(0x84 - sizeof(CGameObject)) / 4];
    int autoLevelDefault;
    int pad1[(0x20c - 0x88) / 4];
    Inventory* inventory;
    int pad2[(0x244 - 0x210) / 4];
    int poolMembers[7];
    int pad3[(0x2a8 - 0x260) / 4];
    ECBase::ECHashMap<unsigned int, FollowerInfo> followerStates;
    int pad4[(0x48c - 0x2e0) / 4];
    std::wstring dogName;

    int AddToPool(unsigned int id, int state);
    unsigned int GetHero();
    void SetHero(CCCreature* creature);
};

// FUNCTION: 0x0063A020
int CCParty::AddToPool(unsigned int id, int state)
{
    Stub* pool = (Stub*)&this->poolMembers;
    bool contained = ((Core*)pool->GetAddress_0xC())->VectorContains(&id);
    if (!contained) {
        unsigned int creatureId = id;
        CCCreature* creature = (CCCreature*)g_clientExoApp->GetCreatureById(creatureId);
        if (creature == 0) {
            if (creatureId != 0xffffffff)
                g_clientExoApp->GetObjectById(creatureId);
            return false;
        }
        ((std::vector<unsigned int>*)pool->GetAddress_0xC())->push_back(id);
        CreatureStatsAttribute* st = &creature->stats;
        if (((CCCreatureStats*)st->Get())->GetAutoLevelUp() != 2) {
            unsigned char b = ((Stub*)&this->autoLevelDefault)->GetByte_0xC();
            ((CCCreatureStats*)st->Get())->ForScript_SetAutoLevelUp(b);
        }
        FollowerInfo info;
        info.state = state;
        FollowerPair pair(creatureId, info);
        this->followerStates.map.insert(&pair);
        creature->EnsurePartyTactics();
        creature->JoinPartyInventory(this->inventory);
        ((CCCreatureStats*)st->Get())->EnsureCreatureAbilities();
        unsigned int heroId = this->GetHero();
        CCCreature* hc = (CCCreature*)g_clientExoApp->GetCreatureById(heroId);
        if (hc != 0) {
            ((CCCreatureStats*)hc->stats.Get())->GuiAbilitiesAddIfNotOwner(4, creature);
        }
        if (creature->charType == 1) {
            this->SetHero(creature);
        } else {
            if (creature->name.operator==(L"gen00fl_dog")) {
                void* txt = ((LocString*)((Stub*)&creature->locName)->GetAddress_0xC())->GetText();
                this->dogName.operator=(txt);
            }
        }
    } else {
        *(int*)this->followerStates.Find(&id) = state;
    }
    this->vf64();
    return true;
}

