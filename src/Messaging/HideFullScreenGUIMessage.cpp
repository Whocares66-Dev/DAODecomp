#include "HideFullScreenGUIMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo HideFullScreenGUIMessage::s_classInfo = {-1, 0};
unsigned int HideFullScreenGUIMessage::GetType::s_guard;

int __cdecl atexit(void(__cdecl *func)(void));

// From src/Messaging/0x00605F60_HideFullScreenGUIMessage_GetType.cpp
// FUNCTION: 0x00605F60
void *HideFullScreenGUIMessage::GetType()
{
    if ((HideFullScreenGUIMessage::GetType::s_guard & 1) == 0)
    {
        HideFullScreenGUIMessage::GetType::s_guard = HideFullScreenGUIMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00605FA0_HideFullScreenGUIMessage_InitType.cpp
// FUNCTION: 0x00605FA0
void HideFullScreenGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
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

// From src/Messaging/0x0060A760_HideFullScreenGUIMessage_Clone.cpp
// FUNCTION: 0x0060A760
void *HideFullScreenGUIMessage::Clone()
{
    return new HideFullScreenGUIMessage(*this);
}

// From src/Messaging/0x0060A7D0_HideFullScreenGUIMessage_GetName.cpp
// FUNCTION: 0x0060A7D0
void *HideFullScreenGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"HideFullScreenGUIMessage");
    return &s_name;
}

// From src/Messaging/0x007777A0_HideFullScreenGUIMessage_Create.cpp
// FUNCTION: 0x007777A0
void *HideFullScreenGUIMessage::Create()
{
    return new HideFullScreenGUIMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void HideFullScreenGUIMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideFullScreenGUIMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideFullScreenGUIMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void HideFullScreenGUIMessage::vf20(int,int,int,int)
{}
