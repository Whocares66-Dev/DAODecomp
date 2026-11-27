#include "GUI/GUIChanters.h"

// FUNCTION: 0x0072DC60
GUI::GUIChanters::GUIChanters()
    : GUIScene(L"Chanters", L"Chanters", 3, 0, 0)
{
}

// From src/GUI/0x0072DD20_GUI_GUIChanters_GUIChanters.cpp

// FUNCTION: 0x0072DD20
GUI::GUIChanters::~GUIChanters()
{
}

// FUNCTION: 0x0072DE00
SmartData::SmartObject* GUI::GUIChanters::Clone()
{
    return new GUIChanters(*this);
}
