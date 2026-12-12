#pragma once

#include "GraphicsStructures/VertexElement.h"

namespace GraphicsStructures
{
bool __cdecl GetVertexElementMasks(const VertexElement *elements, unsigned int *usageMask, unsigned int *texcoordMask,
                                   unsigned char *colorMask); // 0x0053AF50
} // namespace GraphicsStructures
