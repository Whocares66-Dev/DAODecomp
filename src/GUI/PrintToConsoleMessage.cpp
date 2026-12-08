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

unsigned int GUI::PrintToConsoleMessage::GetType::s_guard;
unsigned int GUI::PrintToLogMessage::GetType::s_guard;
unsigned int GUI::RunConsoleCommandMessage::GetType::s_guard;
unsigned int GUI::RunClientScriptMessage::GetType::s_guard;
unsigned int GUI::RunScriptMessage::GetType::s_guard;

// From src/GUI/0x00524FB0_GUI_PrintToConsoleMessage_PrintToConsoleMessage.cpp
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

// From src/GUI/0x00525090_GUI_PrintToLogMessage_PrintToLogMessage.cpp
// FUNCTION: 0x00525090
GUI::PrintToLogMessage::PrintToLogMessage(const ECBase::ECString &text, short level)
    : GUI::GUIMessage(), PrintToLogMessage_data(text), level(level)
{
}

// From
// src/GUI/0x00525100_GUI_PrintToLogMessage_PrintToLogMessage_constPrintToLogMessage.cpp
// FUNCTION: 0x00525100
GUI::PrintToLogMessage::PrintToLogMessage(const PrintToLogMessage &other)
    : GUI::GUIMessage(other), PrintToLogMessage_data(other.PrintToLogMessage_data), level(other.level)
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

// From
// src/GUI/0x00525240_GUI_RunConsoleCommandMessage_RunConsoleCommandMessage.cpp
// The original destructor omits the derived vftable store.
namespace GUI
{
class __declspec(novtable) RunConsoleCommandMessage;
}

// FUNCTION: 0x00525240
GUI::RunConsoleCommandMessage::~RunConsoleCommandMessage()
{
}

// From src/GUI/0x005252A0_GUI_RunClientScriptMessage_RunClientScriptMessage.cpp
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

// From src/GUI/0x00525370_GUI_RunScriptMessage_RunScriptMessage.cpp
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

// From src/GUI/0x00525440_GUI_SetCursorMessage_SetCursorMessage.cpp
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

// From src/GUI/0x00525510_GUI_PrintToConsoleMessage_Create.cpp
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

// From src/GUI/0x00525590_GUI_PrintToLogMessage_CreateDefault.cpp
// FUNCTION: 0x00525590
Messages::Message *GUI::PrintToLogMessage::Create()
{
    return new PrintToLogMessage(g_emptyString, 13);
}

// From src/GUI/0x00525600_GUI_PrintToLogWindowMessage_CreateDefault.cpp
// FUNCTION: 0x00525600
Messages::Message *GUI::PrintToLogWindowMessage::Create()
{
    return new PrintToLogWindowMessage(g_emptyString, g_emptyString, true);
}

// From src/GUI/0x00525670_GUI_RunConsoleCommandMessage_CreateDefault.cpp
// FUNCTION: 0x00525670
Messages::Message *GUI::RunConsoleCommandMessage::Create()
{
    return new RunConsoleCommandMessage();
}

// From src/GUI/0x005256E0_GUI_RunClientScriptMessage_CreateDefault.cpp
// FUNCTION: 0x005256E0
Messages::Message *GUI::RunClientScriptMessage::Create()
{
    return new RunClientScriptMessage();
}

// From src/GUI/0x00525750_GUI_RunScriptMessage_CreateDefault.cpp
// FUNCTION: 0x00525750
Messages::Message *GUI::RunScriptMessage::Create()
{
    return new RunScriptMessage();
}

// From src/GUI/0x005257C0_GUI_SetCursorMessage_CreateDefault.cpp
// FUNCTION: 0x005257C0
Messages::Message *GUI::SetCursorMessage::Create()
{
    return new SetCursorMessage();
}

// From src/GUI/0x00525830_GUI_PrintToConsoleMessage_GetType.cpp
// FUNCTION: 0x00525830
Messages::ClassInfo *GUI::PrintToConsoleMessage::GetType() const
{
    if ((GUI::PrintToConsoleMessage::GetType::s_guard & 1) == 0)
    {
        GUI::PrintToConsoleMessage::GetType::s_guard = GUI::PrintToConsoleMessage::GetType::s_guard | 1;
        if ((GUI::GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUI::GUIMessage::GetType::s_guard = GUI::GUIMessage::GetType::s_guard | 1;
            GUI::GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUI::GUIMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00525870_GUI_PrintToConsoleMessage_Clone.cpp
// FUNCTION: 0x00525870
Messages::Message *GUI::PrintToConsoleMessage::Clone()
{
    return new GUI::PrintToConsoleMessage(*this);
}

// From src/GUI/0x005258E0_GUI_PrintToConsoleMessage_InitType.cpp
// FUNCTION: 0x005258E0
void GUI::PrintToConsoleMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
            GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUIMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((GUIMessage::GetType::s_guard & 1) == 0))
    {
        GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
        GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00525940_GUI_PrintToConsoleMessage_Read.cpp
// FUNCTION: 0x00525940
void GUI::PrintToConsoleMessage::Read(Messages::DataStream *ar)
{
    ar->ReadString(&this->text);
    ar->ReadInt32(&this->kind);
    ar->ReadFloat(&this->seconds);
}

// From src/GUI/0x00525980_GUI_PrintToLogMessage_GetType.cpp
// FUNCTION: 0x00525980
Messages::ClassInfo *GUI::PrintToLogMessage::GetType() const
{
    if ((GUI::PrintToLogMessage::GetType::s_guard & 1) == 0)
    {
        GUI::PrintToLogMessage::GetType::s_guard = GUI::PrintToLogMessage::GetType::s_guard | 1;
        if ((GUI::GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUI::GUIMessage::GetType::s_guard = GUI::GUIMessage::GetType::s_guard | 1;
            GUI::GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUI::GUIMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x005259C0_GUI_PrintToLogMessage_Clone.cpp
// FUNCTION: 0x005259C0
Messages::Message *GUI::PrintToLogMessage::Clone()
{
    return new PrintToLogMessage(*this);
}

// From src/GUI/0x00525A30_GUI_PrintToLogMessage_InitType.cpp
// FUNCTION: 0x00525A30
void GUI::PrintToLogMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
            GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUIMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (GUIMessage::GetType::s_guard & 1) == 0)
    {
        GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
        GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00525A90_GUI_PrintToLogMessage_Read.cpp
// FUNCTION: 0x00525A90
void GUI::PrintToLogMessage::Read(Messages::DataStream *ar)
{
    ar->ReadString(&this->PrintToLogMessage_data);
    ar->ReadInt16(&this->level);
}

// From src/GUI/0x00525AC0_GUI_RunConsoleCommandMessage_GetType.cpp
// FUNCTION: 0x00525AC0
Messages::ClassInfo *GUI::RunConsoleCommandMessage::GetType() const
{
    if ((GUI::RunConsoleCommandMessage::GetType::s_guard & 1) == 0)
    {
        GUI::RunConsoleCommandMessage::GetType::s_guard = GUI::RunConsoleCommandMessage::GetType::s_guard | 1;
        if ((GUI::GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUI::GUIMessage::GetType::s_guard = GUI::GUIMessage::GetType::s_guard | 1;
            GUI::GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUI::GUIMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00525B00_GUI_RunConsoleCommandMessage_Clone.cpp
// FUNCTION: 0x00525B00
Messages::Message *GUI::RunConsoleCommandMessage::Clone()
{
    return new RunConsoleCommandMessage(*this);
}

// From src/GUI/0x00525B70_GUI_RunConsoleCommandMessage_InitType.cpp
// FUNCTION: 0x00525B70
void GUI::RunConsoleCommandMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
            GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUIMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (GUIMessage::GetType::s_guard & 1) == 0)
    {
        GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
        GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00525BD0_GUI_RunConsoleCommandMessage_Read.cpp
// FUNCTION: 0x00525BD0
void GUI::RunConsoleCommandMessage::Read(Messages::DataStream *ar)
{
    ar->ReadLine(&this->text);
}

// From src/GUI/0x00525C10_GUI_RunClientScriptMessage_GetType.cpp
// FUNCTION: 0x00525C10
Messages::ClassInfo *GUI::RunClientScriptMessage::GetType() const
{
    if ((GUI::RunClientScriptMessage::GetType::s_guard & 1) == 0)
    {
        GUI::RunClientScriptMessage::GetType::s_guard = GUI::RunClientScriptMessage::GetType::s_guard | 1;
        if ((GUI::GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUI::GUIMessage::GetType::s_guard = GUI::GUIMessage::GetType::s_guard | 1;
            GUI::GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUI::GUIMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00525C50_GUI_RunClientScriptMessage_Clone.cpp
// FUNCTION: 0x00525C50
Messages::Message *GUI::RunClientScriptMessage::Clone()
{
    return new RunClientScriptMessage(*this);
}

// From src/GUI/0x00525CC0_GUI_RunClientScriptMessage_InitType.cpp
// FUNCTION: 0x00525CC0
void GUI::RunClientScriptMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
            GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUIMessage::s_classInfo;
    }
    if (s_classInfo.id == -1)
    {
        if ((GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
            GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// From src/GUI/0x00525D20_GUI_RunScriptMessage_GetType.cpp
// FUNCTION: 0x00525D20
Messages::ClassInfo *GUI::RunScriptMessage::GetType() const
{
    if ((GUI::RunScriptMessage::GetType::s_guard & 1) == 0)
    {
        GUI::RunScriptMessage::GetType::s_guard = GUI::RunScriptMessage::GetType::s_guard | 1;
        if ((GUI::GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUI::GUIMessage::GetType::s_guard = GUI::GUIMessage::GetType::s_guard | 1;
            GUI::GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUI::GUIMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00525D60_GUI_RunScriptMessage_Clone.cpp
// FUNCTION: 0x00525D60
Messages::Message *GUI::RunScriptMessage::Clone()
{
    return new RunScriptMessage(*this);
}

// From src/GUI/0x00525DD0_GUI_RunScriptMessage_InitType.cpp
// FUNCTION: 0x00525DD0
void GUI::RunScriptMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
            GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUIMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (GUIMessage::GetType::s_guard & 1) == 0)
    {
        GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
        GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void GUI::SetCursorMessage::Read(Messages::DataStream *stream)
{
    stream->ReadString(&text);
}

// From src/GUI/0x00525E30_GUI_SetCursorMessage_GetType.cpp
// FUNCTION: 0x00525E30
Messages::ClassInfo *GUI::SetCursorMessage::GetType() const
{
    if ((GUI::SetCursorMessage::GetType::s_guard & 1) == 0)
    {
        GUI::SetCursorMessage::GetType::s_guard = GUI::SetCursorMessage::GetType::s_guard | 1;
        GUI::SetCursorMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &GUI::SetCursorMessage::s_classInfo;
}

// From src/GUI/0x00525E60_GUI_SetCursorMessage_Clone.cpp
// FUNCTION: 0x00525E60
Messages::Message *GUI::SetCursorMessage::Clone()
{
    return new SetCursorMessage(*this);
}

// From src/GUI/0x00525ED0_GUI_SetCursorMessage_InitType.cpp
// FUNCTION: 0x00525ED0
void GUI::SetCursorMessage::InitType()
{
    if ((GUI::SetCursorMessage::GetType::s_guard & 1) == 0)
    {
        GUI::SetCursorMessage::GetType::s_guard = GUI::SetCursorMessage::GetType::s_guard | 1;
        GUI::SetCursorMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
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
