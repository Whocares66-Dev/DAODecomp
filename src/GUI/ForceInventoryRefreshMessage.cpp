#include "GUI/ForceInventoryRefreshMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::ForceInventoryRefreshMessage::s_classInfo = {-1, 0};
unsigned int GUI::ForceInventoryRefreshMessage::GetType::s_guard;

namespace Messages
{
extern int s_classInfo[1];
}

struct ClassInfoStub
{
    void *parent;
};

// From src/GUI/0x00606EC0_GUI_ForceInventoryRefreshMessage_GetType.cpp
// FUNCTION: 0x00606EC0
void *GUI::ForceInventoryRefreshMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        GUI::ForceInventoryRefreshMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &GUI::ForceInventoryRefreshMessage::s_classInfo;
}

// From src/GUI/0x00606EF0_GUI_ForceInventoryRefreshMessage_InitType.cpp
// FUNCTION: 0x00606EF0
void GUI::ForceInventoryRefreshMessage::InitType()
{
    if ((GUI::ForceInventoryRefreshMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ForceInventoryRefreshMessage::GetType::s_guard = GUI::ForceInventoryRefreshMessage::GetType::s_guard | 1;
        GUI::ForceInventoryRefreshMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00607FF0_GUI_ForceInventoryRefreshMessage_CreateDefault.cpp
// FUNCTION: 0x00607FF0
void *GUI::ForceInventoryRefreshMessage::Create()
{
    return new GUI::ForceInventoryRefreshMessage();
}

// From src/GUI/0x0060BF40_GUI_ForceInventoryRefreshMessage_Clone.cpp
// FUNCTION: 0x0060BF40
void *GUI::ForceInventoryRefreshMessage::Clone()
{
    return new GUI::ForceInventoryRefreshMessage(*this);
}

// From src/GUI/0x0060BFB0_GUI_ForceInventoryRefreshMessage_GetName.cpp
// FUNCTION: 0x0060BFB0
void *GUI::ForceInventoryRefreshMessage::GetName()
{
    static ECBase::ECString s_name(L"ForceInventoryRefreshMessage");
    return &s_name;
}
