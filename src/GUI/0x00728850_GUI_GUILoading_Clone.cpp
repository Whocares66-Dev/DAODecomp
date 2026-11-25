#include "GUI/GUIScene.h"
#include "GUI/GUILoading.h"


// FUNCTION: 0x00728850
SmartData::SmartObject* GUI::GUILoading::Clone()
{
    return new GUILoading(*this);
}
