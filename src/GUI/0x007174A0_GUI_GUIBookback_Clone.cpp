#include "GUI/GUIScene.h"
#include "GUI/GUIBookback.h"
#include "SmartData/Attribute.h"


// FUNCTION: 0x007174A0
void* GUI::GUIBookback::Clone()
{
    return new GUIBookback(*this);
}
