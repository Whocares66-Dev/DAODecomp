// The original translation unit of the object 0x00607EA0..0x0060A1D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GUI/StartDraggingMessage.h"
#include "ECBase/ECString.h"

#include "GUI/StopDraggingMessage.h"

#include "GUI/DialogBoxClosedMessage.h"
#include "Messages/DataStream.h"

Messages::ClassInfo GUI::StartDraggingMessage::s_classInfo = {-1, 0};

// From src/GUI/0x00607EA0_GUI_StartDraggingMessage_CreateDefault.cpp
// FUNCTION: 0x00607EA0
void *GUI::StartDraggingMessage::Create()
{
    StartDraggingMessage *p = new StartDraggingMessage();
    if (p)
    {
    }
    return p;
}

// From src/GUI/0x00607F10_GUI_StopDraggingMessage_CreateDefault.cpp
// FUNCTION: 0x00607F10
void *GUI::StopDraggingMessage::Create()
{
    return new StopDraggingMessage();
}

// From src/GUI/0x00607F90_GUI_DialogBoxClosedMessage_CreateDefault.cpp
// FUNCTION: 0x00607F90
void *GUI::DialogBoxClosedMessage::Create()
{
    return new DialogBoxClosedMessage();
}

// From src/GUI/0x0060A0A0_GUI_StartDraggingMessage_GetType.cpp
// FUNCTION: 0x0060A0A0
__forceinline void *GUI::StartDraggingMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x0060A0D0_GUI_StartDraggingMessage_Clone.cpp
// FUNCTION: 0x0060A0D0
void *GUI::StartDraggingMessage::Clone()
{
    return new StartDraggingMessage(*this);
}

// From src/GUI/0x0060A140_GUI_StartDraggingMessage_InitType.cpp
// FUNCTION: 0x0060A140
void GUI::StartDraggingMessage::InitType()
{
    StartDraggingMessage::GetType();
}

// From src/GUI/0x0060A160_GUI_StartDraggingMessage_GetName.cpp
// FUNCTION: 0x0060A160
void *GUI::StartDraggingMessage::GetName()
{
    static ECBase::ECString s_name(L"StartDraggingMessage");
    return &s_name;
}
