#include "RightThumbstickMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RightThumbstickMessage::s_classInfo = {-1, 0};
unsigned int RightThumbstickMessage::GetType::s_guard;

// From src/Messaging/0x00779080_RightThumbstickMessage_Create.cpp
// FUNCTION: 0x00779080
Messages::Message *RightThumbstickMessage::Create()
{
    return new RightThumbstickMessage();
}

// From src/Messaging/0x0077F300_RightThumbstickMessage_Clone.cpp
// FUNCTION: 0x0077F300
void *RightThumbstickMessage::Clone()
{
    return new RightThumbstickMessage(*this);
}

// From src/Messaging/0x0077F370_RightThumbstickMessage_GetName.cpp
// FUNCTION: 0x0077F370
void *RightThumbstickMessage::GetName()
{
    static ECBase::ECString s_name(L"RightThumbstickMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RightThumbstickMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RightThumbstickMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RightThumbstickMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RightThumbstickMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void RightThumbstickMessage::vf20(int,int,int,int)
{}
