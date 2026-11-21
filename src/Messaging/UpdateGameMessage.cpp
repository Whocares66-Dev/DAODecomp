#include "../../include/UpdateGameMessage.h"

extern int DAT_00C2B418;

extern void * DAT_00BF3FB8;

extern char DAT_00BF3FB4[];

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

int __cdecl atexit(void (__cdecl *func)(void));

// From src/Messaging/0x004B2840_UpdateGameMessage_GetType.cpp
// FUNCTION: 0x004B2840
void * UpdateGameMessage::GetType()
{
    if ((DAT_00C2B418 & 1) == 0) {
        DAT_00C2B418 |= 1;
        DAT_00BF3FB8 = &Messages::Message::s_classInfo;
    }
    return (void *)DAT_00BF3FB4;
}

// From src/Messaging/0x004B2870_UpdateGameMessage_InitType.cpp
// FUNCTION: 0x004B2870
void * UpdateGameMessage::InitType()
{
    if ((DAT_00C2B418 & 1) == 0) {
        DAT_00C2B418 |= 1;
        DAT_00BF3FB8 = &Messages::Message::s_classInfo;
    }
    return (void *)0x1;
}

// From src/Messaging/0x004B32A0_UpdateGameMessage_Create.cpp
// FUNCTION: 0x004B32A0
void * UpdateGameMessage::Create()
{
    return new UpdateGameMessage;
}

// From src/Messaging/0x004B3B10_UpdateGameMessage_Clone.cpp
// FUNCTION: 0x004B3B10
void * UpdateGameMessage::Clone()
{
    return new UpdateGameMessage(*this);
}

// From src/Messaging/0x004B3B80_UpdateGameMessage_GetName.cpp
// FUNCTION: 0x004B3B80
void * UpdateGameMessage::GetName()
{
    static std::wstring s_name(L"UpdateGameMessage");
    return &s_name;
}
