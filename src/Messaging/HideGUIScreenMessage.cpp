// The original translation unit of the object 0x00772E90..0x00772F50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "HideGUIScreenMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo HideGUIScreenMessage::s_classInfo = {-1, 0};

unsigned int HideGUIScreenMessage::GetType::s_guard;

#include "PushGUIScreenMessage.h"
#include "VC8StringOperations.h"

// From src/Messaging/0x00772E90_HideGUIScreenMessage_HideGUIScreenMessage.cpp
// FUNCTION: 0x00772E90
HideGUIScreenMessage::HideGUIScreenMessage()
{
}

// Read: the exe has one body for every message that reads a single string; the linker folds this with
// GUI::GoToCodexMessage::Read (0x006092D0), the only copy the address library names.
void HideGUIScreenMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&screenNameStr);
}

// From src/Messaging/0x00772EF0_PushGUIScreenMessage_PushGUIScreenMessage.cpp
// FUNCTION: 0x00772EF0
PushGUIScreenMessage::PushGUIScreenMessage()
{
}

// Read: the exe has one body for every message that reads a single string; the linker folds this with
// GUI::GoToCodexMessage::Read (0x006092D0), the only copy the address library names.
void PushGUIScreenMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}
