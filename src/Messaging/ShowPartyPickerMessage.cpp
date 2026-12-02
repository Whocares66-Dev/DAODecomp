#include "ShowPartyPickerMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ShowPartyPickerMessage::s_classInfo = {-1, 0};
unsigned int ShowPartyPickerMessage::GetType::s_guard;

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C34A98;

// From src/Messaging/0x0064DEA0_ShowPartyPickerMessage_GetType.cpp
// FUNCTION: 0x0064DEA0
void *ShowPartyPickerMessage::GetType()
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

// From src/Messaging/0x0064DEE0_ShowPartyPickerMessage_InitType.cpp
// FUNCTION: 0x0064DEE0
void ShowPartyPickerMessage::InitType()
{
    if ((DAT_00C34A98 & 1) == 0)
    {
        DAT_00C34A98 = DAT_00C34A98 | 1;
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
