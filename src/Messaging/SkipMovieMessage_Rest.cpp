#include "SkipMovieMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SkipMovieMessage::s_classInfo = {-1, 0};
unsigned int SkipMovieMessage::GetType::s_guard;

// From src/Messaging/0x006DBEB0_SkipMovieMessage_GetType.cpp
// FUNCTION: 0x006DBEB0
void *SkipMovieMessage::GetType()
{
    if ((SkipMovieMessage::GetType::s_guard & 1) == 0)
    {
        SkipMovieMessage::GetType::s_guard = SkipMovieMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00778E80_SkipMovieMessage_Create.cpp
// FUNCTION: 0x00778E80
Messages::Message *SkipMovieMessage::Create()
{
    return new SkipMovieMessage();
}

// From src/Messaging/0x0077F060_SkipMovieMessage_Clone.cpp
// FUNCTION: 0x0077F060
void *SkipMovieMessage::Clone()
{
    return new SkipMovieMessage(*this);
}

// From src/Messaging/0x0077F0D0_SkipMovieMessage_GetName.cpp
// FUNCTION: 0x0077F0D0
void *SkipMovieMessage::GetName()
{
    static ECBase::ECString s_name(L"SkipMovieMessage");
    return &s_name;
}
