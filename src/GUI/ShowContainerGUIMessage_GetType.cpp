// The original translation unit of the object 0x00608CF0..0x00608E20 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/ShowContainerGUIMessage.h"
#include "ECBase/ECString.h"

// From src/GUI/0x00608CF0_GUI_ShowContainerGUIMessage_GetType.cpp
// FUNCTION: 0x00608CF0
__forceinline void *GUI::ShowContainerGUIMessage::GetType()
{
    if ((GUI::ShowContainerGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ShowContainerGUIMessage::GetType::s_guard = GUI::ShowContainerGUIMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608D20_GUI_ShowContainerGUIMessage_Clone.cpp
// FUNCTION: 0x00608D20
void *GUI::ShowContainerGUIMessage::Clone()
{
    return new ShowContainerGUIMessage(*this);
}

// From src/GUI/0x00608D90_GUI_ShowContainerGUIMessage_InitType.cpp
// FUNCTION: 0x00608D90
void GUI::ShowContainerGUIMessage::InitType()
{
    GUI::ShowContainerGUIMessage::GetType();
}

// From src/GUI/0x00608DB0_GUI_ShowContainerGUIMessage_GetName.cpp
// FUNCTION: 0x00608DB0
void *GUI::ShowContainerGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowContainerGUIMessage");
    return &s_name;
}
