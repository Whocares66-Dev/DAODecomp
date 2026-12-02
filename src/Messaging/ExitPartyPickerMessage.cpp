#include "ExitPartyPickerMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ExitPartyPickerMessage::s_classInfo = {-1, 0};
unsigned int ExitPartyPickerMessage::GetType::s_guard;

extern unsigned int DAT_00C1D264;

// From src/Messaging/0x007797D0_ExitPartyPickerMessage_Create.cpp
// FUNCTION: 0x007797D0
void *ExitPartyPickerMessage::Create()
{
    return new ExitPartyPickerMessage();
}
