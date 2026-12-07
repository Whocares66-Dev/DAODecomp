// The original translation unit of the object 0x00867ED0..0x00867F80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/VertexStreamMask.h"

// the folded zero-initialising constructor 0x005389F0 (the pair<iterator, bool> default constructor shares its body)
Graphics::VertexStreamMask::VertexStreamMask() : bits(0), texcoordSets(0), colourSets(0)
{
}

// From src/Rendering/0x00867ED0_Graphics_VertexStreamMask_Merge.cpp
// FUNCTION: 0x00867ED0
void Graphics::VertexStreamMask::Merge(const Graphics::VertexStreamMask &other)
{
    usage |= other.usage;
    texcoordSets |= other.texcoordSets;
    colourSets |= other.colourSets;
}

// From src/Rendering/0x00867EF0_Graphics_VertexStreamMask_AddUsage.cpp
// FUNCTION: 0x00867EF0
void Graphics::VertexStreamMask::AddUsage(int usage)
{
    bits |= s_usageBit[usage];
}

// From src/Rendering/0x00867F00_Graphics_VertexStreamMask_AddTexCoord.cpp
// FUNCTION: 0x00867F00
void Graphics::VertexStreamMask::AddTexCoord(int set)
{
    AddUsage(5);
    texcoordSets |= 1u << set;
}

// From src/Rendering/0x00867F20_Graphics_VertexStreamMask_AddColor.cpp
// FUNCTION: 0x00867F20
void Graphics::VertexStreamMask::AddColor(int index)
{
    AddUsage(10);
    colourSets |= (unsigned char)(1 << index);
}

const unsigned int Graphics::VertexStreamMask::s_usageBit[14] = {1,   2,   4,   8,    16,   32,   64,
                                                                 128, 256, 512, 1024, 2048, 4096, 8192};

// FUNCTION: 0x00867F40
void Graphics::VertexStreamMask::SetUsage(unsigned int value)
{
    usage = value;
}

// From src/Rendering/0x00867F50_Graphics_VertexStreamMask_SetColors.cpp
// FUNCTION: 0x00867F50
void Graphics::VertexStreamMask::SetColors(unsigned char value)
{
    colourSets = value;
}

// From src/Rendering/0x00867F60_Graphics_VertexStreamMask_HasUsage.cpp
// FUNCTION: 0x00867F60
bool Graphics::VertexStreamMask::HasUsage(int usage) const
{
    return (s_usageBit[usage] & bits) != 0;
}

// folded in the exe with Stub::SetDword_0x4 (0x00837BF0)
void Graphics::VertexStreamMask::SetTexCoords(unsigned int value)
{
    texcoordSets = value;
}

// folded in the exe with Stub::NoOp (0x005BDCF0)
Graphics::VertexStreamMask::~VertexStreamMask()
{
}
