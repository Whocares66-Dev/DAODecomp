// Candidate for 0x006C19F0 CCCreature::OnItemUnequipped.

class CCCreature;
class CCItem;
class CCCreatureStats;
class CAppearance;
class CDataArrays;
class CCParty;
class CClientExoApp;
class AIMaster;
class Equipment;




namespace SmartData {
template<class T> class Attribute {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void NotifyObservers();
    T Get();
    int pad0[3];
};
}

class SEffectsHolder {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void RemoveAllEffects();
};

class CDataArrays {
public:
    int pad0[8];
    void SetObject(int index, unsigned int obj);
    void SetInteger(int index, int value);
};

class CScriptEvent : public CDataArrays {
public:
    int type;
    unsigned int creator;
    int pad28[(0x50 - 0x28) / 4];
    CScriptEvent();
};

class CCItem {
public:
    int pad0;
    SmartData::Attribute<unsigned int> id;   // 0x04
    int pad1[(0x70 - 0x14) / 4];
    SEffectsHolder effects;                   // 0x70
    int pad2[(0x4a8 - 0x74) / 4];
    unsigned int wearer;                        // 0x4a8
    int pad3[(0x5d0 - 0x4ac) / 4];
    SmartData::Attribute<bool> unk5D0;                      // 0x5d0
    void RemoveCreatedEffects(CCCreature* wearer, unsigned int creatorId);
};

class CCCreatureStats {
public:
    void ApplyItemStats(CCItem* item, float scale);
    void ReapplyPassivesForCondition();
};

class CAppearance {
public:
    void ClearInventorySlot(int invSlot, CCItem* item);
};

class CCParty {
public:
    unsigned int GetHero();
    int pad0[0x4a8 / 4];
    unsigned short unk4A8;
    unsigned char heroEquipmentChanged;  // 0x4aa
};

class AIMaster {
public:
    void DeliverNow(unsigned int a, unsigned int b, int c, CScriptEvent* ev);
};

class CClientExoApp {
public:
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
    int pad0[0x1ac / 4];
    AIMaster* aiMaster;                  // 0x1ac
};

extern CClientExoApp* g_clientExoApp;

class CCObject {
public:
    int IsEventEnabled(unsigned int key);
};

class CCCreature : public CCObject {
public:
    int pad0;
    SmartData::Attribute<unsigned int> id;     // 0x04
    int pad1[(0x7b0 - 0x14) / 4];
    CAppearance* appearance;             // 0x7b0
    int pad2[(0x7c4 - 0x7b4) / 4];
    SmartData::Attribute<CCCreatureStats*> stats;   // 0x7c4
    int pad3[(0xbe0 - 0x7d4) / 4];
    SmartData::Attribute<Equipment*> equipment;     // 0xbe0

    bool HasLootableBodyBag();
    void RefreshWeaponStyleTrees();
    void ApplyWieldModelTrees(CCItem* item, int kind);
    void RefreshWieldedWeapons(int slot);
    bool SetAppearance(CAppearance* current, bool async, bool hand, bool force);
    __forceinline CAppearance* GetAppearance() const { return appearance; }
    void OnItemUnequipped(CCItem* item, int slot);
};

// FUNCTION: 0x006C19F0
void CCCreature::OnItemUnequipped(CCItem* item, int slot)
{
    if (item != 0)
    {
        item->wearer = 0xffffffff;
        equipment.NotifyObservers();
        item->RemoveCreatedEffects(this, 0xffffffff);
        stats.Get()->ApplyItemStats(item, -1.0f);
        item->effects.RemoveAllEffects();
        if (!HasLootableBodyBag())
        {
            appearance->ClearInventorySlot(slot, item);
            RefreshWeaponStyleTrees();
            ApplyWieldModelTrees(item, 2);
            SetAppearance(GetAppearance(), false, slot == 0 || slot == 1 || slot == 2, false);
            RefreshWieldedWeapons(slot);
        }
        stats.Get()->ReapplyPassivesForCondition();
        if (IsEventEnabled(0xc) == 1)
        {
            if (!item->unk5D0.Get())
            {
                CScriptEvent* ev = new CScriptEvent();
                ev->type = 0xc;
                ev->creator = id.Get();
                ev->SetObject(0, item->id.Get());
                ev->SetInteger(0, slot);
                g_clientExoApp->aiMaster->DeliverNow(item->id.Get(), id.Get(), 10, ev);
            }
        }
        if (g_clientExoApp->GetParty() != 0)
        {
            CClientExoApp* app = g_clientExoApp;
            unsigned int hero = g_clientExoApp->GetParty()->GetHero();
            CCCreature* creature = app->GetCreatureById(hero);
            if (creature != 0)
            {
                unsigned int heroId = creature->id.Get();
                unsigned int ownId = id.Get();
                if (heroId == ownId)
                {
                    g_clientExoApp->GetParty()->heroEquipmentChanged = 1;
                }
            }
        }
    }
}
