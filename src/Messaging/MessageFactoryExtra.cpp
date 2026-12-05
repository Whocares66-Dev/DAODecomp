#include "PCH/GUIPCH.h"
#include "SetFullScreenGUIMessage.h"
#include "CraftItemMessage.h"
#include "BuyItemMessage.h"
#include "Messages/DataStream.h"

// From
// src/Messaging/0x00772BC0_SetFullScreenGUIMessage_SetFullScreenGUIMessage.cpp
// FUNCTION: 0x00772BC0
SetFullScreenGUIMessage::SetFullScreenGUIMessage()
{
}

// FUNCTION: 0x007735F0
void CraftItemMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt32(&recipeId);
    input->ReadUInt32(&objectId);
}

// FUNCTION: 0x00773BD0
void BuyItemMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&itemId);
    input->ReadInt32(&count);
}
