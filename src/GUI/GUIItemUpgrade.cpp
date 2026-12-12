#include "PCH/GUIPCH.h"
#include "GUI/GUIItemUpgrade.h"

#include "CCCreature.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "Equipment.h"
#include "SmartData/TokenManager.h"

// FUNCTION: 0x007301A0
GUI::GUIItemUpgrade::~GUIItemUpgrade()
{
}

// FUNCTION: 0x00730230 [thunk]:GUI::GUIItemUpgrade::`vector deleting destructor'

// FUNCTION: 0x00730240 [thunk]:GUI::GUIItemUpgrade::`vector deleting destructor'

// FUNCTION: 0x00730250 [thunk]:GUI::GUIItemUpgrade::`vector deleting destructor'

// FUNCTION: 0x00730260 GUI::GUIItemUpgrade::`scalar deleting destructor'

// FUNCTION: 0x00730280
void GUI::GUIItemUpgrade::OnShow()
{
    ECBase::ECDynArray<unsigned int> *items = inactiveWeaponSetItems.GetValueAddress();
    ECBase::ECDynArray<unsigned int> *owners = inactiveWeaponSetOwners.GetValueAddress();
    items->Clear(false);
    owners->Clear(false);

    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        ECBase::ECDynArray<unsigned int> *pool = party->poolMembers.GetValueAddress();
        const int count = pool->size();
        for (int i = 0; i < count; ++i)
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
                        owners->push_back(creature->CGameObject_data.Get());
                    }
                }
            }
        }
    }
    inactiveWeaponSetItems.NotifyObservers();
    inactiveWeaponSetOwners.NotifyObservers();
    GUIScene::OnShow();
}

// FUNCTION: 0x00730440
void GUI::GUIItemUpgrade::Close()
{
    GUIScene::Close();
    inactiveWeaponSetItems.GetValueAddress()->Clear(false);
    inactiveWeaponSetItems.NotifyObservers();
    inactiveWeaponSetOwners.GetValueAddress()->Clear(false);
    inactiveWeaponSetOwners.NotifyObservers();
}

// FUNCTION: 0x00730490
GUI::GUIItemUpgrade::GUIItemUpgrade()
    : GUIScene("ItemUpgrade", "ItemUpgrade", 3, 0, 0), inactiveWeaponSetItems(ECBase::ECDynArray<unsigned int>(0)),
      inactiveWeaponSetOwners(ECBase::ECDynArray<unsigned int>(0))
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIItemUpgrade", this);
    AddNamedMember("InactiveWeaponSetItems", &inactiveWeaponSetItems);
    AddNamedMember("InactiveWeaponSetOwners", &inactiveWeaponSetOwners);
}
