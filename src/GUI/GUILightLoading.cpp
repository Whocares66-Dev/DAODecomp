#include "GUI/GUILightLoading.h"

// FUNCTION: 0x007280B0
GUI::GUILightLoading::GUILightLoading()
    : GUIScene(L"LightLoading", L"load_light", 8, 1, 0x10)
{
}

// From src/GUI/0x00728170_GUI_GUILightLoading_GUILightLoading.cpp

// FUNCTION: 0x00728170
GUI::GUILightLoading::~GUILightLoading() {}

// FUNCTION: 0x007288E0
SmartData::SmartObject* GUI::GUILightLoading::Clone()
{
    return new GUILightLoading(*this);
}
