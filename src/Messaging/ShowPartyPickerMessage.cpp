#include "ShowPartyPickerMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ShowPartyPickerMessage::s_classInfo = {-1, 0};
unsigned int ShowPartyPickerMessage::GetType::s_guard;

// From src/Messaging/0x0064DEA0_ShowPartyPickerMessage_GetType.cpp
// FUNCTION: 0x0064DEA0
void *ShowPartyPickerMessage::GetType()
{
    if ((ShowPartyPickerMessage::GetType::s_guard & 1) == 0)
    {
        ShowPartyPickerMessage::GetType::s_guard = ShowPartyPickerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0064DEE0_ShowPartyPickerMessage_InitType.cpp
// FUNCTION: 0x0064DEE0
void ShowPartyPickerMessage::InitType()
{
    if ((ShowPartyPickerMessage::GetType::s_guard & 1) == 0)
    {
        ShowPartyPickerMessage::GetType::s_guard = ShowPartyPickerMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x006533D0_ShowPartyPickerMessage_Clone.cpp
// FUNCTION: 0x006533D0
void *ShowPartyPickerMessage::Clone()
{
    return new ShowPartyPickerMessage(*this);
}

// From src/Messaging/0x00653520_ShowPartyPickerMessage_GetName.cpp
// FUNCTION: 0x00653520
void *ShowPartyPickerMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowPartyPickerMessage");
    return &s_name;
}

// From src/Messaging/0x007765B0_ShowPartyPickerMessage_Create.cpp
// FUNCTION: 0x007765B0
void *ShowPartyPickerMessage::Create()
{
    return new ShowPartyPickerMessage();
}

// The implicit destructor (a jump to Message's); the linker folds every message class's copy into this one.
// FUNCTION: 0x0064DF40 ShowPartyPickerMessage::~ShowPartyPickerMessage

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ShowPartyPickerMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ShowPartyPickerMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowPartyPickerMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowPartyPickerMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ShowPartyPickerMessage::vf20(int,int,int,int)
{}
