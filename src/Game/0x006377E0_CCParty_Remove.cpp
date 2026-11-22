#include <windows.h>
#include "SmartData/IAttribute.h"

class CCParty;
class CCCreature;
class CCCreatureStats;

struct Core {
    virtual ~Core();
    template<class T> bool VectorContains(T* value);
    template<class T> void VectorRemoveValue(T value);
    void* VectorAt(unsigned int index);
};

namespace ECBase {
template<class T> class ECDynArray : public Core {
public:
    T* first;
    T* last;
    T* end;
    __forceinline unsigned int Count() { return first == 0 ? 0 : last-first; }
};
}

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
    int GetControlledCreatureId();
};

extern CClientExoApp* g_clientExoApp;

namespace SmartData {
template<class T> class Attribute : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    T Get();
    virtual void Set(T value);
    int pad[3];
};
template<> class Attribute<ECBase::ECDynArray<CCCreature*> > : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    Core* GetAddress_0xC();
    int pad[6];
};
}

class CCCreatureStats {
public:
    void GuiAbilitiesRemoveIfOwner(int arg, CCCreature* creature);
};

class CCObject {
public:
    virtual ~CCObject();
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
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void UpdateAILevel();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void UpdatePlotMarker();
    void SetUnavailableLevels(unsigned int mask);
};

class CCCreature : public CCObject {
public:
    void UpdatePartyAreaSlot();
    bool ReleasePortrait();
    void RemoveFloaty();
    int pad0[(0x240 - 4) / 4];
    int unk240;
    int pad1[(0x7c4 - 0x244) / 4];
    SmartData::Attribute<CCCreatureStats*> stats;
    int pad2[(0xb70 - 0x7d4) / 4];
    SmartData::Attribute<bool> userSelected;
    int pad3[(0xbdc - 0xb80) / 4];
    unsigned int unkBDC;
};

class Alert;
class Notifications {
public:
    void SetLevelUp(unsigned int id, Alert* arg);
    int pad[0xe4 / 4];
};

class CCParty {
public:
    virtual ~CCParty();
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
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();

    int Remove(unsigned int id, int force);
    bool IsInCamp();
    void RebuildSelectedCreatures();
    void UpdateSurvival();
    unsigned char SetSelection(unsigned int id, unsigned char click, int arg);

    int pad0[(0x194 - 4) / 4];
    SmartData::Attribute<ECBase::ECDynArray<CCCreature*> > selectedCreatures;
    int pad1[(0x234 - 0x1b0) / 4];
    ECBase::ECDynArray<unsigned int> activePartyIds;
    int pad2[(0x330 - 0x244) / 4];
    Notifications notifications;
};

// FUNCTION: 0x006377E0
int CCParty::Remove(unsigned int id, int force)
{
    ECBase::ECDynArray<unsigned int>* ids = &this->activePartyIds;
    if (!ids->VectorContains(&id)) {
        return 1;
    }
    if (force == 0) {
        if (ids->Count() <= 1) {
            return 0;
        }
    }
    ids->VectorRemoveValue<void*>(&id);
    unsigned int id00 = *(volatile unsigned int*)&id;
    notifications.SetLevelUp(id00, 0);

    unsigned int controlled;
    if (g_clientExoApp == 0) {
        controlled = 0xffffffff;
    } else {
        controlled = g_clientExoApp->GetControlledCreatureId();
    }
    if (id00 == controlled) {
        if (ids->Count() != 0) {
            SetSelection(*(unsigned int*)ids->VectorAt(0), 0, 1);
        } else {
            SetSelection(0xffffffff, 0, 1);
        }
    }

    CCCreature* creature = (CCCreature*)g_clientExoApp->GetCreatureById(id00);
    id = (unsigned int)creature;
    if (creature != 0) {
        creature->unkBDC = 0xffffffff;
        if (ids->Count() != 0) {
            CClientExoApp* app = g_clientExoApp;
            CCCreature* other = (CCCreature*)app->GetCreatureById(*(unsigned int*)ids->VectorAt(0));
            if (other != 0) {
                ((CCCreatureStats*)other->stats.Get())->GuiAbilitiesRemoveIfOwner(4, creature);
            }
        }
        creature->UpdateAILevel();
        creature->userSelected.Set(false);
        creature->SetUnavailableLevels(0);
        creature->unk240 = 1;
        creature->UpdatePartyAreaSlot();
        if (!IsInCamp()) {
            creature->ReleasePortrait();
        }
        creature->RemoveFloaty();
        creature->UpdatePlotMarker();
    }
    RebuildSelectedCreatures();

    if (selectedCreatures.GetAddress_0xC()->VectorContains(&id)) {
        selectedCreatures.GetAddress_0xC()->VectorRemoveValue<void*>(&id);
        selectedCreatures.NotifyObservers();
    }
    UpdateSurvival();
    vf64();
    return 1;
}

