#include "GraphicsStructures/VertexElement.h"
#include "ECBase/ECDynArray.h"

typedef ECBase::ECDynArray<unsigned int> StreamIndices;
// VC8 emits the vector cleanup and resize as separate functions for this
// element type.
template <> void std::vector<StreamIndices>::_Tidy() throw();
template <> void std::vector<StreamIndices>::resize(size_type);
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
