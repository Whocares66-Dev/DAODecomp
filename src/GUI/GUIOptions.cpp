#include "PCH/GUIPCH.h"
#include "GUI/GUIOptions.h"
#include "CClientOptions.h"
#include "SmartData/TokenManager.h"

extern CClientOptions *g_ClientOptions;

Messages::ClassInfo GUI::GUIOptions::s_classInfo = {-1, 0};

// FUNCTION: 0x0072EA80
GUI::GUIOptions::GUIOptions() : GUIScene(L"Options", L"OptionsMenu", 6, 0, 0)
{
}

// FUNCTION: 0x0072EB40
GUI::GUIOptions::~GUIOptions()
{
}

// FUNCTION: 0x0072EB60 [thunk]:GUI::GUIOptions::`vector deleting destructor'

// FUNCTION: 0x0072EB70 [thunk]:GUI::GUIOptions::`vector deleting destructor'

// FUNCTION: 0x0072EB80 [thunk]:GUI::GUIOptions::`vector deleting destructor'

// FUNCTION: 0x0072EB90
Messages::ClassInfo *GUI::GUIOptions::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072EBC0 GUI::GUIOptions::`scalar deleting destructor'

// FUNCTION: 0x0072EBE0
void GUI::GUIOptions::OnShow()
{
    g_ClientOptions->CopyToSaved(true);
    GUI::GUIScene::OnShow();
}

// FUNCTION: 0x0072EC00
void GUI::GUIOptions::Close()
{
    g_ClientOptions->RevertAll();
    GUI::GUIScene::Close();
}

// FUNCTION: 0x0072EC20
void GUI::GUIOptions::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GUIScene::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
    }
}

// FUNCTION: 0x0072EC60
SmartData::SmartObject *GUI::GUIOptions::Clone()
{
    return new GUIOptions(*this);
}
