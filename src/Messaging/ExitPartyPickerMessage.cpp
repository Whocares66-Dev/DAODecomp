#include "ExitPartyPickerMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ExitPartyPickerMessage::s_classInfo = {-1, 0};
unsigned int ExitPartyPickerMessage::GetType::s_guard;

// From src/Messaging/0x007797D0_ExitPartyPickerMessage_Create.cpp
// FUNCTION: 0x007797D0
void *ExitPartyPickerMessage::Create()
{
    return new ExitPartyPickerMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ExitPartyPickerMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ExitPartyPickerMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ExitPartyPickerMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ExitPartyPickerMessage::vf20(int,int,int,int)
{}
