#include "SaveKeyFrameMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SaveKeyFrameMessage::s_classInfo = {-1, 0};
unsigned int SaveKeyFrameMessage::GetType::s_guard;

// From src/Messaging/0x00773290_SaveKeyFrameMessage_GetType.cpp
// FUNCTION: 0x00773290
void *SaveKeyFrameMessage::GetType()
{
    if ((SaveKeyFrameMessage::GetType::s_guard & 1) == 0)
    {
        SaveKeyFrameMessage::GetType::s_guard = SaveKeyFrameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007732D0_SaveKeyFrameMessage_InitType.cpp
// FUNCTION: 0x007732D0
void SaveKeyFrameMessage::InitType()
{
    if ((SaveKeyFrameMessage::GetType::s_guard & 1) == 0)
    {
        SaveKeyFrameMessage::GetType::s_guard = SaveKeyFrameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00777DA0_SaveKeyFrameMessage_Create.cpp
// FUNCTION: 0x00777DA0
SaveKeyFrameMessage *SaveKeyFrameMessage::Create()
{
    return new SaveKeyFrameMessage();
}

// From src/Messaging/0x0077C1E0_SaveKeyFrameMessage_Clone.cpp
// FUNCTION: 0x0077C1E0
void *SaveKeyFrameMessage::Clone()
{
    return new SaveKeyFrameMessage(*this);
}

// From src/Messaging/0x0077C250_SaveKeyFrameMessage_GetName.cpp
// FUNCTION: 0x0077C250
void *SaveKeyFrameMessage::GetName()
{
    static ECBase::ECString s_name(L"SaveKeyFrameMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SaveKeyFrameMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SaveKeyFrameMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SaveKeyFrameMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SaveKeyFrameMessage::vf20(int,int,int,int)
{}
