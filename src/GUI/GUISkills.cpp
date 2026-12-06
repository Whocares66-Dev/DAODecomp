#include "PCH/GUIPCH.h"
#include "GUI/GUISkills.h"
#include "GUI/DragonAgeGUISystem.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "SmartData/TokenManager.h"

namespace GUI
{
Messages::ClassInfo GUISkills::s_classInfo = {-1, 0};
} // namespace GUI

namespace GUI
{
static __forceinline Messages::ClassInfo *SceneClassInfo()
{
    return static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)();
}
} // namespace GUI

namespace
{
__forceinline void RegisterMember(SmartData::IAttribute *attributes, const ECBase::ECString &name, void *member)
{
    const unsigned int key = Crc32Wide(name.c_str(), name.size());
    attributes->AddMember(key, member);
    attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}
} // namespace

namespace GUI
{
// FUNCTION: 0x0072FB10
GUISkills::~GUISkills()
{
}

// FUNCTION: 0x0072FB60
Messages::ClassInfo *GUISkills::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072FBB0
void GUISkills::OnShow()
{
    filename.Set("abilities");
    DragonAgeGUISystem *system = static_cast<DragonAgeGUISystem *>(g_clientExoApp->GetGUISystem());
    if (system != 0)
    {
        system->attr248.Set(3);
    }
    GUIScene::OnShow();
}

// The executable leaves eax as is when registration is skipped.

// FUNCTION: 0x0072FC50
void GUISkills::RegisterClass()
{
    StaticClassInfo();
    if (s_classInfo.id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartObject::RegisterClass();
        }
    }
}

// FUNCTION: 0x0072FC90
SmartData::SmartObject *GUISkills::Clone()
{
    return new GUISkills(*this);
}

// FUNCTION: 0x0072FD10
GUISkills::GUISkills() : GUIScene(L"Skills", L"skills", 3, 10, 4)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUISkills", this);
}

} // namespace GUI

// the exe folds this body with GUI::GUITactics::Close (0x0072DB00)
void GUI::GUISkills::Close()
{
    GUIScene::Close();
}
