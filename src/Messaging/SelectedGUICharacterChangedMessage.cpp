#include "SelectedGUICharacterChangedMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SelectedGUICharacterChangedMessage::s_classInfo = {-1, 0};
unsigned int SelectedGUICharacterChangedMessage::GetType::s_guard;

// From src/Messaging/0x007307F0_SelectedGUICharacterChangedMessage_Create.cpp
// FUNCTION: 0x007307F0
void *SelectedGUICharacterChangedMessage::Create()
{
    return new SelectedGUICharacterChangedMessage();
}

// From src/Messaging/0x00730E90_SelectedGUICharacterChangedMessage_GetType.cpp
// FUNCTION: 0x00730E90
void *SelectedGUICharacterChangedMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00730EC0_SelectedGUICharacterChangedMessage_Clone.cpp
// FUNCTION: 0x00730EC0
void *SelectedGUICharacterChangedMessage::Clone()
{
    return new SelectedGUICharacterChangedMessage(*this);
}

// From src/Messaging/0x00730F30_SelectedGUICharacterChangedMessage_InitType.cpp
// FUNCTION: 0x00730F30
void SelectedGUICharacterChangedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00730F50_SelectedGUICharacterChangedMessage_GetName.cpp
// FUNCTION: 0x00730F50
void *SelectedGUICharacterChangedMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectedGUICharacterChangedMessage");
    return &s_name;
}
