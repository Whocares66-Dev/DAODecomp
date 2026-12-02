#include "GUI/HideContainerGUIMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::HideContainerGUIMessage::s_classInfo = {-1, 0};
unsigned int GUI::HideContainerGUIMessage::GetType::s_guard;

// From src/GUI/0x00607440_GUI_HideContainerGUIMessage_Create.cpp
// FUNCTION: 0x00607440
Messages::Message *GUI::HideContainerGUIMessage::Create()
{
    return new HideContainerGUIMessage();
}

// From src/GUI/0x00608E20_GUI_HideContainerGUIMessage_GetType.cpp
// FUNCTION: 0x00608E20
void *GUI::HideContainerGUIMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608E50_GUI_HideContainerGUIMessage_Clone.cpp
// FUNCTION: 0x00608E50
void *GUI::HideContainerGUIMessage::Clone()
{
    return new HideContainerGUIMessage(*this);
}

// From src/GUI/0x00608EC0_GUI_HideContainerGUIMessage_InitType.cpp
// FUNCTION: 0x00608EC0
void GUI::HideContainerGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00608EE0_GUI_HideContainerGUIMessage_GetName.cpp
// FUNCTION: 0x00608EE0
void *GUI::HideContainerGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"HideContainerGUIMessage");
    return &s_name;
}
