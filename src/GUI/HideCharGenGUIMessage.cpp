#include "GUI/HideCharGenGUIMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::HideCharGenGUIMessage::s_classInfo = {-1, 0};
unsigned int GUI::HideCharGenGUIMessage::GetType::s_guard;

void *operator new(unsigned int size);

// From src/GUI/0x00607280_GUI_HideCharGenGUIMessage_Create.cpp
// FUNCTION: 0x00607280
GUI::HideCharGenGUIMessage *GUI::HideCharGenGUIMessage::Create()
{
    return new HideCharGenGUIMessage();
}

// From src/GUI/0x00608BC0_GUI_HideCharGenGUIMessage_GetType.cpp
// FUNCTION: 0x00608BC0
void *GUI::HideCharGenGUIMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608BF0_GUI_HideCharGenGUIMessage_Clone.cpp
// FUNCTION: 0x00608BF0
void *GUI::HideCharGenGUIMessage::Clone()
{
    return new HideCharGenGUIMessage(*this);
}

// From src/GUI/0x00608C60_GUI_HideCharGenGUIMessage_InitType.cpp
// FUNCTION: 0x00608C60
void GUI::HideCharGenGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00608C80_GUI_HideCharGenGUIMessage_GetName.cpp
// FUNCTION: 0x00608C80
void *GUI::HideCharGenGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"HideCharGenGUIMessage");
    return &s_name;
}
