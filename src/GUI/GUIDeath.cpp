#include "GUI/GUIDeath.h"

// From src/GUI/0x0072E250_GUI_GUIDeath_Close.cpp
// FUNCTION: 0x0072E250
void GUI::GUIDeath::Close()
{
    GUIScene::Close();
    deathHint.Set(LocString());
}

// From src/GUI/0x0072E2C0_GUI_GUIDeath_GUIDeath.cpp
// FUNCTION: 0x0072E2C0
GUI::GUIDeath::~GUIDeath()
{
}

// From src/GUI/0x0072E3E0_GUI_GUIDeath_GUIDeath_constGUIDeath.cpp
// FUNCTION: 0x0072E3E0
GUI::GUIDeath::GUIDeath(const GUIDeath& other)
    : GUIScene(other), deathHint(other.deathHint)
{
}

// From src/GUI/0x0072E460_GUI_GUIDeath_Clone.cpp
// FUNCTION: 0x0072E460
SmartData::SmartObject* GUI::GUIDeath::Clone()
{
    return new GUIDeath(*this);
}
