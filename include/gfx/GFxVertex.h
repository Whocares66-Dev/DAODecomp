#ifndef INC_GFXVERTEX_H
#define INC_GFXVERTEX_H

#include "GRenderer.h"

class GFxVertexInterface;
class GFxVertexRef;
class GFxVertexArray;
struct GFxVertexType;
struct GFxVertexDesc;

struct GFxVertexType
{
    UByte ByteVal;
};

class GFxVertexInterface
{
  public:
    virtual ~GFxVertexInterface()
    {
    }

    virtual void InitVertex(GFxVertexType *pvertex, Float x, Float y, UInt32 color);
    virtual void SetXY(GFxVertexType *pvertex, Float x, Float y);
    virtual void GetXY(GFxVertexType *pvertex, Float *px, Float *py);
    virtual void SetColor(GFxVertexType *pvertex, UInt32 color);
    virtual void SetFactor(GFxVertexType *pvertex, UInt32 factor);
    virtual UInt32 GetColor(GFxVertexType *pvertex);
    virtual UInt32 GetFactor(GFxVertexType *pvertex);
};

class GFxVertexRef
{
    GFxVertexType *pVertex;
    GFxVertexInterface *pVI;

  public:
    GFxVertexRef(GFxVertexType *vertexArg, GFxVertexInterface *interfaceArg)
    {
        pVertex = vertexArg;
        pVI = interfaceArg;
    }
    GFxVertexRef(const GFxVertexRef &srcArg)
    {
        pVertex = srcArg.pVertex;
        pVI = srcArg.pVI;
    }
    const GFxVertexRef &operator=(const GFxVertexRef &srcArg)
    {
        pVertex = srcArg.pVertex;
        pVI = srcArg.pVI;
        return *this;
    }

    GINLINE void InitVertex(Float x, Float y, UInt32 color = 0)
    {
        pVI->InitVertex(pVertex, x, y, color);
    }
    GINLINE void SetXY(Float x, Float y)
    {
        pVI->SetXY(pVertex, x, y);
    }
    GINLINE void GetXY(Float *px, Float *py)
    {
        pVI->GetXY(pVertex, px, py);
    }
    GINLINE void SetColor(UInt32 color)
    {
        pVI->SetColor(pVertex, color);
    }
    GINLINE void SetFactor(UInt32 factor)
    {
        pVI->SetFactor(pVertex, factor);
    }
    GINLINE UInt32 GetColor() const
    {
        return pVI->GetColor(pVertex);
    }
    GINLINE UInt32 GetFactor() const
    {
        return pVI->GetFactor(pVertex);
    }
};

struct GFxVertexDesc
{
    GRenderer::VertexFormat VFormat;
    UInt VertexSize;
    GFxVertexInterface *pInterface;
};

class GFxVertexArray : public GNewOverrideBase
{
  public:
    typedef GRenderer::VertexFormat VertexFormat;

  private:
    UInt Size;
    UInt AllocSize;
    UByte *pData;
    GFxVertexDesc *pVertexDesc;

    GFxVertexDesc *GetFormatDesc(VertexFormat vf);

  public:
    GFxVertexArray(VertexFormat vf = GRenderer::Vertex_None, UInt size = 0);
    GFxVertexArray(const GFxVertexArray &src);
    ~GFxVertexArray();

    const GFxVertexArray &operator=(const GFxVertexArray &src);

    bool SetFormat(VertexFormat vf);
    VertexFormat GetFormat() const
    {
        return pVertexDesc->VFormat;
    }

    void Resize(UInt vertexCount);
    void Reserve(UInt reserveVertexCount, bool shrinkReserve = 0);
    void Clear();
    GINLINE UInt GetSize() const;

    void AppendVertices(const GFxVertexArray &src);

    GFxVertexRef AppendVertex();

    GINLINE void *GetVertexPtr(UInt vertexIndex) const;
    GINLINE GFxVertexRef GetVertexRef(UInt vertexIndex) const;
    GINLINE UInt GetVertexSize() const;

    GFxVertexRef operator[](UInt indexArg) const
    {
        return GetVertexRef(indexArg);
    }

    void ApplyToRenderer(GRenderer *prenderer, GRenderer::CacheProvider *pcp) const;
};

GINLINE UInt GFxVertexArray::GetSize() const
{
    return Size;
}
GINLINE void *GFxVertexArray::GetVertexPtr(UInt vertexIndex) const
{
    GASSERT(vertexIndex < Size);
    return (pData + (vertexIndex * pVertexDesc->VertexSize));
}
GINLINE GFxVertexRef GFxVertexArray::GetVertexRef(UInt vertexIndex) const
{
    return GFxVertexRef((GFxVertexType *)GetVertexPtr(vertexIndex), pVertexDesc->pInterface);
}
GINLINE UInt GFxVertexArray::GetVertexSize() const
{
    return pVertexDesc->VertexSize;
}

#endif
