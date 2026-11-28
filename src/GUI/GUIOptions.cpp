#include "CClientOptions.h"
#include "GUI/GUIOptions.h"

extern CClientOptions *g_ClientOptions;

// FUNCTION: 0x0072EA80
GUI::GUIOptions::GUIOptions() : GUIScene(L"Options", L"OptionsMenu", 6, 0, 0)
{
}

// From src/GUI/0x0072EB40_GUI_GUIOptions_GUIOptions.cpp

// FUNCTION: 0x0072EB40
GUI::GUIOptions::~GUIOptions()
{
}

// From src/GUI/0x0072EBE0_GUI_GUIOptions_OnShow.cpp

// FUNCTION: 0x0072EBE0
void GUI::GUIOptions::OnShow()
{
    g_ClientOptions->CopyToSaved(true);
    GUI::GUIScene::OnShow();
}

// From src/GUI/0x0072EC00_GUI_GUIOptions_Close.cpp

// FUNCTION: 0x0072EC00
void GUI::GUIOptions::Close()
{
    g_ClientOptions->RevertAll();
    GUI::GUIScene::Close();
}

// FUNCTION: 0x0072EC60
SmartData::SmartObject *GUI::GUIOptions::Clone()
{
    return new GUIOptions(*this);
}

Messages::ClassInfo GUI::GUIOptions::s_classInfo = {-1, 0};

// From src/GUI/0x0072EB90_GUI_GUIOptions_GetClassInfo.cpp
// FUNCTION: 0x0072EB90
Messages::ClassInfo *GUI::GUIOptions::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GUI/0x0072EC20_GUI_GUIOptions_RegisterClass.cpp
// The executable leaves the return value unspecified when the class is already
// registered.
#pragma warning(push)
#pragma warning(disable : 4715 4716)
// FUNCTION: 0x0072EC20
int GUI::GUIOptions::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            return SmartData::SmartObject::RegisterClass();
        }
    }
}
#pragma warning(pop)
