#include "GUI/GUICutscene.h"

#pragma warning(disable : 4716) // RegisterClass has an int signature and no
                                // result on the fall-through path.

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

// FUNCTION: 0x007335D0
Messages::ClassInfo *GUICutscene::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00733620
int GUICutscene::RegisterClass()
{
    if (StaticClassInfo()->id == -1 && static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
    }
} // HACK(0x00733620): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

// FUNCTION: 0x00733660
SmartData::SmartObject *GUICutscene::Clone()
{
    return new GUICutscene(*this);
}

} // namespace GUI
