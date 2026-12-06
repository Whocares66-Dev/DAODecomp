#include "PCH/GUIPCH.h"
#include "GUI/GUIStartMenu.h"
#include "CClientExoApp.h"
#include "IGUISystem.h"
#include "SmartData/TokenManager.h"

namespace GUI
{
Messages::ClassInfo GUIStartMenu::s_classInfo = {-1, 0};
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
// FUNCTION: 0x0072E6C0
void GUIStartMenu::Close()
{
    GUIScene::Close();
    g_clientExoApp->GetGUISystem()->UncacheScene(0x12);
}

// FUNCTION: 0x0072E6E0
GUIStartMenu::~GUIStartMenu()
{
}

// FUNCTION: 0x0072E790
Messages::ClassInfo *GUIStartMenu::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072E7C0
void GUIStartMenu::RegisterClass()
{
    if (StaticClassInfo()->id == -1 && SceneClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
    }
}

// FUNCTION: 0x0072E800
GUIStartMenu::GUIStartMenu(const GUIStartMenu &other) : GUIScene(other), data(other.data)
{
}

// FUNCTION: 0x0072E880
SmartData::SmartObject *GUIStartMenu::Clone()
{
    return new GUIStartMenu(*this);
}

// FUNCTION: 0x0072E910
GUIStartMenu::GUIStartMenu() : GUIScene(L"StartMenu", L"startmenu2", 3, 0, 0), data()
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIStartMenu", this);
}

} // namespace GUI
