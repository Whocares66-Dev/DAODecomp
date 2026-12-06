#include "PCH/GUIPCH.h"
#include "GUI/SetCursorMessage.h"

#include "Messages/DataStream.h"
#include "GUI/PrintToConsoleMessage.h"
#include "GUI/PrintToLogMessage.h"
#include "GUI/PrintToLogWindowMessage.h"
#include "GUI/RunConsoleCommandMessage.h"
#include "GUI/RunClientScriptMessage.h"
#include "GUI/RunScriptMessage.h"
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

// FUNCTION: 0x00525EF0 MessageFactoryRegistry::RegisterText<GUI::PrintToConsoleMessage>
// FUNCTION: 0x00525FB0 MessageFactoryRegistry::RegisterText<GUI::PrintToLogMessage>
// FUNCTION: 0x00526070 MessageFactoryRegistry::RegisterText<GUI::PrintToLogWindowMessage>
// FUNCTION: 0x00526130 MessageFactoryRegistry::RegisterText<GUI::RunConsoleCommandMessage>
// FUNCTION: 0x005261F0 MessageFactoryRegistry::RegisterText<GUI::RunClientScriptMessage>
// FUNCTION: 0x005262B0 MessageFactoryRegistry::RegisterText<GUI::RunScriptMessage>
// FUNCTION: 0x00526370 MessageFactoryRegistry::RegisterText<GUI::SetCursorMessage>
