#include "PCH/GUIPCH.h"
#include "GUI/StopDraggingMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

Messages::ClassInfo GUI::StopDraggingMessage::s_classInfo = {-1, 0};
unsigned int GUI::StopDraggingMessage::GetType::s_guard;

// From src/GUI/0x0060A1D0_GUI_StopDraggingMessage_GetType.cpp
// FUNCTION: 0x0060A1D0
void *GUI::StopDraggingMessage::GetType()
{
    if ((GUI::StopDraggingMessage::GetType::s_guard & 1) == 0)
    {
        GUI::StopDraggingMessage::GetType::s_guard = GUI::StopDraggingMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x0060A200_GUI_StopDraggingMessage_Clone.cpp
// FUNCTION: 0x0060A200
void *GUI::StopDraggingMessage::Clone()
{
    return new StopDraggingMessage(*this);
}

// From src/GUI/0x0060A270_GUI_StopDraggingMessage_InitType.cpp
// FUNCTION: 0x0060A270
void GUI::StopDraggingMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x0060A290_GUI_StopDraggingMessage_GetName.cpp
// FUNCTION: 0x0060A290
void *GUI::StopDraggingMessage::GetName()
{
    static ECBase::ECString s_name(L"StopDraggingMessage");
    return &s_name;
}

// the exe folds this body with Messages::Message::Read_Bool (0x00774030)

void GUI::StopDraggingMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadBool(reinterpret_cast<bool *>(&cancelled));
}
