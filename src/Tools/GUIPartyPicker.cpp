// The GUIPartyPicker methods occupy 0x0072B3F0..0x0072B690 between GUIArmyControl and GUITournamentScoreboard.

#include "PCH/GamePCH.h"
#include "GUI/GUIPartyPicker.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "NoWinClassMacros.h"

namespace GUI
{
Messages::ClassInfo GUIPartyPicker::s_classInfo = {-1, 0};

// FUNCTION: 0x0072B3F0
GUIPartyPicker::GUIPartyPicker() : GUIScene(L"PartyPicker", L"PartyPicker", 3, 0, 0)
{
}

// FUNCTION: 0x0072B4B0
GUIPartyPicker::~GUIPartyPicker()
{
}

// FUNCTION: 0x0072B4D0 [thunk]:GUI::GUIPartyPicker::`vector deleting destructor'
// FUNCTION: 0x0072B4E0 [thunk]:GUI::GUIPartyPicker::`vector deleting destructor'
// FUNCTION: 0x0072B4F0 [thunk]:GUI::GUIPartyPicker::`vector deleting destructor'

// FUNCTION: 0x0072B500
Messages::ClassInfo *GUIPartyPicker::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072B530 GUI::GUIPartyPicker::`scalar deleting destructor'

// FUNCTION: 0x0072B550
void GUIPartyPicker::Close()
{
    GUIScene::Close();
    g_clientExoApp->SetPaused(wasPaused, false);
}

// FUNCTION: 0x0072B570
void GUIPartyPicker::RegisterClass()
{
    if (StaticClassInfo()->id == -1 && GUIScene::StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
    }
}

// FUNCTION: 0x0072B5B0
void GUIPartyPicker::OnShow()
{
    g_clientExoApp->GetParty()->BuildPartyPickerList();
    wasPaused = g_clientExoApp->pausedFlag.Get();
    g_clientExoApp->SetPaused(false, false);
    GUIScene::OnShow();
}

// FUNCTION: 0x0072B600
SmartData::SmartObject *GUIPartyPicker::Clone()
{
    return new GUIPartyPicker(*this);
}

} // namespace GUI
