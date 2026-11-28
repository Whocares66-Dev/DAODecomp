#include "CScriptEvent.h"
#include <string>
#include "AIMaster.h"
#define DAO_SMARTDATA_ATTRIBUTE_REAL // the real <string>: CItem.h's legacy
                                     // std::wstring steps aside
#include <stddef.h>
#include "CItem.h"
// CItem supplies the same 0x1c-byte string used by LocString.
// Isolate the incomplete helper declarations belonging to ItemMove.
#define CCItem ItemMoveCCItem
#define ItemLocation ItemMoveLocation
#include "ItemMove.h"
#undef ItemLocation
#undef CCItem
// These helpers have independent legacy declarations in this translation unit.
#define vector EffectVector
#include "SEffectsHolder.h"
#undef vector
class CCCreature;
class CCItem;
class Equipment;
class CCCreatureStats;
class CAppearance;
namespace SmartData
{
template <class T> class Attribute
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void Changed();
    T Get();
    int pad[3];
};
} // namespace SmartData
class CCItem
{
  public:
    int pad0;
    SmartData::Attribute<unsigned> id;
    char pad1[0x70 - 0x14];
    char effects[4];
    char pad2[0x440 - 0x74];
    CItem item;
    unsigned wearer;
    char pad4[0x5d0 - 0x4ac];
    SmartData::Attribute<bool> flag;
    void ApplyProperties(void *, void *);
};
class SlotItemLocation
{
  public:
    CCItem *ItemIn(int);
};
class Equipment
{
  public:
    char pad[0x24];
    SlotItemLocation slots;
};
class CCCreatureStats
{
  public:
    void ApplyItemStats(void *, float);
    void ReapplyPassivesForCondition();
};
class CAppearance
{
  public:
    void SetSlotFromItem(unsigned, const void *);
};
class CCObject
{
  public:
    int IsEventEnabled(unsigned);
};

class CCParty
{
  public:
    unsigned GetHero();
    char pad[0x4aa];
    bool unk4AA;
};
class CClientExoApp
{
  public:
    char pad[0x1ac];
    AIMaster *ai;
    CCParty *GetParty();
    CCCreature *GetCreatureById(unsigned);
};
extern CClientExoApp *g_clientExoApp;
extern unsigned g_inventoryFlags;
class CCCreature : public CCObject
{
  public:
    int pad0;
    SmartData::Attribute<unsigned> id;
    char pad1[0x4f8 - 0x14];
    SmartData::Attribute<bool> isInParty;
    char pad2[0x7b0 - 0x508];
    CAppearance *appearance;
    char pad3[0x7c4 - 0x7b4];
    SmartData::Attribute<CCCreatureStats *> stats;
    char pad4[0x7f0 - 0x7d4];
    int stealthMode;
    char pad5[0xbe0 - 0x7f4];
    SmartData::Attribute<Equipment *> equipment;
    char pad6[0xc58 - 0xbf0];
    int loading;
    char pad7[0xc90 - 0xc5c];
    int ghost;
    ItemMove Unequip(CCItem *);
    void RefreshWeaponStyleTrees();
    void ApplyWieldModelTrees(void *, int);
    void SetAppearance(int, int, int, int);
    void RefreshWieldedWeapons(int);
    static void ApplyHandItemStealth(void *);
    static void ApplyGhostVfxToItem(void *);
    void OnItemEquipped(CCItem *, int);
};
// FUNCTION: 0x006C16E0
void CCCreature::OnItemEquipped(CCItem *item, int slot)
{
    if (!item)
        return;
    if (item->item.IsTwoHanded())
    {
        Equipment *eq = equipment.Get();
        CCItem *other = eq->slots.ItemIn(1);
        if (other)
            Unequip(other);
    }
    if (slot == 1)
    {
        Equipment *eq = equipment.Get();
        CCItem *other = eq->slots.ItemIn(0);
        if (other && other->item.IsTwoHanded())
            Unequip(other);
    }
    item->wearer = id.Get();
    equipment.Changed();
    if (!loading)
    {
        stats.Get()->ApplyItemStats(item, 1.0f);
        item->ApplyProperties(this, item);
    }
    appearance->SetSlotFromItem(slot, item);
    RefreshWeaponStyleTrees();
    ApplyWieldModelTrees(item, 0);
    bool hand = slot == 0 || slot == 1 || slot == 2;
    union {
        int value;
        bool low;
    } arg;
    CAppearance *current = appearance;
    arg.low = hand;
    SetAppearance((int)current, 0, arg.value, 0);
    RefreshWieldedWeapons(slot);
    if (!hand)
        reinterpret_cast<SEffectsHolder *>(item->effects)->ApplyAllEffects(false);
    else
    {
        if (isInParty.Get() && stealthMode)
            ApplyHandItemStealth(item);
        if (ghost)
            ApplyGhostVfxToItem(item);
    }
    stats.Get()->ReapplyPassivesForCondition();
    if (IsEventEnabled(11) == 1 && !item->flag.Get())
    {
        bool flag = (g_inventoryFlags >> 7) & 1;
        CScriptEvent *ev = new CScriptEvent;
        ev->type = 11;
        ev->creator = id.Get();
        ev->SetObject(0, item->id.Get());
        ev->SetInteger(0, slot);
        ev->SetInteger(1, flag);
        g_clientExoApp->ai->DeliverNow(item->id.Get(), id.Get(), 10, ev);
    }
    if (g_clientExoApp->GetParty())
    {
        CClientExoApp *app = g_clientExoApp;
        CCCreature *hero = app->GetCreatureById(g_clientExoApp->GetParty()->GetHero());
        if (hero && hero->id.Get() == id.Get())
            g_clientExoApp->GetParty()->unk4AA = true;
    }
}
