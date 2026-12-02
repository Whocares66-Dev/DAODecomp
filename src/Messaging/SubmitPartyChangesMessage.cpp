#include "SubmitPartyChangesMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SubmitPartyChangesMessage::s_classInfo = {-1, 0};
unsigned int SubmitPartyChangesMessage::GetType::s_guard;

// From src/Messaging/0x007654B0_SubmitPartyChangesMessage_GetType.cpp
// FUNCTION: 0x007654B0
void *SubmitPartyChangesMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775E90_SubmitPartyChangesMessage_InitType.cpp
// FUNCTION: 0x00775E90
void SubmitPartyChangesMessage::InitType()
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
    if (s_classInfo.id == -1)
    {
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// From src/Messaging/0x00779770_SubmitPartyChangesMessage_Create.cpp
// FUNCTION: 0x00779770
Messages::Message *SubmitPartyChangesMessage::Create()
{
    return new SubmitPartyChangesMessage();
}

// From src/Messaging/0x0077FE80_SubmitPartyChangesMessage_Clone.cpp
// FUNCTION: 0x0077FE80
void *SubmitPartyChangesMessage::Clone()
{
    return new SubmitPartyChangesMessage(*this);
}

// From src/Messaging/0x0077FEF0_SubmitPartyChangesMessage_GetName.cpp
// FUNCTION: 0x0077FEF0
void *SubmitPartyChangesMessage::GetName()
{
    static ECBase::ECString s_name(L"SubmitPartyChangesMessage");
    return &s_name;
}
