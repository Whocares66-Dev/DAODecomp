extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "GUI/ForceInventoryRefreshMessage.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// Candidate for 0x0062FB40 CCParty::RemoveItemAbilityFromMembers.

class CCItem;
class Core {
public:
    int unk0;
    unsigned int* first;
    unsigned int* last;
    int unkC;
    template<class T> T* VectorAt(unsigned int index);
    __forceinline unsigned int Count() const { _ReadWriteBarrier(); if (!first) return 0; return (unsigned int)(last-first); }
};

namespace SmartData {
template<class T> class Attribute {
public:
    T Get();
    int pad[4];
};
}

class CCCreatureStats {
public:
    unsigned char HasAbilitySource(int ability, void* a2, int a3);
};

class CCCreature {
public:
    char pad0[0x7c4];
    SmartData::Attribute<CCCreatureStats*> stats;
    CCItem* FindAbilityItem(int abilityId, ECBase::ECString* tag, bool allowAny);
    void RemoveAbility(int abilityId, unsigned int sourceId, unsigned char flag);
    void AddAbility(int abilityId, CCItem* sourceObject);
};

class CClientExoApp {
public:
    char pad0[0x158];
    void* guiSystem;
    __forceinline void* GetGUISystem() { return guiSystem; }
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

namespace Messages {

void Send(void* msg, void* gui);
}

namespace GUI {

}

class CCItem {
public:
    char pad0[4];
    SmartData::Attribute<unsigned int> attr4;
    char pad1[0x660 - 4 - sizeof(SmartData::Attribute<unsigned int>)];
    SmartData::Attribute<unsigned int> attr660;
};

class CCParty {
public:
    char pad0[0x234];
    Core activePartyIds;
    void RemoveItemAbilityFromMembers(CCItem* item);
};

// FUNCTION: 0x0062FB40
void CCParty::RemoveItemAbilityFromMembers(CCItem* item)
{
    CCItem* obj = (CCItem*)item;
    if (obj != 0) {
        item = (CCItem*)obj->attr660.Get();
        if ((int)item != 0x30d40) {
            Core* ids = &this->activePartyIds;
            if (ids->first != 0) {
                int count = ((int)ids->last - (int)ids->first) >> 2;
                if (count != 0) {
                    CClientExoApp* app = g_clientExoApp;
                    CCCreature* c0 = app->GetCreatureById(*ids->VectorAt<unsigned int>(0));
                    unsigned int a3 = obj->attr4.Get();
                    CCCreatureStats* st = c0->stats.Get();
                    void* tag = (char*)obj + 0xb8;
                    if (st->HasAbilitySource((int)item, tag, a3)) {
                        CCItem* found = c0->FindAbilityItem((int)item, (ECBase::ECString*)tag, true);
                        if (found != 0) {
                            for (unsigned int i = 0;
                                 i < ids->Count();
                                 ++i) {
                                CClientExoApp* app = g_clientExoApp;
                                CCCreature* c = app->GetCreatureById(*ids->VectorAt<unsigned int>(i));
                                if (c != 0) {
                                    c->AddAbility((int)item, found);
                                }
                            }
                        } else {
                            bool other = c0->FindAbilityItem((int)item, (ECBase::ECString*)tag, false) != 0;
                            for (unsigned int i = 0;
                                 i < ids->Count();
                                 ++i) {
                                CClientExoApp* app = g_clientExoApp;
                                CCCreature* c = app->GetCreatureById(*ids->VectorAt<unsigned int>(i));
                                if (c != 0) {
                                    c->RemoveAbility((int)item, (unsigned int)tag, other);
                                }
                            }
                            Messages::Send(&GUI::ForceInventoryRefreshMessage(), g_clientExoApp->GetGUISystem());

                        }
                    }
                }
            }
        }
    }
}
