// The original translation unit of the object 0x00525590..0x00525830 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Messages/DataStream.h"
#include "GUI/PrintToConsoleMessage.h"

extern ECBase::ECString g_emptyString;

#include "ECBase/ECString.h"
#include "GUI/PrintToLogMessage.h"

#include "GUI/PrintToLogWindowMessage.h"
#include "VC8StringOperations.h"

#include "GUI/RunConsoleCommandMessage.h"

namespace
{
class Archive
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void *p);
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(void *p);
    virtual void Serialize(void *p);
};

} // namespace

#include "GUI/RunClientScriptMessage.h"
#include "GUI/RunScriptMessage.h"
#include "GUI/SetCursorMessage.h"

Messages::ClassInfo GUI::SetCursorMessage::s_classInfo = {-1, 0};

unsigned int GUI::SetCursorMessage::GetType::s_guard;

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
