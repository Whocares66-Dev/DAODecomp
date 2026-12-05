#include "PCH/GUIPCH.h"
#include "RefreshTacticsDataMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RefreshTacticsDataMessage::s_classInfo = {-1, 0};
unsigned int RefreshTacticsDataMessage::GetType::s_guard;

extern "C" int __cdecl atexit(void(__cdecl *func)(void));

// From src/Messaging/0x007AC2A0_RefreshTacticsDataMessage_GetType.cpp
// FUNCTION: 0x007AC2A0
void *RefreshTacticsDataMessage::GetType()
{
    if ((RefreshTacticsDataMessage::GetType::s_guard & 1) == 0)
    {
        RefreshTacticsDataMessage::GetType::s_guard = RefreshTacticsDataMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007AC2E0_RefreshTacticsDataMessage_InitType.cpp
// FUNCTION: 0x007AC2E0
void RefreshTacticsDataMessage::InitType()
{
    if ((RefreshTacticsDataMessage::GetType::s_guard & 1) == 0)
    {
        RefreshTacticsDataMessage::GetType::s_guard = RefreshTacticsDataMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x007ACAE0_RefreshTacticsDataMessage_Clone.cpp
// FUNCTION: 0x007ACAE0
void *RefreshTacticsDataMessage::Clone()
{
    return new RefreshTacticsDataMessage(*this);
}

// From src/Messaging/0x007ACB50_RefreshTacticsDataMessage_GetName.cpp
// FUNCTION: 0x007ACB50
void *RefreshTacticsDataMessage::GetName()
{
    static ECBase::ECString s_name(L"RefreshTacticsDataMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RefreshTacticsDataMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RefreshTacticsDataMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RefreshTacticsDataMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void RefreshTacticsDataMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void RefreshTacticsDataMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&readItemTemplateFallback);
}
