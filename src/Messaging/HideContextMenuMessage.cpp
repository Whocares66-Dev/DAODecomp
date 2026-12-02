#include "HideContextMenuMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo HideContextMenuMessage::s_classInfo = {-1, 0};

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C331FC;

// From src/Messaging/0x00773A90_HideContextMenuMessage_GetType.cpp
// FUNCTION: 0x00773A90
void *HideContextMenuMessage::GetType()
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

// From src/Messaging/0x00773AD0_HideContextMenuMessage_InitType.cpp
// FUNCTION: 0x00773AD0
void HideContextMenuMessage::InitType()
{
    if ((DAT_00C331FC & 1) == 0)
    {
        DAT_00C331FC = DAT_00C331FC | 1;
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

// From src/Messaging/0x00778530_HideContextMenuMessage_Create.cpp
// FUNCTION: 0x00778530
void *HideContextMenuMessage::Create()
{
    return new HideContextMenuMessage();
}

// From src/Messaging/0x0077CF10_HideContextMenuMessage_Clone.cpp
// FUNCTION: 0x0077CF10
void *HideContextMenuMessage::Clone()
{
    return new HideContextMenuMessage(*this);
}

// From src/Messaging/0x0077CF80_HideContextMenuMessage_GetName.cpp
// FUNCTION: 0x0077CF80
void *HideContextMenuMessage::GetName()
{
    static ECBase::ECString s_name(L"HideContextMenuMessage");
    return &s_name;
}
