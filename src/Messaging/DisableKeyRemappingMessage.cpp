#include "DisableKeyRemappingMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo DisableKeyRemappingMessage::s_classInfo = {-1, 0};
unsigned int DisableKeyRemappingMessage::GetType::s_guard;

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C37AB0;

// From src/Messaging/0x00775DF0_DisableKeyRemappingMessage_GetType.cpp
// FUNCTION: 0x00775DF0
void *DisableKeyRemappingMessage::GetType()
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

// From src/Messaging/0x00775E30_DisableKeyRemappingMessage_InitType.cpp
// FUNCTION: 0x00775E30
void DisableKeyRemappingMessage::InitType()
{
    if ((DAT_00C37AB0 & 1) == 0)
    {
        DAT_00C37AB0 = DAT_00C37AB0 | 1;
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

// From src/Messaging/0x00779710_DisableKeyRemappingMessage_Create.cpp
// FUNCTION: 0x00779710
Messages::Message *DisableKeyRemappingMessage::Create()
{
    return new DisableKeyRemappingMessage();
}

// From src/Messaging/0x0077FDA0_DisableKeyRemappingMessage_Clone.cpp
// FUNCTION: 0x0077FDA0
void *DisableKeyRemappingMessage::Clone()
{
    return new DisableKeyRemappingMessage(*this);
}

// From src/Messaging/0x0077FE10_DisableKeyRemappingMessage_GetName.cpp
// FUNCTION: 0x0077FE10
void *DisableKeyRemappingMessage::GetName()
{
    static ECBase::ECString s_name(L"DisableKeyRemappingMessage");
    return &s_name;
}
