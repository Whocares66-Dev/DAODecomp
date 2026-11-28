#include "GUI/GUILightLoading.h"

// FUNCTION: 0x007280B0
GUI::GUILightLoading::GUILightLoading() : GUIScene(L"LightLoading", L"load_light", 8, 1, 0x10)
{
}

// From src/GUI/0x00728170_GUI_GUILightLoading_GUILightLoading.cpp

// FUNCTION: 0x00728170
GUI::GUILightLoading::~GUILightLoading()
{
}

// FUNCTION: 0x007288E0
SmartData::SmartObject *GUI::GUILightLoading::Clone()
{
    return new GUILightLoading(*this);
}

Messages::ClassInfo GUI::GUILightLoading::s_classInfo = {-1, 0};

// From src/GUI/0x007283C0_GUI_GUILightLoading_GetClassInfo.cpp
// FUNCTION: 0x007283C0
Messages::ClassInfo *GUI::GUILightLoading::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GUI/0x00728530_GUI_GUILightLoading_RegisterClass.cpp
// The executable leaves the return value unspecified when the class is already
// registered.
#pragma warning(push)
#pragma warning(disable : 4715 4716)
// FUNCTION: 0x00728530
int GUI::GUILightLoading::RegisterClass()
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
