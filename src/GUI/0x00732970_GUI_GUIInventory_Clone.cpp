#include "GUI/GUIScene.h"
#include "GUI/GUIInventory.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"


// FUNCTION: 0x00732970
SmartData::SmartObject* GUI::GUIInventory::Clone()
{
    return new GUIInventory(*this);
}
