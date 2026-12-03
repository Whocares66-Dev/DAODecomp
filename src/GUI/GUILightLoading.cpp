#include "GUI/GUILightLoading.h"

// From src/GUI/0x00728170_GUI_GUILightLoading_GUILightLoading.cpp

// FUNCTION: 0x007288E0
SmartData::SmartObject *GUI::GUILightLoading::Clone()
{
    return new GUILightLoading(*this);
}

Messages::ClassInfo GUI::GUILightLoading::s_classInfo = {-1, 0};

// From src/GUI/0x00728530_GUI_GUILightLoading_RegisterClass.cpp
// The executable leaves the return value unspecified when the class is already
// registered.
#pragma warning(push)
#pragma warning(disable : 4715 4716)
#pragma warning(pop)
