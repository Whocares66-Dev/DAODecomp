#include "../../include/UpdatePortraitMessage.h"

namespace Messages {
extern int s_classInfo[1];
}

struct ClassInfoStub {
    void *parent;
};

extern unsigned int DAT_00C331BC;

extern ClassInfoStub DAT_00BFB274;

extern ClassInfoStub DAT_00BF0C2C;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00605D60_UpdatePortraitMessage_GetType.cpp
// FUNCTION: 0x00605D60
void * UpdatePortraitMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        UpdatePortraitMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &UpdatePortraitMessage::s_classInfo;
}

// From src/Messaging/0x00605D90_UpdatePortraitMessage_InitType.cpp
// FUNCTION: 0x00605D90
void * UpdatePortraitMessage::InitType()
{
    if ((DAT_00C331BC & 1) == 0) {
        DAT_00C331BC = DAT_00C331BC | 1;
        DAT_00BFB274.parent = &DAT_00BF0C2C;
    }
    return (void *)0x1;
}

// From src/Messaging/0x00607B70_UpdatePortraitMessage_Create.cpp
// FUNCTION: 0x00607B70
void * UpdatePortraitMessage::Create()
{
    return new UpdatePortraitMessage;
}

// From src/Messaging/0x0060A5A0_UpdatePortraitMessage_Clone.cpp
// FUNCTION: 0x0060A5A0
void * UpdatePortraitMessage::Clone()
{
    return new UpdatePortraitMessage(*this);
}

// From src/Messaging/0x0060A610_UpdatePortraitMessage_GetName.cpp
// FUNCTION: 0x0060A610
void * UpdatePortraitMessage::GetName()
{
    static std::wstring s_name(L"UpdatePortraitMessage");
    return &s_name;
}
