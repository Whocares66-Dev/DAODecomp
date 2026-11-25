#include "GraphicsStructures/Object.h"

extern ECBase::ECString g_neckNodeName;

// FUNCTION: 0x00543E00
const void* GraphicsStructures::Object::GetNeckNodeName()
{
    slot43();
    return &g_neckNodeName;
}