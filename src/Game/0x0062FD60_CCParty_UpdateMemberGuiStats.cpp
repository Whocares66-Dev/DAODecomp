extern "C" void __cdecl _invalid_parameter_noinfo();
#include "DirtyFlaggable.h"
#include "ItemPossessor.h"

namespace SmartData {
template<class T> class Attribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void NotifyObservers();
    T Get();
    int pad[3];
};
}

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    int unk3;
    unsigned int size();
    __forceinline unsigned int Count() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    __forceinline T& operator[](unsigned int i) {
        if (!(i < Count())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned int i) {
        if (i < this->Count())
            return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

namespace SmartData {
template<> class Attribute<ECBase::ECDynArray<unsigned int> > {
public:
    int pad[7];
    ECBase::ECDynArray<unsigned int>& Get();
};
}

class CScriptEvent;

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, unsigned int caller, unsigned int target, int eventType, CScriptEvent* event);
};

class CDataArrays {
public:
    int pad0[8];
    void SetInteger(unsigned int index, int value);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int type;
    unsigned int creator;
    int pad1[(0x50 - 0x28) / 4];
};

class ListItemLocation : public ItemLocation {
public:
    int pad[(0x48 - sizeof(ItemLocation)) / 4];
};

class Backpack : public ListItemLocation, public DirtyFlaggable {};
class PlotItems : public ListItemLocation, public DirtyFlaggable {};

namespace SmartData {
class SmartObject {
public:
    virtual ~SmartObject();
    int pad[(0x58 - 4) / 4];
};
}

class Money : public SmartData::SmartObject, public DirtyFlaggable {
public:
    int pad60[(0x90 - 0x60) / 4];
    SmartData::Attribute<int> total;
};

class Inventory : public ItemLocation {
public:
    unsigned int ownerId;
    SmartData::Attribute<Backpack*> backpack;
    SmartData::Attribute<PlotItems*> plotItems;
    SmartData::Attribute<Money*> money;
};

class CCCreatureStats {
public:
    void RefreshCreatureAttributes();
    void UpdateQuickbarUsable();
    void RefreshQueuedAbilities();
};

class CCCreature {
public:
    int pad0[0x7c4 / 4];
    SmartData::Attribute<CCCreatureStats*> stats;
    int pad1[(0xbf0 - 0x7d4) / 4];
    SmartData::Attribute<Inventory*> inventory;
    void RefreshCommandDisplayStrings();
    void RefreshPoolMemberState();
    CCCreatureStats* GetStats();
};

class CCModule {
public:
    int pad0;
    SmartData::Attribute<unsigned int> objectId;
};

class CClientExoApp {
public:
    int pad0[0x1ac / 4];
    AIMaster* aiMaster;
    CCModule* GetModule();
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;


class CCParty {
public:
    int pad0[0x234 / 4];
    ECBase::ECDynArray<unsigned int> activePartyIds;
    SmartData::Attribute<ECBase::ECDynArray<unsigned int> > poolMembers;
    int pad1[(0x2e0 - 0x260) / 4];
    SmartData::Attribute<bool> inCamp;
    void UpdateMemberGuiStats();
};

// FUNCTION: 0x0062FD60
void CCParty::UpdateMemberGuiStats()
{
    ECBase::ECDynArray<unsigned int>* ids;
    if (inCamp.Get())
        ids = &poolMembers.Get();
    else
        ids = &activePartyIds;
    bool sentMoneyUpdate = false;
    unsigned int i = 0;
    if (ids->size() > 0) {
        do {
            CCCreature* c = g_clientExoApp->GetCreatureById((*ids)[i]);
            if (c != 0) {
                c->stats.Get()->RefreshCreatureAttributes();
                c->stats.Get()->UpdateQuickbarUsable();
                c->RefreshPoolMemberState();
                Inventory* inv = c->inventory.Get();
                if (inv->backpack.Get()->dirty) {
                    inv->backpack.NotifyObservers();
                    DirtyFlaggable* flags = (DirtyFlaggable*)((char*)inv->backpack.Get() + 0x48);
                    flags->dirty = false;
                }
                if (inv->plotItems.Get()->dirty) {
                    inv->plotItems.NotifyObservers();
                    DirtyFlaggable* flags = (DirtyFlaggable*)((char*)inv->plotItems.Get() + 0x48);
                    flags->dirty = false;
                }
                if (inv->money.Get()->dirty) {
                    inv->money.NotifyObservers();
                    DirtyFlaggable* flags = (DirtyFlaggable*)((char*)inv->money.Get() + 0x58);
                    flags->dirty = false;
                    if (!sentMoneyUpdate && g_clientExoApp != 0 && g_clientExoApp->GetModule() != 0) {
                        AIMaster* ai = g_clientExoApp->aiMaster;
                        if (ai != 0) {
                            CCModule* mod = g_clientExoApp->GetModule();
                            unsigned int moduleId = mod->objectId.Get();
                            CScriptEvent* ev = new CScriptEvent();
                            ev->type = 0x63;
                            ev->creator = moduleId;
                            int total = inv->money.Get()->total.Get();
                            ev->SetInteger(0, total);
                            ai->AddEventDeltaTime(0, 0, moduleId, moduleId, 10, ev);
                        }
                        sentMoneyUpdate = true;
                    }
                }
                c->RefreshCommandDisplayStrings();
                if (c->GetStats() != 0) {
                    c->GetStats()->RefreshQueuedAbilities();
                }
            }
            ++i;
        } while (i < (unsigned int)ids->size());
    }
}
