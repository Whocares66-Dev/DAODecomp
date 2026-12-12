#include "PCH/GUIPCH.h"
#include "GUI/GUICutscene.h"

namespace GUI
{
Messages::ClassInfo GUICutscene::s_classInfo = {-1, 0};

// FUNCTION: 0x007334C0
GUICutscene::GUICutscene() : GUIScene(L"Cutscene", L"Cutscene", 5, 0, 0)
{
}

// FUNCTION: 0x00733580
GUICutscene::~GUICutscene()
{
}

// FUNCTION: 0x007335A0 [thunk]:GUI::GUICutscene::`vector deleting destructor'

// FUNCTION: 0x007335B0 [thunk]:GUI::GUICutscene::`vector deleting destructor'

// FUNCTION: 0x007335C0 [thunk]:GUI::GUICutscene::`vector deleting destructor'

// FUNCTION: 0x007335D0
Messages::ClassInfo *GUICutscene::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00733600 GUI::GUICutscene::`scalar deleting destructor'

// FUNCTION: 0x00733620
void GUICutscene::RegisterClass()
{
    if (StaticClassInfo()->id == -1 && GUIScene::StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
    }
}

// FUNCTION: 0x00733660
SmartData::SmartObject *GUICutscene::Clone()
{
    return new GUICutscene(*this);
}

} // namespace GUI
