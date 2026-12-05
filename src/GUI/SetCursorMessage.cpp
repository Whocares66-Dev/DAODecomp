// The original translation unit of the object 0x00525440..0x005265E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GUI/SetCursorMessage.h"

#include "Messages/DataStream.h"
#include "GUI/PrintToConsoleMessage.h"
#include "GUI/DragonAgeGUISystem.h"
#include "CClientExoApp.h"
#include "ECBase/ECString.h"
#include "PopupData.h"
#include "Graphics/IRenderableNode.h"
#include "CCArea.h"
#include "Messages/MessageFactoryRegistry.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "VfxManager.h"
#include "CCVisualEffect.h"
#include "CCCreature.h"
#include "CAppearance.h"
#include "CRules.h"

extern ECBase::ECString g_emptyString;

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
void *GUI::PrintToConsoleMessage::Create()
{
    return new GUI::PrintToConsoleMessage(g_emptyString, 2, 5.0f);
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void GUI::SetCursorMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&text);
}

// From src/GUI/0x00525E30_GUI_SetCursorMessage_GetType.cpp
// FUNCTION: 0x00525E30
void *GUI::SetCursorMessage::GetType()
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
void *GUI::SetCursorMessage::Clone()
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

namespace GUI
{
class PrintToConsoleMessage;
class PrintToLogMessage;
class PrintToLogWindowMessage;
class RunConsoleCommandMessage;
class RunClientScriptMessage;
class RunScriptMessage;
class SetCursorMessage;
} // namespace GUI

template <> void MessageFactoryRegistry::RegisterText<GUI::PrintToConsoleMessage>(const ECBase::ECString &name);
template <> void MessageFactoryRegistry::RegisterText<GUI::PrintToLogMessage>(const ECBase::ECString &name);
template <> void MessageFactoryRegistry::RegisterText<GUI::PrintToLogWindowMessage>(const ECBase::ECString &name);
template <> void MessageFactoryRegistry::RegisterText<GUI::RunConsoleCommandMessage>(const ECBase::ECString &name);
template <> void MessageFactoryRegistry::RegisterText<GUI::RunClientScriptMessage>(const ECBase::ECString &name);
template <> void MessageFactoryRegistry::RegisterText<GUI::RunScriptMessage>(const ECBase::ECString &name);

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
