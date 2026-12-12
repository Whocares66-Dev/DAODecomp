// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxVertex.h"
#include "gfx/GRenderer.h"
#include "GFxVertexInterface_XY16i.h"
#include "GFxVertexInterface_XY32f.h"
#include "GFxVertexInterface_XY16iC32.h"
#include "GFxVertexInterface_XY16iCF32.h"

void GFxVertexInterface::InitVertex(GFxVertexType *vertexArg, Float xArg, Float yArg, UInt32 colorArg)
{
    GUNUSED4(vertexArg, xArg, yArg, colorArg);
}

void GFxVertexInterface::SetXY(GFxVertexType *vertexArg, Float xArg, Float yArg)
{
    GUNUSED3(vertexArg, xArg, yArg);
}

// FUNCTION: 0x009E3210
void GFxVertexInterface::GetXY(GFxVertexType *vertexArg, Float *pxArg, Float *pyArg)
{
    GUNUSED(vertexArg);
    *pxArg = 0.0f;
    *pyArg = 0.0f;
}

void GFxVertexInterface::SetColor(GFxVertexType *vertexArg, UInt32 colorArg)
{
    GUNUSED2(vertexArg, colorArg);
}

void GFxVertexInterface::SetFactor(GFxVertexType *vertexArg, UInt32 factorArg)
{
    GUNUSED2(vertexArg, factorArg);
}

UInt32 GFxVertexInterface::GetColor(GFxVertexType *vertexArg)
{
    GUNUSED(vertexArg);
    return 0;
}

UInt32 GFxVertexInterface::GetFactor(GFxVertexType *vertexArg)
{
    GUNUSED(vertexArg);
    return 0;
}

// Each format descriptor pairs a vertex layout with the interface that reads it.
template <class Vertex> static inline Vertex &VertexData(GFxVertexType *vertex)
{
    return *reinterpret_cast<Vertex *>(vertex);
}

// FUNCTION: 0x009E3230
void GFxVertexInterface_XY16i::InitVertex(GFxVertexType *vertex, Float x, Float y, UInt32 color)
{
    GUNUSED(color);
    Vertex &v = VertexData<Vertex>(vertex);
    v.x = SInt16(x);
    v.y = SInt16(y);
}

// FUNCTION: 0x009E3260
void GFxVertexInterface_XY16i::SetXY(GFxVertexType *vertex, Float x, Float y)
{
    Vertex &v = VertexData<Vertex>(vertex);
    v.x = SInt16(x);
    v.y = SInt16(y);
}

void GFxVertexInterface_XY16i::GetXY(GFxVertexType *vertex, Float *px, Float *py)
{
    const Vertex &v = VertexData<Vertex>(vertex);
    *px = v.x;
    *py = v.y;
}

// FUNCTION: 0x009E3290
void GFxVertexInterface_XY16iCF32::GetXY(GFxVertexType *vertex, Float *px, Float *py)
{
    const Vertex &v = VertexData<Vertex>(vertex);
    *px = v.x;
    *py = v.y;
}

// FUNCTION: 0x009E32C0
void GFxVertexInterface_XY32f::InitVertex(GFxVertexType *vertex, Float x, Float y, UInt32 color)
{
    GUNUSED(color);
    Vertex &v = VertexData<Vertex>(vertex);
    v.x = x;
    v.y = y;
}

// FUNCTION: 0x009E32E0
void GFxVertexInterface_XY32f::SetXY(GFxVertexType *vertex, Float x, Float y)
{
    Vertex &v = VertexData<Vertex>(vertex);
    v.x = x;
    v.y = y;
}

// FUNCTION: 0x009E3300
void GFxVertexInterface_XY32f::GetXY(GFxVertexType *vertex, Float *px, Float *py)
{
    const Vertex &v = VertexData<Vertex>(vertex);
    *px = v.x;
    *py = v.y;
}

// FUNCTION: 0x009E3320
void GFxVertexInterface_XY16iC32::InitVertex(GFxVertexType *vertex, Float x, Float y, UInt32 color)
{
    Vertex &v = VertexData<Vertex>(vertex);
    v.x = SInt16(x);
    v.y = SInt16(y);
    v.Color = color;
}

void GFxVertexInterface_XY16iC32::SetXY(GFxVertexType *vertex, Float x, Float y)
{
    Vertex &v = VertexData<Vertex>(vertex);
    v.x = SInt16(x);
    v.y = SInt16(y);
}

void GFxVertexInterface_XY16iC32::GetXY(GFxVertexType *vertex, Float *px, Float *py)
{
    const Vertex &v = VertexData<Vertex>(vertex);
    *px = v.x;
    *py = v.y;
}

void GFxVertexInterface_XY16iC32::SetColor(GFxVertexType *vertex, UInt32 color)
{
    VertexData<Vertex>(vertex).Color = color;
}

UInt32 GFxVertexInterface_XY16iC32::GetColor(GFxVertexType *vertex)
{
    return VertexData<Vertex>(vertex).Color;
}

// FUNCTION: 0x009E3350
void GFxVertexInterface_XY16iCF32::InitVertex(GFxVertexType *vertex, Float x, Float y, UInt32 color)
{
    Vertex &v = VertexData<Vertex>(vertex);
    v.x = SInt16(x);
    v.y = SInt16(y);
    v.Color = color;
    v.Factors = 0;
}

void GFxVertexInterface_XY16iCF32::SetXY(GFxVertexType *vertex, Float x, Float y)
{
    Vertex &v = VertexData<Vertex>(vertex);
    v.x = SInt16(x);
    v.y = SInt16(y);
}

// FUNCTION: 0x009E3380
void GFxVertexInterface_XY16iCF32::SetColor(GFxVertexType *vertex, UInt32 color)
{
    VertexData<Vertex>(vertex).Color = color;
}

UInt32 GFxVertexInterface_XY16iCF32::GetColor(GFxVertexType *vertex)
{
    return VertexData<Vertex>(vertex).Color;
}

// FUNCTION: 0x009E3390
void GFxVertexInterface_XY16iCF32::SetFactor(GFxVertexType *vertex, UInt32 factor)
{
    VertexData<Vertex>(vertex).Factors = factor;
}

// FUNCTION: 0x009E33A0
UInt32 GFxVertexInterface_XY16iCF32::GetFactor(GFxVertexType *vertex)
{
    return VertexData<Vertex>(vertex).Factors;
}

GFxVertexArray::GFxVertexArray(const GFxVertexArray &srcArg)
{
    Size = AllocSize = 0;
    pData = 0;
    pVertexDesc = srcArg.pVertexDesc;
    AppendVertices(srcArg);
}

const GFxVertexArray &GFxVertexArray::operator=(const GFxVertexArray &srcArg)
{

    if (AllocSize * GetVertexSize() > srcArg.GetSize() * srcArg.GetVertexSize() * 2)
        Clear();
    else
        Resize(0);

    SetFormat(srcArg.GetFormat());
    AppendVertices(srcArg);
    return *this;
}

// FUNCTION: 0x009E33D0
GFxVertexArray::~GFxVertexArray()
{
    if (pData)
        GFREE(pData);
}

// FUNCTION: 0x009E33E0
void GFxVertexArray::Resize(UInt vertexCountArg)
{
    if (vertexCountArg == Size)
        return;
    if (pVertexDesc->VFormat == GRenderer::Vertex_None)
    {
        GFC_DEBUG_WARNING(1, "GFxVertexArray::Resize called on an array with no vertex format");
        return;
    }

    if (vertexCountArg <= AllocSize)
    {
        Size = vertexCountArg;
        return;
    }
    if (vertexCountArg <= Size)
    {
        Size = vertexCountArg;
        return;
    }

    UByte *newDataVar = static_cast<UByte *>(GALLOC(vertexCountArg * pVertexDesc->VertexSize));
    if (!newDataVar)
        return;

    if (pData)
    {
        memcpy(newDataVar, pData, Size * pVertexDesc->VertexSize);
        GFREE(pData);
    }

    Size = AllocSize = vertexCountArg;
    pData = newDataVar;
}

// FUNCTION: 0x009E3450
void GFxVertexArray::Reserve(UInt reserveVertexCountArg, bool shrinkReserveArg)
{
    if (reserveVertexCountArg == AllocSize)
        return;
    if (pVertexDesc->VFormat == GRenderer::Vertex_None)
    {
        GFC_DEBUG_WARNING(1, "GFxVertexArray::Reserve called on an array with no vertex format");
        return;
    }

    if (reserveVertexCountArg < Size)
        reserveVertexCountArg = Size;

    if (reserveVertexCountArg <= AllocSize)
    {
        if (!shrinkReserveArg || (AllocSize == reserveVertexCountArg))
            return;
    }

    if (!reserveVertexCountArg)
        return;

    UByte *newDataVar = static_cast<UByte *>(GALLOC(reserveVertexCountArg * pVertexDesc->VertexSize));
    if (!newDataVar)
        return;

    if (pData)
    {
        memcpy(newDataVar, pData, Size * pVertexDesc->VertexSize);
        GFREE(pData);
    }

    AllocSize = reserveVertexCountArg;
    pData = newDataVar;
}

// FUNCTION: 0x009E34D0
void GFxVertexArray::Clear()
{
    Resize(0);
    Reserve(0, 1);
}

// FUNCTION: 0x009E34F0
void GFxVertexArray::AppendVertices(const GFxVertexArray &srcArg)
{
    if (pVertexDesc->VFormat != srcArg.pVertexDesc->VFormat)
    {
        GFC_DEBUG_WARNING(1, "GFxVertexArray::AppendVertices fails - vertex "
                             "formats of arrays do not match");
        return;
    }
    if (pVertexDesc->VFormat == GRenderer::Vertex_None)
    {

        return;
    }

    Reserve(Size + srcArg.Size);

    if (AllocSize >= (Size + srcArg.Size))
    {
        Size += srcArg.Size;

        if (srcArg.pData)
            memcpy(GetVertexPtr(Size - srcArg.Size), srcArg.GetVertexPtr(0), srcArg.Size * pVertexDesc->VertexSize);
    }
}

// FUNCTION: 0x009E3560
void GFxVertexArray::ApplyToRenderer(GRenderer *rendererArg, GRenderer::CacheProvider *cpArg) const
{
    rendererArg->SetVertexData(GetVertexPtr(0), GetSize(), GetFormat(), cpArg);
}

// FUNCTION: 0x009E3590
GFxVertexRef GFxVertexArray::AppendVertex()
{
    if (AllocSize <= Size)
        Reserve(Size + 16);

    if (AllocSize > Size)
    {
        Size++;
        return GetVertexRef(Size - 1);
    }

    GASSERT(0);
    static GFxVertexInterface viNone;
    return GFxVertexRef(0, &viNone);
}

// FUNCTION: 0x00AD9240 `GFxVertexArray::AppendVertex'::`7'::`dynamic atexit destructor for 'viNone''

// FUNCTION: 0x00AD9250 `GFxVertexArray::GetFormatDesc'::`2'::`dynamic atexit destructor for 'viXY16iCF32''
// FUNCTION: 0x00AD9270 `GFxVertexArray::GetFormatDesc'::`2'::`dynamic atexit destructor for 'viXY32f''
// FUNCTION: 0x009E3610
GFxVertexDesc *GFxVertexArray::GetFormatDesc(VertexFormat vfArg)
{
    static GFxVertexInterface viNone;
    static GFxVertexInterface_XY16i viXY16i;
    static GFxVertexInterface_XY32f viXY32f;

#ifndef GFC_NO_FXPLAYER_EDGEAA
    static GFxVertexInterface_XY16iC32 viXY16iC32;
    static GFxVertexInterface_XY16iCF32 viXY16iCF32;
#endif

    static GFxVertexDesc descTable[] = {
        {GRenderer::Vertex_None, 0, &viNone},
        {GRenderer::Vertex_XY16i, sizeof(GFxVertexInterface_XY16i::Vertex), &viXY16i},
        {GRenderer::Vertex_XY32f, sizeof(GFxVertexInterface_XY32f::Vertex), &viXY32f},
#ifndef GFC_NO_FXPLAYER_EDGEAA
        {GRenderer::Vertex_XY16iC32, sizeof(GFxVertexInterface_XY16iC32::Vertex), &viXY16iC32},
        {GRenderer::Vertex_XY16iCF32, sizeof(GFxVertexInterface_XY16iCF32::Vertex), &viXY16iCF32}
#endif
    };

    switch (vfArg)
    {
    case GRenderer::Vertex_None:
        return &descTable[0];
    case GRenderer::Vertex_XY16i:
        return &descTable[1];
    case GRenderer::Vertex_XY32f:
        return &descTable[2];

#ifndef GFC_NO_FXPLAYER_EDGEAA
    case GRenderer::Vertex_XY16iC32:
        return &descTable[3];
    case GRenderer::Vertex_XY16iCF32:
        return &descTable[4];
#endif
    default:
        break;
    }

    GASSERT(0);
    return &descTable[0];
}

// FUNCTION: 0x009E3730
GFxVertexArray::GFxVertexArray(VertexFormat vfArg, UInt sizeArg)
{
    Size = AllocSize = 0;
    pData = 0;
    pVertexDesc = GetFormatDesc(vfArg);
    Resize(sizeArg);
}

// FUNCTION: 0x009E3760
bool GFxVertexArray::SetFormat(VertexFormat vfArg)
{
    if (Size != 0)
    {
        GFC_DEBUG_WARNING(1, "GFxVertexArray::SetFormat called on a non-zero size array");
        return 0;
    }

    UInt oldSizeVar = AllocSize * pVertexDesc->VertexSize;

    pVertexDesc = GetFormatDesc(vfArg);
    AllocSize = oldSizeVar / pVertexDesc->VertexSize;
    return 1;
}

// FUNCTION: 0x00AD9230 `GFxVertexArray::GetFormatDesc'::`2'::`dynamic atexit destructor for 'viNone''
// FUNCTION: 0x00AD9260 `GFxVertexArray::GetFormatDesc'::`2'::`dynamic atexit destructor for 'viXY16iC32''
// FUNCTION: 0x00AD9280 `GFxVertexArray::GetFormatDesc'::`2'::`dynamic atexit destructor for 'viXY16i''
