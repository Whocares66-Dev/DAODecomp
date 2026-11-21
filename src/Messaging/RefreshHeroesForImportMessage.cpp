#include "../../include/RefreshHeroesForImportMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x006CB470_RefreshHeroesForImportMessage_GetType.cpp
// FUNCTION: 0x006CB470
void* RefreshHeroesForImportMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773390_RefreshHeroesForImportMessage_InitType.cpp
// FUNCTION: 0x00773390
void * RefreshHeroesForImportMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1 && (DAT_00C1D264 & 1) == 0) {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00777E60_RefreshHeroesForImportMessage_Create.cpp
// FUNCTION: 0x00777E60
void * RefreshHeroesForImportMessage::Create()
{
    return new RefreshHeroesForImportMessage();
}

// From src/Messaging/0x0077C3A0_RefreshHeroesForImportMessage_Clone.cpp
// FUNCTION: 0x0077C3A0
void * RefreshHeroesForImportMessage::Clone()
{
    return new RefreshHeroesForImportMessage(*this);
}

// From src/Messaging/0x0077C410_RefreshHeroesForImportMessage_GetName.cpp
// FUNCTION: 0x0077C410
void * RefreshHeroesForImportMessage::GetName()
{
    static std::wstring s_name(L"RefreshHeroesForImportMessage");
    return &s_name;
}
