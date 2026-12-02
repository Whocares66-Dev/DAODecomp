#include "MarkAllCodexAsReadMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo MarkAllCodexAsReadMessage::s_classInfo = {-1, 0};
unsigned int MarkAllCodexAsReadMessage::GetType::s_guard;

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C35B20;

// From src/Messaging/0x007746C0_MarkAllCodexAsReadMessage_GetType.cpp
// FUNCTION: 0x007746C0
void *MarkAllCodexAsReadMessage::GetType()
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

// From src/Messaging/0x00774700_MarkAllCodexAsReadMessage_InitType.cpp
// FUNCTION: 0x00774700
void MarkAllCodexAsReadMessage::InitType()
{
    if ((DAT_00C35B20 & 1) == 0)
    {
        DAT_00C35B20 = DAT_00C35B20 | 1;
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

// From src/Messaging/0x00776AE0_MarkAllCodexAsReadMessage_Create.cpp
// FUNCTION: 0x00776AE0
void *MarkAllCodexAsReadMessage::Create()
{
    return new MarkAllCodexAsReadMessage();
}

// From src/Messaging/0x0077DEE0_MarkAllCodexAsReadMessage_Clone.cpp
// FUNCTION: 0x0077DEE0
void *MarkAllCodexAsReadMessage::Clone()
{
    return new MarkAllCodexAsReadMessage(*this);
}

// From src/Messaging/0x0077DF50_MarkAllCodexAsReadMessage_GetName.cpp
// FUNCTION: 0x0077DF50
void *MarkAllCodexAsReadMessage::GetName()
{
    static ECBase::ECString s_name(L"MarkAllCodexAsReadMessage");
    return &s_name;
}
