#include "HideFloatyMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo HideFloatyMessage::s_classInfo = {-1, 0};
unsigned int HideFloatyMessage::GetType::s_guard;

// From src/Messaging/0x00778CE0_HideFloatyMessage_Create.cpp
// FUNCTION: 0x00778CE0
void *HideFloatyMessage::Create()
{
    return new HideFloatyMessage();
}

// From src/Messaging/0x0077ECE0_HideFloatyMessage_Clone.cpp
// FUNCTION: 0x0077ECE0
void *HideFloatyMessage::Clone()
{
    return new HideFloatyMessage(*this);
}

// From src/Messaging/0x0077ED50_HideFloatyMessage_GetName.cpp
// FUNCTION: 0x0077ED50
void *HideFloatyMessage::GetName()
{
    static ECBase::ECString s_name(L"HideFloatyMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void HideFloatyMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void HideFloatyMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideFloatyMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void HideFloatyMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void HideFloatyMessage::vf20(int,int,int,int)
{}
