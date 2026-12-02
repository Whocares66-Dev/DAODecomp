#include "UnselectPartyMemberMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo UnselectPartyMemberMessage::s_classInfo = {-1, 0};
unsigned int UnselectPartyMemberMessage::GetType::s_guard;

class MessageStream
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void ReadField(void *field);
};

// From src/Messaging/0x00765590_UnselectPartyMemberMessage_GetType.cpp
// FUNCTION: 0x00765590
void *UnselectPartyMemberMessage::GetType()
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

// From src/Messaging/0x007655D0_UnselectPartyMemberMessage_InitType.cpp
// FUNCTION: 0x007655D0
void UnselectPartyMemberMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00765630_UnselectPartyMemberMessage_Read.cpp
// FUNCTION: 0x00765630
void UnselectPartyMemberMessage::Read(void *stream)
{
    ((MessageStream *)stream)->ReadField(&field4);
}

// From src/Messaging/0x00765B10_UnselectPartyMemberMessage_Clone.cpp
// FUNCTION: 0x00765B10
void *UnselectPartyMemberMessage::Clone()
{
    return new UnselectPartyMemberMessage(*this);
}

// From src/Messaging/0x00765B80_UnselectPartyMemberMessage_GetName.cpp
// FUNCTION: 0x00765B80
void *UnselectPartyMemberMessage::GetName()
{
    static ECBase::ECString s_name(L"UnselectPartyMemberMessage");
    return &s_name;
}

// From src/Messaging/0x00779830_UnselectPartyMemberMessage_Create.cpp
// FUNCTION: 0x00779830
void *UnselectPartyMemberMessage::Create()
{
    return new UnselectPartyMemberMessage();
}
