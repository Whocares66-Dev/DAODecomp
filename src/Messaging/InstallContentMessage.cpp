#include "../../include/InstallContentMessage.h"

namespace Messages {
extern int s_classInfo[1];
}

struct ClassInfoStub {
    void *parent;

};

extern unsigned int DAT_00C2B404;

extern ClassInfoStub DAT_00BF3EC8;

extern ClassInfoStub DAT_00BF0C2C;

extern int DAT_00BF3EC4[1];

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t *s);
    ~wstring();
};
}

// From src/Messaging/0x004B26B0_InstallContentMessage_GetType.cpp
// FUNCTION: 0x004B26B0
void * InstallContentMessage::GetType()
{
    if ((DAT_00C2B404 & 1) == 0) {
        DAT_00C2B404 = DAT_00C2B404 | 1;
        DAT_00BF3EC8.parent = &DAT_00BF0C2C;
    }
    return &DAT_00BF3EC4;
}

// From src/Messaging/0x004B26E0_InstallContentMessage_InitType.cpp
// FUNCTION: 0x004B26E0
void * InstallContentMessage::InitType()
{
    if ((DAT_00C2B404 & 1) == 0) {
        DAT_00C2B404 = DAT_00C2B404 | 1;
        DAT_00BF3EC8.parent = &DAT_00BF0C2C;
    }
    return (void *)0x1;
}

// From src/Messaging/0x004B2FC0_InstallContentMessage_Create.cpp
// FUNCTION: 0x004B2FC0
void * InstallContentMessage::Create()
{
    return new InstallContentMessage();
}

// From src/Messaging/0x004B36B0_InstallContentMessage_Clone.cpp
// FUNCTION: 0x004B36B0
void * InstallContentMessage::Clone()
{
    return new InstallContentMessage(*this);
}

// From src/Messaging/0x004B3720_InstallContentMessage_GetName.cpp
// FUNCTION: 0x004B3720
void * InstallContentMessage::GetName()
{
    static std::wstring s_name(L"InstallContentMessage");
    return (void *)&s_name;
}
