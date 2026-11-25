#include "GUI/GUIScene.h"
#include "GUI/GUIStore.h"
#include "SmartData/Attribute.h"


// FUNCTION: 0x0072A250
SmartData::SmartObject* GUI::GUIStore::Clone()
{
    return new GUIStore(*this);
}
