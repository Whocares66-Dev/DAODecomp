// The original translation unit of the object 0x00607EA0..0x00607FF0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/StartDraggingMessage.h"
#include "ECBase/ECString.h"

#include "GUI/StopDraggingMessage.h"

#include "GUI/DialogBoxClosedMessage.h"
#include "Messages/DataStream.h"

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

// FUNCTION: 0x00605D30
void GUI::StartDraggingMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadFloat(&unk4);
    input->ReadFloat(&unk8);
}
