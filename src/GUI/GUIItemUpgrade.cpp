#include "GUI/GUIItemUpgrade.h"

// These array operations are out of line in the executable.
template <> ECBase::ECDynArray<unsigned int>::ECDynArray(unsigned int);
template <> ECBase::ECDynArray<unsigned int>::~ECDynArray();

#include "CCCreature.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "Equipment.h"
#include "SmartData/TokenManager.h"

static __forceinline void AppendOwner(ECBase::ECDynArray<unsigned int> *owners, const unsigned int &id)
{
    if (owners->InlineSize() < owners->capacity())
    {
        unsigned int *last = owners->RawLast();
        *last = id;
        owners->RawLastRef() = last + 1;
    }
    else
    {
        owners->insert(owners->end(), id);
    }
}

// FUNCTION: 0x007301A0
GUI::GUIItemUpgrade::~GUIItemUpgrade()
{
}

// FUNCTION: 0x00730280
void GUI::GUIItemUpgrade::OnShow()
{
    ECBase::ECDynArray<unsigned int> *items = GUIItemUpgrade_data.GetValueAddress();
    ECBase::ECDynArray<unsigned int> *owners = attrDC.GetValueAddress();
    items->FUN_005198D0(false);
    owners->FUN_005198D0(false);

    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        ECBase::ECDynArray<unsigned int> *pool = party->poolMembers.GetValueAddress();
        const int count = pool->size();
        int i = 0;
        if (count > 0)
        {
            do
            {
                const unsigned int id = (*pool)[i];
                CCCreature *creature = g_clientExoApp->GetCreatureById(id);
                if (creature != 0)
                {
                    Equipment *equipment = creature->equipment.Get();
                    if (equipment != 0)
                    {
                        equipment->GetStoredItemIds(*items);
                        while (items->size() > owners->size())
                        {
                            AppendOwner(owners, creature->CGameObject_data.Get());
                        }
                    }
                }
                ++i;
            } while (i < count);
        }
    }
    GUIItemUpgrade_data.NotifyObservers();
    attrDC.NotifyObservers();
    GUIScene::OnShow();
}

// FUNCTION: 0x00730440
void GUI::GUIItemUpgrade::Close()
{
    GUIScene::Close();
    GUIItemUpgrade_data.GetValueAddress()->FUN_005198D0(false);
    GUIItemUpgrade_data.NotifyObservers();
    attrDC.GetValueAddress()->FUN_005198D0(false);
    attrDC.NotifyObservers();
}

// FUNCTION: 0x00730490
GUI::GUIItemUpgrade::GUIItemUpgrade()
    : GUIScene("ItemUpgrade", "ItemUpgrade", 3, 0, 0), GUIItemUpgrade_data(ECBase::ECDynArray<unsigned int>(0)),
      attrDC(ECBase::ECDynArray<unsigned int>(0))
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIItemUpgrade", this);
    AddNamedMember("InactiveWeaponSetItems", &GUIItemUpgrade_data);
    AddNamedMember("InactiveWeaponSetOwners", &attrDC);
}
