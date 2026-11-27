#include "CCItem.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CClientExoApp.h"
#include "CAppearance.h"
#include "Equipment.h"

extern CClientExoApp* g_clientExoApp;

template<> void std::vector<unsigned int>::resize(size_type count, unsigned int value);

static __forceinline void GetWearer(unsigned int id, CCCreature*& out)
{
    out = g_clientExoApp->GetCreatureById(id);
}

// FUNCTION: 0x00756540
void CCItem::SetMaterialType(int type)
{
    ECBase::ECDynArray<unsigned int>* runes = runeSlots.GetValueAddress();
    unsigned int oldCount = runes->InlineSize();
    CCCreature* wearer;
    GetWearer(wearerId, wearer);
    if (wearer)
        wearer->stats.Get()->ApplyItemStats(this, -1.0f);
    materialType.Set(type);
    if (wearer) {
        wearer->stats.Get()->ApplyItemStats(this, 1.0f);
        CAppearance* appearance = wearer->appearance;
        if (appearance) {
            Equipment* equipment = wearer->equipment.Get();
            unsigned char slot = CAppearance::SlotOfInventorySlot(equipment->slots.GetSlotOfItem(this));
            if (slot < 7) {
                appearance->SetSlotMaterialType(slot, materialType.Get());
                wearer->SetAppearance(appearance, false, false, false);
                wearer->RecheckWeaponsDrawn(true, true);
            }
        }
    }
    unsigned int newCount = GetRuneSlotCount();
    if (oldCount != newCount) {
        if (oldCount > newCount) {
            for (unsigned int i = newCount; i < oldCount; ++i) {
                unsigned int id = (*runes)[i];
                if (id != ~0u) {
                    CCItem* rune = g_clientExoApp->GetItemById(id);
                    if (rune)
                        delete rune;
                }
            }
        }
        runeSlots.GetValueAddress()->resize(newCount, ~0u);
        runeSlots.NotifyObservers();
    }
    if (location)
        location->ReAddItem(this);
    RecalculateCost();
    vf64();
}
