#include "GraphicsStructures/Object.h"

extern ECBase::ECString g_headBaseNodeName;

// FUNCTION: 0x00543DE0
const void* GraphicsStructures::Object::GetHeadBaseNodeName()
{
    slot43();
    return &g_headBaseNodeName;
}