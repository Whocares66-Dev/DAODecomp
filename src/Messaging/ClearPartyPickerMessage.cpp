#include "ClearPartyPickerMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ClearPartyPickerMessage::s_classInfo = {-1, 0};
unsigned int ClearPartyPickerMessage::GetType::s_guard;

// From src/Messaging/0x007798B0_ClearPartyPickerMessage_Create.cpp
// FUNCTION: 0x007798B0
void *ClearPartyPickerMessage::Create()
{
    return new ClearPartyPickerMessage();
}

// From src/Messaging/0x0077FF60_ClearPartyPickerMessage_Clone.cpp
// FUNCTION: 0x0077FF60
void *ClearPartyPickerMessage::Clone()
{
    return new ClearPartyPickerMessage(*this);
}

// From src/Messaging/0x0077FFD0_ClearPartyPickerMessage_GetName.cpp
// FUNCTION: 0x0077FFD0
void *ClearPartyPickerMessage::GetName()
{
    static ECBase::ECString s_name(L"ClearPartyPickerMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ClearPartyPickerMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ClearPartyPickerMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ClearPartyPickerMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ClearPartyPickerMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ClearPartyPickerMessage::vf20(int,int,int,int)
{}
