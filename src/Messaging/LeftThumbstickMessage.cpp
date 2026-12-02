#include "LeftThumbstickMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo LeftThumbstickMessage::s_classInfo = {-1, 0};

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C37AA4;

// From src/Messaging/0x007753F0_LeftThumbstickMessage_GetType.cpp
// FUNCTION: 0x007753F0
void *LeftThumbstickMessage::GetType()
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

// From src/Messaging/0x00775430_LeftThumbstickMessage_InitType.cpp
// FUNCTION: 0x00775430
void LeftThumbstickMessage::InitType()
{
    if ((DAT_00C37AA4 & 1) == 0)
    {
        DAT_00C37AA4 = DAT_00C37AA4 | 1;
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

// From src/Messaging/0x00779020_LeftThumbstickMessage_Create.cpp
// FUNCTION: 0x00779020
Messages::Message *LeftThumbstickMessage::Create()
{
    return new LeftThumbstickMessage();
}

// From src/Messaging/0x0077F220_LeftThumbstickMessage_Clone.cpp
// FUNCTION: 0x0077F220
void *LeftThumbstickMessage::Clone()
{
    return new LeftThumbstickMessage(*this);
}

// From src/Messaging/0x0077F290_LeftThumbstickMessage_GetName.cpp
// FUNCTION: 0x0077F290
void *LeftThumbstickMessage::GetName()
{
    static ECBase::ECString s_name(L"LeftThumbstickMessage");
    return &s_name;
}
