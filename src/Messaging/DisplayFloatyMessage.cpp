#include "PCH/GUIPCH.h"
#include "DisplayFloatyMessage.h"
#include "Messages/DataStream.h"

Messages::ClassInfo DisplayFloatyMessage::s_classInfo = {-1, 0};
unsigned int DisplayFloatyMessage::GetType::s_guard;

// From src/Messaging/0x00774FE0_DisplayFloatyMessage_DisplayFloatyMessage.cpp
// FUNCTION: 0x00774FE0
DisplayFloatyMessage::DisplayFloatyMessage() : objectId(0)
{
    style = 0;
    colour = 0;
    duration = 0.0f;
}

class __declspec(novtable) DisplayFloatyMessage;
