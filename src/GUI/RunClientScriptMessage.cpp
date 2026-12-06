// The original translation unit of the object 0x005252A0..0x00525830 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GUI/RunClientScriptMessage.h"
#include "Messages/DataStream.h"
#include "GUI/RunScriptMessage.h"
#include "GUI/PrintToConsoleMessage.h"

extern ECBase::ECString g_emptyString;

#include "ECBase/ECString.h"
#include "GUI/PrintToLogMessage.h"
#include "GUI/PrintToLogWindowMessage.h"
#include "VC8StringOperations.h"
#include "GUI/RunConsoleCommandMessage.h"
#include "GUI/SetCursorMessage.h"

Messages::ClassInfo GUI::SetCursorMessage::s_classInfo = {-1, 0};

unsigned int GUI::SetCursorMessage::GetType::s_guard;

#include "GUI/DragonAgeGUISystem.h"
#include "CClientExoApp.h"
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
void *GUI::PrintToConsoleMessage::Create()
{
    return new GUI::PrintToConsoleMessage(g_emptyString, 2, 5.0f);
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void GUI::RunClientScriptMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}

void GUI::RunScriptMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&scriptText);
}

// From src/GUI/0x00525590_GUI_PrintToLogMessage_CreateDefault.cpp
// FUNCTION: 0x00525590
void *GUI::PrintToLogMessage::Create()
{
    return new PrintToLogMessage(reinterpret_cast<const std::wstring &>(g_emptyString), 13);
}

// From src/GUI/0x00525600_GUI_PrintToLogWindowMessage_CreateDefault.cpp
// FUNCTION: 0x00525600
void *GUI::PrintToLogWindowMessage::Create()
{
    return new PrintToLogWindowMessage(reinterpret_cast<const std::wstring &>(g_emptyString),
                                       reinterpret_cast<const std::wstring &>(g_emptyString), true);
}

// From src/GUI/0x00525670_GUI_RunConsoleCommandMessage_CreateDefault.cpp
// FUNCTION: 0x00525670
void *GUI::RunConsoleCommandMessage::Create()
{
    return new RunConsoleCommandMessage();
}

// From src/GUI/0x005256E0_GUI_RunClientScriptMessage_CreateDefault.cpp
// FUNCTION: 0x005256E0
void *GUI::RunClientScriptMessage::Create()
{
    return new RunClientScriptMessage();
}

// From src/GUI/0x00525750_GUI_RunScriptMessage_CreateDefault.cpp
// FUNCTION: 0x00525750
void *GUI::RunScriptMessage::Create()
{
    return new RunScriptMessage();
}

// From src/GUI/0x005257C0_GUI_SetCursorMessage_CreateDefault.cpp
// FUNCTION: 0x005257C0
void *GUI::SetCursorMessage::Create()
{
    return new SetCursorMessage();
}
