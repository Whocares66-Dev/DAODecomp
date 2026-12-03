#include "DisplayLastFullScreenGUIMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo DisplayLastFullScreenGUIMessage::s_classInfo = {-1, 0};
unsigned int DisplayLastFullScreenGUIMessage::GetType::s_guard;

// From src/Messaging/0x00772D50_DisplayLastFullScreenGUIMessage_GetType.cpp
// FUNCTION: 0x00772D50
void *DisplayLastFullScreenGUIMessage::GetType()
{
    if ((DisplayLastFullScreenGUIMessage::GetType::s_guard & 1) == 0)
    {
        DisplayLastFullScreenGUIMessage::GetType::s_guard = DisplayLastFullScreenGUIMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772D90_DisplayLastFullScreenGUIMessage_InitType.cpp
// FUNCTION: 0x00772D90
void DisplayLastFullScreenGUIMessage::InitType()
{
    if ((DisplayLastFullScreenGUIMessage::GetType::s_guard & 1) == 0)
    {
        DisplayLastFullScreenGUIMessage::GetType::s_guard = DisplayLastFullScreenGUIMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00777740_DisplayLastFullScreenGUIMessage_Create.cpp
// FUNCTION: 0x00777740
void *DisplayLastFullScreenGUIMessage::Create()
{
    return new DisplayLastFullScreenGUIMessage();
}

// From src/Messaging/0x0077BAE0_DisplayLastFullScreenGUIMessage_Clone.cpp
// FUNCTION: 0x0077BAE0
void *DisplayLastFullScreenGUIMessage::Clone()
{
    return new DisplayLastFullScreenGUIMessage(*this);
}

// From src/Messaging/0x0077BB50_DisplayLastFullScreenGUIMessage_GetName.cpp
// FUNCTION: 0x0077BB50
void *DisplayLastFullScreenGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"DisplayLastFullScreenGUIMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DisplayLastFullScreenGUIMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DisplayLastFullScreenGUIMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DisplayLastFullScreenGUIMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DisplayLastFullScreenGUIMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DisplayLastFullScreenGUIMessage::vf20(int,int,int,int)
{}
