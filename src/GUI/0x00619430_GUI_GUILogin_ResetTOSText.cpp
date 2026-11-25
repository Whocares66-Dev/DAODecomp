#include "LocString.h"
#include "GUI/GUILogin.h"

// FUNCTION: 0x00619430
void GUI::GUILogin::ResetTOSText()
{
    LocString text(0x5ff2a);
    s230.Set(*text.GetText());
    b278.Set(false);
}