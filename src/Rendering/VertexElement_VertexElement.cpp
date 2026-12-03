// The original translation unit of the object 0x0053AF00..0x0053AF50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/VertexElement.h"
#include "ECBase/ECDynArray.h"

typedef ECBase::ECDynArray<unsigned int> StreamIndices;

template <> __forceinline ECBase::ECDynArray<StreamIndices>::~ECDynArray()
{
}

namespace GraphicsStructures
{
bool __cdecl GetVertexElementMasks(void *, unsigned int *, unsigned int *, unsigned char *);

unsigned int __cdecl CountVertexElements(void *);

unsigned int __cdecl GetVertexStride(VertexElement *);

VertexElement *__cdecl GroupVertexElementsByStream(VertexElement *, unsigned int);

} // namespace GraphicsStructures

// From
// src/Rendering/0x0053AF00_GraphicsStructures_VertexElement_VertexElement.cpp
// FUNCTION: 0x0053AF00
GraphicsStructures::VertexElement::VertexElement()
{
    stream = 0;
    offset = 0;
    type = -1;
    usage = -1;
    usageIndex = 0;
    method = 0;
}

// From src/Rendering/0x0053AF20_GraphicsStructures_VertexElement_operator.cpp
// FUNCTION: 0x0053AF20
GraphicsStructures::VertexElement &GraphicsStructures::VertexElement::operator=(const VertexElement &source)
{
    if (this != &source)
    {
        stream = source.stream;
        offset = source.offset;
        type = source.type;
        usage = source.usage;
        usageIndex = source.usageIndex;
        method = source.method;
    }
    return *this;
}
