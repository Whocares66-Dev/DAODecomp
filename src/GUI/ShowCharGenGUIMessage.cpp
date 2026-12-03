#include "GUI/ShowCharGenGUIMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::ShowCharGenGUIMessage::s_classInfo = {-1, 0};
unsigned int GUI::ShowCharGenGUIMessage::GetType::s_guard;

// From src/GUI/0x00607200_GUI_ShowCharGenGUIMessage_Create.cpp
// FUNCTION: 0x00607200
Messages::Message *GUI::ShowCharGenGUIMessage::Create()
{
    return new ShowCharGenGUIMessage();
}

// From src/GUI/0x00608A90_GUI_ShowCharGenGUIMessage_GetType.cpp
// FUNCTION: 0x00608A90
void *GUI::ShowCharGenGUIMessage::GetType()
{
    if ((GUI::ShowCharGenGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ShowCharGenGUIMessage::GetType::s_guard = GUI::ShowCharGenGUIMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608AC0_GUI_ShowCharGenGUIMessage_Clone.cpp
// FUNCTION: 0x00608AC0
void *GUI::ShowCharGenGUIMessage::Clone()
{
    return new ShowCharGenGUIMessage(*this);
}

// From src/GUI/0x00608B30_GUI_ShowCharGenGUIMessage_InitType.cpp
// FUNCTION: 0x00608B30
void GUI::ShowCharGenGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00608B50_GUI_ShowCharGenGUIMessage_GetName.cpp
// FUNCTION: 0x00608B50
void *GUI::ShowCharGenGUIMessage::GetName()
{
    static unsigned int s_guard;
    static ECBase::ECString s_name(L"ShowCharGenGUIMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void GUI::ShowCharGenGUIMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&field4);
}
