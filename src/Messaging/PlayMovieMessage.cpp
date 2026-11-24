#include "../../include/PlayMovieMessage.h"
#include "ECBase/ECString.h"

// From src/Messaging/0x0051B000_PlayMovieMessage_PlayMovieMessage.cpp
// FUNCTION: 0x0051B000
PlayMovieMessage::PlayMovieMessage(const std::wstring& text) : Messages::Message(), movieName(text)
{
}

// From src/Messaging/0x0051B060_PlayMovieMessage_PlayMovieMessage_constPlayMovieMessage.cpp
// FUNCTION: 0x0051B060
PlayMovieMessage::PlayMovieMessage(const PlayMovieMessage& other) : Messages::Message(other), movieName(other.movieName)
{
}

// From src/Messaging/0x0051C890_PlayMovieMessage_GetType.cpp
// FUNCTION: 0x0051C890
void * PlayMovieMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0051C8C0_PlayMovieMessage_Clone.cpp
// FUNCTION: 0x0051C8C0
void * PlayMovieMessage::Clone()
{
    return new PlayMovieMessage(*this);
}

// From src/Messaging/0x0051C930_PlayMovieMessage_InitType.cpp
// FUNCTION: 0x0051C930
void * PlayMovieMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void *)0x1;
}

// From src/Messaging/0x0051C950_PlayMovieMessage_GetName.cpp
// FUNCTION: 0x0051C950
void * PlayMovieMessage::GetName()
{
    static ECBase::ECString s_name(L"PlayMovieMessage");
    return &s_name;
}
