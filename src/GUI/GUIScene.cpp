#include "GUI/GUIScene.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>

namespace GUI {

}

// From src/GUI/0x00619AF0_GUI_GUIScene_GetClassInfo.cpp
// FUNCTION: 0x00619AF0
Messages::ClassInfo* GUI::GUIScene::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GUI/0x0061CAF0_GUI_GUIScene_Clone.cpp
// FUNCTION: 0x0061CAF0
SmartData::SmartObject* GUI::GUIScene::Clone()
{
    return new GUIScene(*this);
}
