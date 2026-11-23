#pragma once
#include "GTypes.h"
#include "GNewOverrideBase.h"
#include "GRenderer.h"

class GFxVertexInterface;

// What a vertex format looks like: the format, the bytes one vertex takes, and the accessors for it.
struct GFxVertexDesc
{
    GRenderer::VertexFormat VFormat;   // +0x0
    UInt32 VertexSize;                 // +0x4
    GFxVertexInterface* pInterface;    // +0x8
};

// A growable buffer of vertices of one format.
class GFxVertexArray : public GNewOverrideBase
{
    UInt32 Size;                // +0x0  vertices in use
    UInt32 AllocSize;           // +0x4  vertices allocated
    UByte* pData;               // +0x8
    GFxVertexDesc* pVertexDesc; // +0xC

public:
    void Resize(UInt32 vertexCount);                              // 0x009E33E0
    void Reserve(UInt32 vertexCount, bool shrinkReserve = false); // 0x009E3450
    void Clear();                                                  // 0x009E34D0

    UInt32 GetSize() const { return Size; }
};
