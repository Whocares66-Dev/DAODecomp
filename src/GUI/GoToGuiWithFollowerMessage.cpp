#include "PCH/GUIPCH.h"
#include "GUI/GoToGuiWithFollowerMessage.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"

Messages::ClassInfo GUI::GoToGuiWithFollowerMessage::s_classInfo = {-1, 0};
unsigned int GUI::GoToGuiWithFollowerMessage::GetType::s_guard;

// FUNCTION: 0x00609720
void *GUI::GoToGuiWithFollowerMessage::GetType()
{
    if ((GUI::GoToGuiWithFollowerMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GoToGuiWithFollowerMessage::GetType::s_guard = GUI::GoToGuiWithFollowerMessage::GetType::s_guard | 1;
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

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GUI::GoToGuiWithFollowerMessage::vf0C()
{
}
