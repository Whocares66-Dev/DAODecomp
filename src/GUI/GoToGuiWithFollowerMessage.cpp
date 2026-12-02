#include "GUI/GoToGuiWithFollowerMessage.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"

Messages::ClassInfo GUI::GoToGuiWithFollowerMessage::s_classInfo = {-1, 0};
unsigned int GUI::GoToGuiWithFollowerMessage::GetType::s_guard;

// FUNCTION: 0x00605B30
GUI::GoToGuiWithFollowerMessage::GoToGuiWithFollowerMessage()
{
    unk20 = 0;
}

// FUNCTION: 0x00605B90
GUI::GoToGuiWithFollowerMessage::GoToGuiWithFollowerMessage(const GoToGuiWithFollowerMessage &other)
    : Messages::Message(other), name(other.name)
{
    unk20 = other.unk20;
}

// FUNCTION: 0x00607770
void *GUI::GoToGuiWithFollowerMessage::Create()
{
    return new GoToGuiWithFollowerMessage();
}

// FUNCTION: 0x00609720
void *GUI::GoToGuiWithFollowerMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x00609750
void *GUI::GoToGuiWithFollowerMessage::Clone()
{
    return new GoToGuiWithFollowerMessage(*this);
}

// FUNCTION: 0x006097C0
void GUI::GoToGuiWithFollowerMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x006097E0
void *GUI::GoToGuiWithFollowerMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToGuiWithFollowerMessage");
    return &s_name;
}
