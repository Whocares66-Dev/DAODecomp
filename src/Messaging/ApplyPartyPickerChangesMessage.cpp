#include "ApplyPartyPickerChangesMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ApplyPartyPickerChangesMessage::s_classInfo = {-1, 0};
unsigned int ApplyPartyPickerChangesMessage::GetType::s_guard;

// From src/Messaging/0x00774410_ApplyPartyPickerChangesMessage_GetType.cpp
// FUNCTION: 0x00774410
void *ApplyPartyPickerChangesMessage::GetType()
{
    if ((ApplyPartyPickerChangesMessage::GetType::s_guard & 1) == 0)
    {
        ApplyPartyPickerChangesMessage::GetType::s_guard = ApplyPartyPickerChangesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774450_ApplyPartyPickerChangesMessage_InitType.cpp
// FUNCTION: 0x00774450
void ApplyPartyPickerChangesMessage::InitType()
{
    if ((ApplyPartyPickerChangesMessage::GetType::s_guard & 1) == 0)
    {
        ApplyPartyPickerChangesMessage::GetType::s_guard = ApplyPartyPickerChangesMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x007768B0_ApplyPartyPickerChangesMessage_Create.cpp
// FUNCTION: 0x007768B0
void *ApplyPartyPickerChangesMessage::Create()
{
    return new ApplyPartyPickerChangesMessage();
}

// From src/Messaging/0x0077DC40_ApplyPartyPickerChangesMessage_Clone.cpp
// FUNCTION: 0x0077DC40
void *ApplyPartyPickerChangesMessage::Clone()
{
    return new ApplyPartyPickerChangesMessage(*this);
}

// From src/Messaging/0x0077DCB0_ApplyPartyPickerChangesMessage_GetName.cpp
// FUNCTION: 0x0077DCB0
void *ApplyPartyPickerChangesMessage::GetName()
{
    static ECBase::ECString s_name(L"ApplyPartyPickerChangesMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ApplyPartyPickerChangesMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ApplyPartyPickerChangesMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ApplyPartyPickerChangesMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ApplyPartyPickerChangesMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ApplyPartyPickerChangesMessage::vf20(int,int,int,int)
{}
