#include "DisplayInformationDialogMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo DisplayInformationDialogMessage::s_classInfo = {-1, 0};
unsigned int DisplayInformationDialogMessage::GetType::s_guard;

// From src/Messaging/0x004B2700_DisplayInformationDialogMessage_GetType.cpp
// FUNCTION: 0x004B2700
void *DisplayInformationDialogMessage::GetType()
{
    static int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard |= 1;
        DisplayInformationDialogMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &DisplayInformationDialogMessage::s_classInfo;
}

// From src/Messaging/0x004B2730_DisplayInformationDialogMessage_InitType.cpp
// FUNCTION: 0x004B2730
void DisplayInformationDialogMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x004B3040_DisplayInformationDialogMessage_Create.cpp
// FUNCTION: 0x004B3040
void *DisplayInformationDialogMessage::Create()
{
    return new DisplayInformationDialogMessage();
}

// From src/Messaging/0x004B3790_DisplayInformationDialogMessage_Clone.cpp
// FUNCTION: 0x004B3790
void *DisplayInformationDialogMessage::Clone()
{
    return new DisplayInformationDialogMessage(*this);
}

// From src/Messaging/0x004B3800_DisplayInformationDialogMessage_GetName.cpp
// FUNCTION: 0x004B3800
void *DisplayInformationDialogMessage::GetName()
{
    static ECBase::ECString s_name(L"DisplayInformationDialogMessage");
    return &s_name;
}
