#include "../../include/GraphicsStructures/VertexElement.h"

// From src/Rendering/0x0053AF00_GraphicsStructures_VertexElement_VertexElement.cpp
// FUNCTION: 0x0053AF00
GraphicsStructures::VertexElement::VertexElement()
{
    stream = 0;
    unk4 = 0;
    unk8 = -1;
    usage = -1;
    usageIndex = 0;
    unk14 = 0;
}

// From src/Rendering/0x0053AF20_GraphicsStructures_VertexElement_operator.cpp
// FUNCTION: 0x0053AF20
GraphicsStructures::VertexElement& GraphicsStructures::VertexElement::operator=(const VertexElement& source)
{
    if (this != &source) {
        stream = source.stream;
        unk4 = source.unk4;
        unk8 = source.unk8;
        usage = source.usage;
        usageIndex = source.usageIndex;
        unk14 = source.unk14;
    }
    return *this;
}
