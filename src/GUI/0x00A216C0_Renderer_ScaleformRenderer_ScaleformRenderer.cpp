// Candidate for 0x00A216C0 Renderer::ScaleformRenderer::~ScaleformRenderer.

#include "GRefCountBaseImpl.h"
#include "GRenderer.h"

inline GRenderer::~GRenderer()
{
}

namespace Multithreading
{
template <class T> class SynchSafePointer
{
  public:
    void *target;
    int unk4;
    void Release();
    ~SynchSafePointer();
};
template <class T> inline SynchSafePointer<T>::~SynchSafePointer()
{
    Release();
}
} // namespace Multithreading

class GArrayDataBase
{
  public:
    void Clear();
    ~GArrayDataBase()
    {
        Clear();
    }
    int pad[0x104 / 4];
};

namespace Renderer
{

class GDynamicVertexStream
{
  public:
    ~GDynamicVertexStream();
    int pad[0xC0 / 4];
};

class GRendererNode
{
  public:
    GRendererNode *pPrev;
    GRendererNode *pNext;
    bool IsEmpty() const
    {
        return pNext == this;
    }
    GRendererNode *GetFirst() const
    {
        return pNext;
    }
};

class GTextureBase
{
  public:
    virtual ~GTextureBase();
    int refCount;
};

class GTextureD3D9Impl : public GTextureBase, public GRendererNode
{
  public:
    void RemoveFromRenderer();
};

class ScaleformRenderer : public GRenderer
{
  public:
    class ShaderRecord
    {
      public:
        Multithreading::SynchSafePointer<int> shader;
        int pad[5];
    };
    class ShaderRecord32
    {
      public:
        Multithreading::SynchSafePointer<int> shader;
        int pad[6];
    };
    virtual ~ScaleformRenderer();
    virtual bool GetRenderCaps(RenderCaps *);
    virtual GTexture *CreateTexture();
    virtual void BeginFrame();
    virtual void BeginDisplay(GColor backgroundColor, const GViewport &viewport, Float x0, Float x1, Float y0,
                              Float y1);
    virtual void EndDisplay();
    virtual void SetMatrix(const Matrix &m);
    virtual void SetUserMatrix(const Matrix &m);
    virtual void SetCxform(const Cxform &cx);
    virtual void PushBlendMode(BlendType mode);
    virtual void PopBlendMode();
    virtual void SetVertexData(const void *pvertices, int numVertices, VertexFormat vf, CacheProvider *pcache);
    virtual void SetIndexData(const void *pindices, int numIndices, IndexFormat idxf, CacheProvider *pcache);
    virtual void ReleaseCachedData(CachedData *pdata, CachedDataType type);
    virtual void DrawIndexedTriList(int baseVertexIndex, int minVertexIndex, int numVertices, int startIndex,
                                    int triangleCount);
    virtual void DrawLineStrip(int baseVertexIndex, int lineCount);
    virtual void LineStyleDisable();
    virtual void LineStyleColor(GColor color);
    virtual void FillStyleDisable();
    virtual void FillStyleColor(GColor color);
    virtual void FillStyleBitmap(const FillTexture *pfill);
    virtual void FillStyleGouraud(GouraudFillType fillType, const FillTexture *ptexture0, const FillTexture *ptexture1,
                                  const FillTexture *ptexture2);
    virtual void DrawBitmaps(BitmapDesc *pbitmapList, int listSize, int startIndex, int count, const GTexture *pti,
                             const Matrix &m, CacheProvider *pcache);
    virtual void BeginSubmitMask(SubmitMaskMode maskMode);
    virtual void EndSubmitMask();
    virtual void DisableMask();
    virtual void GetRenderStats(Stats *pstats, bool resetStats);
    virtual void ReleaseResources();

    __forceinline void ReleaseTextures()
    {
        GLock::Locker guard(&lock);
        while (textures.pNext != &textures)
            ((GTextureD3D9Impl *)textures.pNext)->RemoveFromRenderer();
    }

    GLock lock; // 0x10
    char padLock[0x30 - sizeof(GLock)];
    ShaderRecord records0[7];   // 0x40
    int pad1;                   // 0x104
    ShaderRecord32 records1[5]; // 0x108
    int pad2[(0x23C - 0x1A8) / 4];
    GDynamicVertexStream stream; // 0x23C
    GArrayDataBase arr;          // 0x2FC
    GRendererNode textures;      // 0x400
};

} // namespace Renderer

// FUNCTION: 0x00A216C0
Renderer::ScaleformRenderer::~ScaleformRenderer()
{
    ReleaseTextures();
}
