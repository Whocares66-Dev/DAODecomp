#include "GUI/GoToStoreMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::GoToStoreMessage::s_classInfo = {-1, 0};
unsigned int GUI::GoToStoreMessage::GetType::s_guard;

// From src/GUI/0x006077E0_GUI_GoToStoreMessage_CreateDefault.cpp
// FUNCTION: 0x006077E0
void *GUI::GoToStoreMessage::Create()
{
    return new GoToStoreMessage();
}

// From src/GUI/0x00609850_GUI_GoToStoreMessage_GetType.cpp
// FUNCTION: 0x00609850
void *GUI::GoToStoreMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00609880_GUI_GoToStoreMessage_Clone.cpp
// FUNCTION: 0x00609880
void *GUI::GoToStoreMessage::Clone()
{
    return new GoToStoreMessage(*this);
}

// From src/GUI/0x006098F0_GUI_GoToStoreMessage_InitType.cpp
// FUNCTION: 0x006098F0
void GUI::GoToStoreMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609910_GUI_GoToStoreMessage_GetName.cpp
// FUNCTION: 0x00609910
void *GUI::GoToStoreMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToStoreMessage");
    return &s_name;
}
