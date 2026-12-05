// The original translation unit of the object 0x006058C0..0x00609210 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "Messages/DataStream.h"
#include "GUI/GoToQuestMessage.h"
#include "ECBase/ECString.h"

#include "GUI/GoToCodexMessage.h"

#include "GUI/GoToJournalPRCTabMessage.h"

#include "GUI/GoToGuiWithFollowerMessage.h"
#include "VC8StringOperations.h"

Messages::ClassInfo GUI::GoToQuestMessage::s_classInfo = {-1, 0};

unsigned int GUI::GoToQuestMessage::GetType::s_guard;

// From src/GUI/0x006058C0_GUI_GoToQuestMessage_GoToQuestMessage.cpp
// FUNCTION: 0x006058C0
GUI::GoToQuestMessage::GoToQuestMessage()
{
    flag = 0;
}

// From src/GUI/0x00605920_GUI_GoToQuestMessage_GoToQuestMessage.cpp
// FUNCTION: 0x00605920
GUI::GoToQuestMessage::GoToQuestMessage(const GoToQuestMessage &other)
    : Messages::Message(other), text(other.text), flag(other.flag)
{
}

// From src/GUI/0x00605990_GUI_GoToCodexMessage_GoToCodexMessage.cpp
// FUNCTION: 0x00605990
GUI::GoToCodexMessage::GoToCodexMessage() : Messages::Message()
{
}

// From src/GUI/0x006059F0_GUI_GoToCodexMessage_GoToCodexMessage.cpp
// FUNCTION: 0x006059F0
GUI::GoToCodexMessage::GoToCodexMessage(const GoToCodexMessage &other) : Messages::Message(other), text(other.text)
{
}

// From
// src/GUI/0x00605A60_GUI_GoToJournalPRCTabMessage_GoToJournalPRCTabMessage.cpp
// FUNCTION: 0x00605A60
GUI::GoToJournalPRCTabMessage::GoToJournalPRCTabMessage()
{
}

// From
// src/GUI/0x00605AC0_GUI_GoToJournalPRCTabMessage_GoToJournalPRCTabMessage.cpp
// FUNCTION: 0x00605AC0
GUI::GoToJournalPRCTabMessage::GoToJournalPRCTabMessage(const GoToJournalPRCTabMessage &other)
    : Messages::Message(other), name(other.name)
{
}

// FUNCTION: 0x00605B30
GUI::GoToGuiWithFollowerMessage::GoToGuiWithFollowerMessage()
{
    followerId = 0;
}

// FUNCTION: 0x00605B90
GUI::GoToGuiWithFollowerMessage::GoToGuiWithFollowerMessage(const GoToGuiWithFollowerMessage &other)
    : Messages::Message(other), name(other.name)
{
    followerId = other.followerId;
}

// the exe folds this body with Messages::Message::Read_WString_UInt (0x00775D50)

void GUI::GoToGuiWithFollowerMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadString(&name);
    input->ReadUInt32(reinterpret_cast<unsigned int *>(&followerId));
}

// From src/GUI/0x006090B0_GUI_GoToQuestMessage_GetType.cpp
// FUNCTION: 0x006090B0
void *GUI::GoToQuestMessage::GetType()
{
    if ((GUI::GoToQuestMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GoToQuestMessage::GetType::s_guard = GUI::GoToQuestMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x006090E0_GUI_GoToQuestMessage_Clone.cpp
// FUNCTION: 0x006090E0
void *GUI::GoToQuestMessage::Clone()
{
    return new GoToQuestMessage(*this);
}

// From src/GUI/0x00609150_GUI_GoToQuestMessage_InitType.cpp
// FUNCTION: 0x00609150
void GUI::GoToQuestMessage::InitType()
{
    if ((GetTypeGuard::s_guard & 1) == 0)
    {
        GetTypeGuard::s_guard = GetTypeGuard::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609170_GUI_GoToQuestMessage_Read.cpp
// FUNCTION: 0x00609170
void GUI::GoToQuestMessage::Read(void *ar)
{
    ((Messages::DataStream *)ar)->ReadString(&this->text);
    ((Messages::DataStream *)ar)->ReadBool(&this->flag);
}

// From src/GUI/0x006091A0_GUI_GoToQuestMessage_GetName.cpp
// FUNCTION: 0x006091A0
void *GUI::GoToQuestMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToQuestMessage");
    return &s_name;
}
