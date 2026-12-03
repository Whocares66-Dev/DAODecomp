#include "FocusCameraOnObject.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo FocusCameraOnObject::s_classInfo = {-1, 0};
unsigned int FocusCameraOnObject::GetType::s_guard;

// From src/Messaging/0x0062EAB0_FocusCameraOnObject_GetType.cpp
// FUNCTION: 0x0062EAB0
void *FocusCameraOnObject::GetType()
{
    if ((FocusCameraOnObject::GetType::s_guard & 1) == 0)
    {
        FocusCameraOnObject::GetType::s_guard = FocusCameraOnObject::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0062EAF0_FocusCameraOnObject_InitType.cpp
// FUNCTION: 0x0062EAF0
void FocusCameraOnObject::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0062F110_FocusCameraOnObject_Clone.cpp
// FUNCTION: 0x0062F110
void *FocusCameraOnObject::Clone()
{
    return new FocusCameraOnObject(*this);
}

// From src/Messaging/0x0062F180_FocusCameraOnObject_GetName.cpp
// FUNCTION: 0x0062F180
void *FocusCameraOnObject::GetName()
{
    static ECBase::ECString s_name(L"FocusCameraOnObject");
    return &s_name;
}

// From src/Messaging/0x00776D80_FocusCameraOnObject_Create.cpp
// FUNCTION: 0x00776D80
void *FocusCameraOnObject::Create()
{
    return new FocusCameraOnObject();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void FocusCameraOnObject::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void FocusCameraOnObject::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void FocusCameraOnObject::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void FocusCameraOnObject::vf20(int,int,int,int)
{}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void FocusCameraOnObject::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&targetObjectId);
}
