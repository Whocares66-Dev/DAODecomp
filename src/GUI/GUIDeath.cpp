#include "PCH/GUIPCH.h"
#include "GUI/GUIDeath.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "GUI/GUISystem.h"
#include "SmartData/TokenManager.h"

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

// FUNCTION: 0x0072E340 [thunk]:GUI::GUIDeath::`vector deleting destructor'
// FUNCTION: 0x0072E350 [thunk]:GUI::GUIDeath::`vector deleting destructor'
// FUNCTION: 0x0072E360 [thunk]:GUI::GUIDeath::`vector deleting destructor'

// FUNCTION: 0x0072E370 GUI::GUIDeath::GetClassInfo

// FUNCTION: 0x0072E3A0 GUI::GUIDeath::RegisterClass

// FUNCTION: 0x0072E3E0 GUI::GUIDeath::GUIDeath

// FUNCTION: 0x0072E460
SmartData::SmartObject *GUI::GUIDeath::Clone()
{
    return new GUIDeath(*this);
}

// FUNCTION: 0x0072E4D0 GUI::GUIDeath::`scalar deleting destructor'

// FUNCTION: 0x0072E4F0
GUI::GUIDeath::GUIDeath() : GUIScene(L"DeathScreen", L"DeathScreen", 5, 0, 0), deathHint(LocString())
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIDeath", this);
    RegisterNamedMember(this, L"DeathHint", &deathHint);
}
