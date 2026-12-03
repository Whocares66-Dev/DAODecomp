#include "UpdateCountrySelectionMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo UpdateCountrySelectionMessage::s_classInfo = {-1, 0};
unsigned int UpdateCountrySelectionMessage::GetType::s_guard;

void FUN_00AD6940();

// From src/Messaging/0x00619740_UpdateCountrySelectionMessage_Create.cpp
// FUNCTION: 0x00619740
void *UpdateCountrySelectionMessage::Create()
{
    return new UpdateCountrySelectionMessage();
}

// From src/Messaging/0x0061A600_UpdateCountrySelectionMessage_GetType.cpp
// FUNCTION: 0x0061A600
void *UpdateCountrySelectionMessage::GetType()
{
    if ((UpdateCountrySelectionMessage::GetType::s_guard & 1) == 0)
    {
        UpdateCountrySelectionMessage::GetType::s_guard = UpdateCountrySelectionMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0061A630_UpdateCountrySelectionMessage_Clone.cpp
// FUNCTION: 0x0061A630
void *UpdateCountrySelectionMessage::Clone()
{
    return new UpdateCountrySelectionMessage(*this);
}

// From src/Messaging/0x0061A6A0_UpdateCountrySelectionMessage_InitType.cpp
// FUNCTION: 0x0061A6A0
void UpdateCountrySelectionMessage::InitType()
{
    if ((UpdateCountrySelectionMessage::GetType::s_guard & 1) == 0)
    {
        UpdateCountrySelectionMessage::GetType::s_guard = UpdateCountrySelectionMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0061A6C0_UpdateCountrySelectionMessage_GetName.cpp
// FUNCTION: 0x0061A6C0
void *UpdateCountrySelectionMessage::GetName()
{
    static ECBase::ECString s_name(L"UpdateCountrySelectionMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void UpdateCountrySelectionMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&countryIndex);
}
