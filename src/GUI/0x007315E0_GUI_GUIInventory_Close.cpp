#include "GUI/GUIInventory.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/DragonAgeGUISystem.h"
#include "CClientExoApp.h"
#include "CCParty.h"
#include "CCCreature.h"
#include "CCItem.h"
#include "Equipment.h"
#include "ItemMove.h"
#include "PortraitRenderer.h"
#include "FilteredGroupedItemView.h"
#include "SmartData/TokenManager.h"

template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

namespace GUI {
void __fastcall WriteHeroStatsXml(GUIPaperdoll* p);
}

static __forceinline void ClearTokenObject(const ECBase::ECString& name)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned int h = tm->tokens.GetMemberId(const_cast<ECBase::ECString*>(&name));
    tm->ClearObject(h);
}

// FUNCTION: 0x007315E0
void GUI::GUIInventory::Close()
{
    if (paperdoll != 0 && g_clientExoApp->GetParty() != 0 && s_portraitRefreshEnabled) {
        CClientExoApp* app = g_clientExoApp;
        CCCreature* creature = app->GetCreatureById(g_clientExoApp->GetParty()->GetHero());
        if (creature != 0) {
            GUI::DragonAgeGUISystem* gui = static_cast<GUI::DragonAgeGUISystem*>(g_clientExoApp->guiSystem);
            if (gui != 0) {
                unsigned int a = creature->CGameObject_data.Get();
                if (a == gui->selectedChar.Get() && g_clientExoApp->GetParty()->heroEquipmentChanged) {
                    paperdoll->UpdateCharacterPortrait();
                    PortraitRenderer* r = creature->portraitRenderer;
                    if (r != 0)
                        r->SavePortraitImage(0);
                    g_clientExoApp->GetParty()->heroEquipmentChanged = false;
                }
            }
        }
    }
    if (paperdoll != 0) {
        WriteHeroStatsXml(paperdoll);
        paperdoll->ShutdownInstance();
        paperdoll->BindToMovie(0);
        paperdoll->UnregisterToken();
        if (paperdoll != 0) {
            delete paperdoll;
            paperdoll = 0;
        }
    }
    GUIScene::Close();
    n0C4.StopObservingAll();
    FilteredGroupedItemView* o1 = attr1FC.Get();
    if (o1 != 0)
        delete o1;
    attr1FC.Set(0);
    n110.StopObservingAll();
    FilteredGroupedItemView* o2 = attr20C.Get();
    if (o2 != 0)
        delete o2;
    attr20C.Set(0);
    n15C.StopObservingAll();
    FilteredGroupedItemView* o3 = attr21C.Get();
    if (o3 != 0)
        delete o3;
    attr21C.Set(0);
    n1A8.StopObservingAll();

    if (g_clientExoApp->GetParty() != 0) {
        CCParty* party = g_clientExoApp->GetParty();
        ECBase::ECDynArray<unsigned int>* ids = &party->activePartyIds;
        unsigned int i = 0;
        if (party->activePartyIds.size() > 0) {
            do {
                CCCreature* c = g_clientExoApp->GetCreatureById((*ids)[i]);
                if (c != 0) {
                    SmartData::Attribute<Equipment*, SmartData::IndexedPointerMemberLookup>* eqa = &c->equipment;
                    Equipment* eq = eqa->Get();
                    CCItem* a = eq->slots.ItemIn(0);
                    eq = eqa->Get();
                    CCItem* b = eq->slots.ItemIn(1);
                    if (b != 0 && b->GetBaseItemType() != 3 && a == 0) {
                        c->Unequip(b);
                        c->Equip(b, 0, -1);
                    }
                }
                ++i;
            } while (i < party->activePartyIds.size());
        }
    }
    attr22C.Set(false);
    field1F4 = 0;
    ClearTokenObject(L"Container");
}
