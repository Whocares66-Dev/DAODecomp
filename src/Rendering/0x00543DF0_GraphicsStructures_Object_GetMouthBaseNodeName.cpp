#include "GraphicsStructures/Object.h"

extern ECBase::ECString g_mouthBaseNodeName;

// FUNCTION: 0x00543DF0
const void* GraphicsStructures::Object::GetMouthBaseNodeName()
{
    slot43();
    return &g_mouthBaseNodeName;
}