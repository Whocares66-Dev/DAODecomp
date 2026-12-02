#include "PartyPlotItemsChangedMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo PartyPlotItemsChangedMessage::s_classInfo = {-1, 0};
unsigned int PartyPlotItemsChangedMessage::GetType::s_guard;

int __cdecl atexit(void(__cdecl *func)(void));

void __cdecl FUN_00ad7850();

// From src/Messaging/0x00730730_PartyPlotItemsChangedMessage_Create.cpp
// FUNCTION: 0x00730730
void *PartyPlotItemsChangedMessage::Create()
{
    return new PartyPlotItemsChangedMessage();
}

// From src/Messaging/0x007309D0_PartyPlotItemsChangedMessage_GetType.cpp
// FUNCTION: 0x007309D0
void *PartyPlotItemsChangedMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00730A00_PartyPlotItemsChangedMessage_Clone.cpp
// FUNCTION: 0x00730A00
void *PartyPlotItemsChangedMessage::Clone()
{
    return new PartyPlotItemsChangedMessage(*this);
}

// From src/Messaging/0x00730A70_PartyPlotItemsChangedMessage_InitType.cpp
// FUNCTION: 0x00730A70
void PartyPlotItemsChangedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00730A90_PartyPlotItemsChangedMessage_GetName.cpp
// FUNCTION: 0x00730A90
void *PartyPlotItemsChangedMessage::GetName()
{
    static ECBase::ECString s_name(L"PartyPlotItemsChangedMessage");
    return &s_name;
}
