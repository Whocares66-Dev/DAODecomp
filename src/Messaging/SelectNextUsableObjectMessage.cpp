#include "SelectNextUsableObjectMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SelectNextUsableObjectMessage::s_classInfo = {-1, 0};
unsigned int SelectNextUsableObjectMessage::GetType::s_guard;

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C360D0;

// From src/Messaging/0x00772940_SelectNextUsableObjectMessage_GetType.cpp
// FUNCTION: 0x00772940
void *SelectNextUsableObjectMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0)
        {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772980_SelectNextUsableObjectMessage_InitType.cpp
// FUNCTION: 0x00772980
void SelectNextUsableObjectMessage::InitType()
{
    if ((DAT_00C360D0 & 1) == 0)
    {
        DAT_00C360D0 = DAT_00C360D0 | 1;
        if ((DAT_00C1D264 & 1) == 0)
        {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (DAT_00C1D264 & 1) == 0)
    {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00777460_SelectNextUsableObjectMessage_Create.cpp
// FUNCTION: 0x00777460
void *SelectNextUsableObjectMessage::Create()
{
    return new SelectNextUsableObjectMessage();
}

// From src/Messaging/0x0077B680_SelectNextUsableObjectMessage_Clone.cpp
// FUNCTION: 0x0077B680
void *SelectNextUsableObjectMessage::Clone()
{
    return new SelectNextUsableObjectMessage(*this);
}

// From src/Messaging/0x0077B6F0_SelectNextUsableObjectMessage_GetName.cpp
// FUNCTION: 0x0077B6F0
void *SelectNextUsableObjectMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectNextUsableObjectMessage");
    return &s_name;
}
