#include "PCH/GUIPCH.h"
#include "GUI/GUIOptions.h"
#include "CClientOptions.h"
#include "CClientExoApp.h"
#include "IGUISystem.h"
#include "SmartData/TokenManager.h"

extern CClientOptions *g_ClientOptions;

// FUNCTION: 0x0072EA80
GUI::GUIOptions::GUIOptions() : GUIScene(L"Options", L"OptionsMenu", 6, 0, 0)
{
}

// FUNCTION: 0x0072EB40
GUI::GUIOptions::~GUIOptions()
{
}

Messages::ClassInfo GUI::GUIOptions::s_classInfo = {-1, 0};

// From src/GUI/0x0072EB90_GUI_GUIOptions_GetClassInfo.cpp
// FUNCTION: 0x0072EB90
Messages::ClassInfo *GUI::GUIOptions::GetClassInfo()
{
    return StaticClassInfo();
}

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
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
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
