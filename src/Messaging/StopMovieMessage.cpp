#include "../../include/StopMovieMessage.h"

void* operator_new(unsigned int size);

// From src/Messaging/0x0051B130_StopMovieMessage_StopMovieMessage.cpp
// FUNCTION: 0x0051B130
StopMovieMessage::StopMovieMessage(const std::wstring& source) : Messages::Message(), text(source)
{
}

// From src/Messaging/0x0051B190_StopMovieMessage_StopMovieMessage_constStopMovieMessage.cpp
// FUNCTION: 0x0051B190
StopMovieMessage::StopMovieMessage(const StopMovieMessage& source) : Messages::Message(source), text(source.text)
{
}

// From src/Messaging/0x0051C9E0_StopMovieMessage_GetType.cpp
// FUNCTION: 0x0051C9E0
void * StopMovieMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0051CA10_StopMovieMessage_Clone.cpp
// FUNCTION: 0x0051CA10
void * StopMovieMessage::Clone()
{
    return new StopMovieMessage(*this);
}

// From src/Messaging/0x0051CA80_StopMovieMessage_InitType.cpp
// FUNCTION: 0x0051CA80
void * StopMovieMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void *)0x1;
}

// From src/Messaging/0x0051CAA0_StopMovieMessage_GetName.cpp
// FUNCTION: 0x0051CAA0
void * StopMovieMessage::GetName()
{
    static std::wstring s_name(L"StopMovieMessage");
    return &s_name;
}
