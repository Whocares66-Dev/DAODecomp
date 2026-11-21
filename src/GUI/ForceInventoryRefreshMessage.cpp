#include "../../include/GUI/ForceInventoryRefreshMessage.h"

namespace Messages {
extern int s_classInfo[1];
}

struct ClassInfoStub {
    void *parent;
};

extern unsigned int DAT_00C33210;

extern ClassInfoStub DAT_00BFB478;

extern ClassInfoStub DAT_00BF0C2C;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/GUI/0x00606EC0_GUI_ForceInventoryRefreshMessage_GetType.cpp
// FUNCTION: 0x00606EC0
void * GUI::ForceInventoryRefreshMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        GUI::ForceInventoryRefreshMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &GUI::ForceInventoryRefreshMessage::s_classInfo;
}

// From src/GUI/0x00606EF0_GUI_ForceInventoryRefreshMessage_InitType.cpp
// FUNCTION: 0x00606EF0
void * GUI::ForceInventoryRefreshMessage::InitType()
{
    if ((DAT_00C33210 & 1) == 0) {
        DAT_00C33210 = DAT_00C33210 | 1;
        DAT_00BFB478.parent = &DAT_00BF0C2C;
    }
    return (void *)0x1;
}

// From src/GUI/0x00607FF0_GUI_ForceInventoryRefreshMessage_CreateDefault.cpp
// FUNCTION: 0x00607FF0
void* GUI::ForceInventoryRefreshMessage::CreateDefault()
{
    return new GUI::ForceInventoryRefreshMessage();
}

// From src/GUI/0x0060BF40_GUI_ForceInventoryRefreshMessage_Clone.cpp
// FUNCTION: 0x0060BF40
void * GUI::ForceInventoryRefreshMessage::Clone()
{
    return new GUI::ForceInventoryRefreshMessage(*this);
}

// From src/GUI/0x0060BFB0_GUI_ForceInventoryRefreshMessage_GetName.cpp
// FUNCTION: 0x0060BFB0
void* GUI::ForceInventoryRefreshMessage::GetName()
{
    static std::wstring s_name(L"ForceInventoryRefreshMessage");
    return &s_name;
}
