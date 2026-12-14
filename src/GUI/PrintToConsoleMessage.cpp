// The original translation unit of the object 0x00524FB0..0x00526430 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"
#include "Messages/MessageFactoryRegistry.h"
#include "GUI/PrintToConsoleMessage.h"
#include "GUI/PrintToLogMessage.h"
#include "GUI/PrintToLogWindowMessage.h"
#include "GUI/RunConsoleCommandMessage.h"
#include "GUI/RunClientScriptMessage.h"
#include "GUI/RunScriptMessage.h"
#include "GUI/SetCursorMessage.h"

extern ECBase::ECString g_emptyString;

Messages::ClassInfo GUI::SetCursorMessage::s_classInfo = {-1, 0};
Messages::ClassInfo GUI::PrintToConsoleMessage::s_classInfo = {-1, 0};
Messages::ClassInfo GUI::PrintToLogMessage::s_classInfo = {-1, 0};
Messages::ClassInfo GUI::RunConsoleCommandMessage::s_classInfo = {-1, 0};
Messages::ClassInfo GUI::RunClientScriptMessage::s_classInfo = {-1, 0};
Messages::ClassInfo GUI::RunScriptMessage::s_classInfo = {-1, 0};

// FUNCTION: 0x00524FB0
GUI::PrintToConsoleMessage::PrintToConsoleMessage(const ECBase::ECString &text, int kind, float seconds) : text(text)
{
    this->kind = kind;
    this->seconds = seconds;
}

// From
// src/GUI/0x00525020_GUI_PrintToConsoleMessage_PrintToConsoleMessage_constPrintToConsoleMessage.cpp
// FUNCTION: 0x00525020
GUI::PrintToConsoleMessage::PrintToConsoleMessage(const PrintToConsoleMessage &other)
    : GUI::GUIMessage(other), text(other.text)
{
    this->kind = other.kind;
    this->seconds = other.seconds;
}

// FUNCTION: 0x00525090
GUI::PrintToLogMessage::PrintToLogMessage(const ECBase::ECString &text, short level)
    : GUI::GUIMessage(), text(text), level(level)
{
}

// From
// src/GUI/0x00525100_GUI_PrintToLogMessage_PrintToLogMessage_constPrintToLogMessage.cpp
// FUNCTION: 0x00525100
GUI::PrintToLogMessage::PrintToLogMessage(const PrintToLogMessage &other)
    : GUI::GUIMessage(other), text(other.text), level(other.level)
{
}

// From
// src/GUI/0x00525170_GUI_RunConsoleCommandMessage_RunConsoleCommandMessage.cpp
// FUNCTION: 0x00525170
GUI::RunConsoleCommandMessage::RunConsoleCommandMessage()
{
}

// From
// src/GUI/0x005251D0_GUI_RunConsoleCommandMessage_RunConsoleCommandMessage_constRunConsoleCommandMess.cpp
// FUNCTION: 0x005251D0
GUI::RunConsoleCommandMessage::RunConsoleCommandMessage(const RunConsoleCommandMessage &other)
    : GUI::GUIMessage(other), text(other.text)
{
}

// FUNCTION: 0x00525240 GUI::RunConsoleCommandMessage::~RunConsoleCommandMessage

// FUNCTION: 0x005252A0
GUI::RunClientScriptMessage::RunClientScriptMessage()
{
}

// From
// src/GUI/0x00525300_GUI_RunClientScriptMessage_RunClientScriptMessage_constRunClientScriptMessage.cpp
// FUNCTION: 0x00525300
GUI::RunClientScriptMessage::RunClientScriptMessage(const RunClientScriptMessage &other)
    : GUI::GUIMessage(other), name(other.name)
{
}

// FUNCTION: 0x00525370
GUI::RunScriptMessage::RunScriptMessage()
{
}

// From
// src/GUI/0x005253D0_GUI_RunScriptMessage_RunScriptMessage_constRunScriptMessage.cpp
// FUNCTION: 0x005253D0
GUI::RunScriptMessage::RunScriptMessage(const RunScriptMessage &other) : GUIMessage(other), scriptText(other.scriptText)
{
}

// FUNCTION: 0x00525440
GUI::SetCursorMessage::SetCursorMessage()
{
}

// From
// src/GUI/0x005254A0_GUI_SetCursorMessage_SetCursorMessage_constSetCursorMessage.cpp
// FUNCTION: 0x005254A0
GUI::SetCursorMessage::SetCursorMessage(const SetCursorMessage &other) : Messages::Message(other), text(other.text)
{
}

// FUNCTION: 0x00525510
Messages::Message *GUI::PrintToConsoleMessage::Create()
{
    return new GUI::PrintToConsoleMessage(g_emptyString, 2, 5.0f);
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void GUI::RunClientScriptMessage::Read(Messages::DataStream *stream)
{
    stream->ReadString(&name);
}

void GUI::RunScriptMessage::Read(Messages::DataStream *stream)
{
    stream->ReadString(&scriptText);
}

// FUNCTION: 0x00525590
Messages::Message *GUI::PrintToLogMessage::Create()
{
    return new PrintToLogMessage(g_emptyString, 13);
}

// FUNCTION: 0x00525600
Messages::Message *GUI::PrintToLogWindowMessage::Create()
{
    return new PrintToLogWindowMessage(g_emptyString, g_emptyString, true);
}

// FUNCTION: 0x00525670
Messages::Message *GUI::RunConsoleCommandMessage::Create()
{
    return new RunConsoleCommandMessage();
}

// FUNCTION: 0x005256E0
Messages::Message *GUI::RunClientScriptMessage::Create()
{
    return new RunClientScriptMessage();
}

// FUNCTION: 0x00525750
Messages::Message *GUI::RunScriptMessage::Create()
{
    return new RunScriptMessage();
}

// FUNCTION: 0x005257C0
Messages::Message *GUI::SetCursorMessage::Create()
{
    return new SetCursorMessage();
}

// FUNCTION: 0x00525830
Messages::ClassInfo *GUI::PrintToConsoleMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00525870
Messages::Message *GUI::PrintToConsoleMessage::Clone()
{
    return new GUI::PrintToConsoleMessage(*this);
}

// FUNCTION: 0x005258E0
void GUI::PrintToConsoleMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        GUI::GUIMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x00525940
void GUI::PrintToConsoleMessage::Read(Messages::DataStream *ar)
{
    ar->ReadString(&this->text);
    ar->ReadInt32(&this->kind);
    ar->ReadFloat(&this->seconds);
}

// FUNCTION: 0x00525980
Messages::ClassInfo *GUI::PrintToLogMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x005259C0
Messages::Message *GUI::PrintToLogMessage::Clone()
{
    return new PrintToLogMessage(*this);
}

// FUNCTION: 0x00525A30
void GUI::PrintToLogMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        GUI::GUIMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x00525A90
void GUI::PrintToLogMessage::Read(Messages::DataStream *ar)
{
    ar->ReadString(&this->text);
    ar->ReadInt16(&this->level);
}

// FUNCTION: 0x00525AC0
Messages::ClassInfo *GUI::RunConsoleCommandMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00525B00
Messages::Message *GUI::RunConsoleCommandMessage::Clone()
{
    return new RunConsoleCommandMessage(*this);
}

// FUNCTION: 0x00525B70
void GUI::RunConsoleCommandMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        GUI::GUIMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x00525BD0
void GUI::RunConsoleCommandMessage::Read(Messages::DataStream *ar)
{
    ar->ReadLine(&this->text);
}

// FUNCTION: 0x00525C10
Messages::ClassInfo *GUI::RunClientScriptMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00525C50
Messages::Message *GUI::RunClientScriptMessage::Clone()
{
    return new RunClientScriptMessage(*this);
}

// FUNCTION: 0x00525CC0
void GUI::RunClientScriptMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        GUI::GUIMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x00525D20
Messages::ClassInfo *GUI::RunScriptMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00525D60
Messages::Message *GUI::RunScriptMessage::Clone()
{
    return new RunScriptMessage(*this);
}

// FUNCTION: 0x00525DD0
void GUI::RunScriptMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        GUI::GUIMessage::StaticClassInfo();
    }
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void GUI::SetCursorMessage::Read(Messages::DataStream *stream)
{
    stream->ReadString(&text);
}

// FUNCTION: 0x00525E30
Messages::ClassInfo *GUI::SetCursorMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x00525E60
Messages::Message *GUI::SetCursorMessage::Clone()
{
    return new SetCursorMessage(*this);
}

// FUNCTION: 0x00525ED0
void GUI::SetCursorMessage::InitType()
{
    StaticClassInfo();
}

// FUNCTION: 0x00525EF0 MessageFactoryRegistry::RegisterText<GUI::PrintToConsoleMessage>
// FUNCTION: 0x00525FB0 MessageFactoryRegistry::RegisterText<GUI::PrintToLogMessage>
// FUNCTION: 0x00526070 MessageFactoryRegistry::RegisterText<GUI::PrintToLogWindowMessage>
// FUNCTION: 0x00526130 MessageFactoryRegistry::RegisterText<GUI::RunConsoleCommandMessage>
// FUNCTION: 0x005261F0 MessageFactoryRegistry::RegisterText<GUI::RunClientScriptMessage>
// FUNCTION: 0x005262B0 MessageFactoryRegistry::RegisterText<GUI::RunScriptMessage>
// FUNCTION: 0x00526370 MessageFactoryRegistry::RegisterText<GUI::SetCursorMessage>

namespace GUI
{
// FUNCTION: 0x00526430
void RegisterMessageFactories()
{
    {
        MessageFactoryRegistry::Get()->RegisterText<PrintToConsoleMessage>(L"PrintToConsoleMessage");
    }
    {
        MessageFactoryRegistry::Get()->RegisterText<PrintToLogMessage>(L"PrintToLogMessage");
    }
    {
        MessageFactoryRegistry::Get()->RegisterText<PrintToLogWindowMessage>(L"PrintToLogWindowMessage");
    }
    {
        MessageFactoryRegistry::Get()->RegisterText<RunConsoleCommandMessage>(L"RunConsoleCommandMessage");
    }
    {
        MessageFactoryRegistry::Get()->RegisterText<RunClientScriptMessage>(L"RunClientScriptMessage");
    }
    {
        MessageFactoryRegistry::Get()->RegisterText<RunScriptMessage>(L"RunScriptMessage");
    }
    {
        MessageFactoryRegistry::Get()->RegisterText<SetCursorMessage>(L"SetCursorMessage");
    }
}
} // namespace GUI
