#include "PCH/GUIPCH.h"
#include "GUI/GUISpellsTalents.h"
#include "GUI/DragonAgeGUISystem.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo GUI::GUISpellsTalents::s_classInfo = {-1, 0};

// Folded with GUITactics::Close at 0x0072DB00.
void GUI::GUISpellsTalents::Close()
{
    GUIScene::Close();
}

namespace
{
__forceinline void RegisterMember(SmartData::IAttribute *attributes, const ECBase::ECString &name, void *member)
{
    const unsigned int key = Crc32Wide(name.c_str(), name.size());
    attributes->AddMember(key, member);
    attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}
} // namespace

// FUNCTION: 0x0072FE30
GUI::GUISpellsTalents::~GUISpellsTalents()
{
}

// FUNCTION: 0x0072FE80
Messages::ClassInfo *GUI::GUISpellsTalents::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072FED0
void GUI::GUISpellsTalents::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            SmartData::SmartObject::RegisterClass();
    }
}

// FUNCTION: 0x0072FF10
void GUI::GUISpellsTalents::OnShow()
{
    DragonAgeGUISystem *system = static_cast<DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
    g_clientExoApp->GetParty();
    int id;
    if (g_clientExoApp == 0)
    {
        id = -1;
    }
    else
    {
        id = g_clientExoApp->GetControlledCreatureId();
    }
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0)
    {
        filename.Set("abilities");
        CCCreatureStats *stats = creature->stats.Get();
        if (stats->ClassHasMana())
        {
            if (system != 0)
            {
                system->attr248.Set(2);
            }
        }
        else
        {
            if (system != 0)
            {
                system->attr248.Set(1);
            }
        }
    }
    GUIScene::OnShow();
}

// FUNCTION: 0x00730000
SmartData::SmartObject *GUI::GUISpellsTalents::Clone()
{
    return new GUISpellsTalents(*this);
}

// FUNCTION: 0x00730080
GUI::GUISpellsTalents::GUISpellsTalents() : GUIScene(L"SpellsTalents", L"", 3, 10, 4)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUISpellsTalents", this);
}
