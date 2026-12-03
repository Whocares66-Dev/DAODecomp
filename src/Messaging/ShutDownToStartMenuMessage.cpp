#include "ShutDownToStartMenuMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ShutDownToStartMenuMessage::s_classInfo = {-1, 0};
unsigned int ShutDownToStartMenuMessage::GetType::s_guard;

// From src/Messaging/0x00778FC0_ShutDownToStartMenuMessage_Create.cpp
// FUNCTION: 0x00778FC0
void *ShutDownToStartMenuMessage::Create()
{
    return new ShutDownToStartMenuMessage();
}

// From src/Messaging/0x0077F140_ShutDownToStartMenuMessage_Clone.cpp
// FUNCTION: 0x0077F140
void *ShutDownToStartMenuMessage::Clone()
{
    return new ShutDownToStartMenuMessage(*this);
}

// From src/Messaging/0x0077F1B0_ShutDownToStartMenuMessage_GetName.cpp
// FUNCTION: 0x0077F1B0
void *ShutDownToStartMenuMessage::GetName()
{
    static ECBase::ECString s_name(L"ShutDownToStartMenuMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ShutDownToStartMenuMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShutDownToStartMenuMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShutDownToStartMenuMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ShutDownToStartMenuMessage::vf20(int,int,int,int)
{}
