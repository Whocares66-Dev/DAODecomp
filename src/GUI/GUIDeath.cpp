#include "PCH/GUIPCH.h"
#include "GUI/GUIDeath.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "GUI/GUISystem.h"
#include "SmartData/TokenManager.h"

namespace
{
__forceinline void RegisterMember(SmartData::IAttribute *attributes, const ECBase::ECString &name, void *member)
{
    const unsigned int key = Crc32Wide(name.c_str(), name.size());
    attributes->AddMember(key, member);
    attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}
} // namespace

// FUNCTION: 0x0072E250
void GUI::GUIDeath::Close()
{
    GUIScene::Close();
    deathHint.Set(LocString());
}

// FUNCTION: 0x0072E2C0
GUI::GUIDeath::~GUIDeath()
{
}

Messages::ClassInfo GUI::GUIDeath::s_classInfo = {-1, 0};

// From src/GUI/0x0072E370_GUI_GUIDeath_GetClassInfo.cpp
// FUNCTION: 0x0072E370
Messages::ClassInfo *GUI::GUIDeath::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GUI/0x0072E3A0_GUI_GUIDeath_RegisterClass.cpp
// The executable leaves the return value unspecified when the class is already
// registered.

// FUNCTION: 0x0072E3A0
void GUI::GUIDeath::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
    }
}

// FUNCTION: 0x0072E3E0
GUI::GUIDeath::GUIDeath(const GUIDeath &other) : GUIScene(other), deathHint(other.deathHint)
{
}

// FUNCTION: 0x0072E460
SmartData::SmartObject *GUI::GUIDeath::Clone()
{
    return new GUIDeath(*this);
}

// FUNCTION: 0x0072E4F0
GUI::GUIDeath::GUIDeath() : GUIScene(L"DeathScreen", L"DeathScreen", 5, 0, 0), deathHint(LocString())
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIDeath", this);
    RegisterMember(this, L"DeathHint", &deathHint);
}
