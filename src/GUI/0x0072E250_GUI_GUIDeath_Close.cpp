#include "GUI/GUIDeath.h"

// FUNCTION: 0x0072E250
void GUI::GUIDeath::Close()
{
    GUIScene::Close();
    deathHint.Set(LocString());
}
