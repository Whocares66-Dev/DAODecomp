// The original translation unit of the object 0x00619550..0x00619C80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "DoLoginMessage.h"
#include "ECBase/ECString.h"
#include "DoLogoutMessage.h"
#include "DoCancelLoginMessage.h"
#include "ErrorResultMessage.h"
#include "VC8StringOperations.h"
#include "BeginAccountCreationFlowMessage.h"
#include "UpdateCountrySelectionMessage.h"
#include "Messages/DataStream.h"
#include "UpdateLanguageSelectionMessage.h"
#include "DoCreateAccountMessage.h"
#include "CancelAccountCreationMessage.h"
#include "ViewTOSMessage.h"
#include "CancelTOSMessage.h"
#include "AcceptTOSMessage.h"
#include "HandleOptionChangesMessage.h"
#include "SetForwardingIdMessage.h"

Messages::ClassInfo DoLoginMessage::s_classInfo = {-1, 0};

unsigned int DoLoginMessage::GetType::s_guard;

void FUN_00AD6940();

// From src/Messaging/0x00619550_DoLoginMessage_Create.cpp
// FUNCTION: 0x00619550
void *__cdecl DoLoginMessage::Create()
{
    return new DoLoginMessage();
}

// From src/Messaging/0x006195B0_DoLogoutMessage_Create.cpp
// FUNCTION: 0x006195B0
void *DoLogoutMessage::Create()
{
    return new DoLogoutMessage;
}

// From src/Messaging/0x00619610_DoCancelLoginMessage_Create.cpp
// FUNCTION: 0x00619610
void *__cdecl DoCancelLoginMessage::Create()
{
    return new DoCancelLoginMessage();
}

// From src/Messaging/0x00619670_ErrorResultMessage_Create.cpp
// FUNCTION: 0x00619670
void *ErrorResultMessage::Create()
{
    return new ErrorResultMessage();
}

// From src/Messaging/0x006196E0_BeginAccountCreationFlowMessage_Create.cpp
// FUNCTION: 0x006196E0
void *__cdecl BeginAccountCreationFlowMessage::Create()
{
    return new BeginAccountCreationFlowMessage();
}

// From src/Messaging/0x00619740_UpdateCountrySelectionMessage_Create.cpp
// FUNCTION: 0x00619740
void *UpdateCountrySelectionMessage::Create()
{
    return new UpdateCountrySelectionMessage();
}

// From src/Messaging/0x006197C0_UpdateLanguageSelectionMessage_Create.cpp
// FUNCTION: 0x006197C0
void *UpdateLanguageSelectionMessage::Create()
{
    return new UpdateLanguageSelectionMessage();
}

// From src/Messaging/0x00619840_DoCreateAccountMessage_Create.cpp
// FUNCTION: 0x00619840
Messages::Message *DoCreateAccountMessage::Create()
{
    return new DoCreateAccountMessage();
}

// From src/Messaging/0x006198A0_CancelAccountCreationMessage_Create.cpp
// FUNCTION: 0x006198A0
void *CancelAccountCreationMessage::Create()
{
    return new CancelAccountCreationMessage();
}

// From src/Messaging/0x00619900_ViewTOSMessage_Create.cpp
// FUNCTION: 0x00619900
void *__cdecl ViewTOSMessage::Create()
{
    return new ViewTOSMessage();
}

// From src/Messaging/0x00619960_CancelTOSMessage_Create.cpp
// FUNCTION: 0x00619960
void *CancelTOSMessage::Create()
{
    return new CancelTOSMessage();
}

// From src/Messaging/0x006199C0_AcceptTOSMessage_Create.cpp
// FUNCTION: 0x006199C0
void *AcceptTOSMessage::Create()
{
    return new AcceptTOSMessage();
}

// From src/Messaging/0x00619A20_HandleOptionChangesMessage_Create.cpp
// FUNCTION: 0x00619A20
Messages::Message *HandleOptionChangesMessage::Create()
{
    return new HandleOptionChangesMessage();
}

// From src/Messaging/0x00619A80_SetForwardingIdMessage_Create.cpp
// FUNCTION: 0x00619A80
void *SetForwardingIdMessage::Create()
{
    return new SetForwardingIdMessage();
}

// From src/Messaging/0x00619B50_DoLoginMessage_GetType.cpp
// FUNCTION: 0x00619B50
void *DoLoginMessage::GetType()
{
    if ((DoLoginMessage::GetType::s_guard & 1) == 0)
    {
        DoLoginMessage::GetType::s_guard = DoLoginMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00619B80_DoLoginMessage_Clone.cpp
// FUNCTION: 0x00619B80
void *DoLoginMessage::Clone()
{
    return new DoLoginMessage(*this);
}

// From src/Messaging/0x00619BF0_DoLoginMessage_InitType.cpp
// FUNCTION: 0x00619BF0
void DoLoginMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00619C10_DoLoginMessage_GetName.cpp
// FUNCTION: 0x00619C10
void *DoLoginMessage::GetName()
{
    static ECBase::ECString s_name(L"DoLoginMessage");
    return &s_name;
}
