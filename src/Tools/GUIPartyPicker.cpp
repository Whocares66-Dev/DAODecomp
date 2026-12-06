// The original translation unit of the object 0x0072B3F0..0x0072B690 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "GUI/GUIPartyPicker.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "NoWinClassMacros.h"

extern CClientExoApp *g_clientExoApp;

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

// FUNCTION: 0x0072B500
Messages::ClassInfo *GUIPartyPicker::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072B550
void GUIPartyPicker::Close()
{
    GUIScene::Close();
    g_clientExoApp->SetPaused(wasPaused, false);
}

// FUNCTION: 0x0072B570
void GUIPartyPicker::RegisterClass()
{
    if (StaticClassInfo()->id == -1 && static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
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
