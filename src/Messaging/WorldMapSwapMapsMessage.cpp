#include "../../include/WorldMapSwapMapsMessage.h"

extern unsigned int DAT_00C1D264;

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x006FFDE0_WorldMapSwapMapsMessage_GetType.cpp
// FUNCTION: 0x006FFDE0
void* WorldMapSwapMapsMessage::GetType()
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

// From src/Messaging/0x006FFE20_WorldMapSwapMapsMessage_InitType.cpp
// FUNCTION: 0x006FFE20
void* WorldMapSwapMapsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (((int)s_classInfo.name == -1) && ((DAT_00C1D264 & 1) == 0)) {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00700410_WorldMapSwapMapsMessage_Clone.cpp
// FUNCTION: 0x00700410
void* WorldMapSwapMapsMessage::Clone()
{
    return new WorldMapSwapMapsMessage(*this);
}

// From src/Messaging/0x00700480_WorldMapSwapMapsMessage_GetName.cpp
// FUNCTION: 0x00700480
void* WorldMapSwapMapsMessage::GetName()
{
    static std::wstring s_name(L"WorldMapSwapMapsMessage");
    return &s_name;
}

// From src/Messaging/0x00776990_WorldMapSwapMapsMessage_Create.cpp
// FUNCTION: 0x00776990
Messages::Message* WorldMapSwapMapsMessage::Create()
{
    return new WorldMapSwapMapsMessage();
}
