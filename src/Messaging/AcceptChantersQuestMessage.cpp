#include "../../include/AcceptChantersQuestMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C35B14;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x007742D0_AcceptChantersQuestMessage_GetType.cpp
// FUNCTION: 0x007742D0
void* AcceptChantersQuestMessage::GetType()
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

// From src/Messaging/0x00774310_AcceptChantersQuestMessage_InitType.cpp
// FUNCTION: 0x00774310
void * AcceptChantersQuestMessage::InitType()
{
    if ((DAT_00C35B14 & 1) == 0) {
        DAT_00C35B14 = DAT_00C35B14 | 1;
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

// From src/Messaging/0x007767D0_AcceptChantersQuestMessage_Create.cpp
// FUNCTION: 0x007767D0
void* AcceptChantersQuestMessage::Create()
{
    return new AcceptChantersQuestMessage();
}

// From src/Messaging/0x0077DA80_AcceptChantersQuestMessage_Clone.cpp
// FUNCTION: 0x0077DA80
void * AcceptChantersQuestMessage::Clone()
{
    return new AcceptChantersQuestMessage(*this);
}

// From src/Messaging/0x0077DAF0_AcceptChantersQuestMessage_GetName.cpp
// FUNCTION: 0x0077DAF0
void * AcceptChantersQuestMessage::GetName()
{
    static std::wstring s_name(L"AcceptChantersQuestMessage");
    return &s_name;
}
