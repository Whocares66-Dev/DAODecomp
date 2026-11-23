// Candidate for 0x00A216C0 Renderer::ScaleformRenderer::~ScaleformRenderer.

#include "GRefCountBaseImpl.h"
#include "GRenderer.h"

inline GRenderer::~GRenderer() {}

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    void* target;
    int unk4;
    void Release();
    ~SynchSafePointer();
};
template<class T> inline SynchSafePointer<T>::~SynchSafePointer() { Release(); }
}

class GLock {
public:
    void Lock();
    void Unlock();
    ~GLock();
    int pad[0x30 / 4];

    class Locker {
    public:
        GLock* pLock;
        inline Locker(GLock* plock) { pLock = plock; pLock->Lock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

class GArrayDataBase {
public:
    void Clear();
    ~GArrayDataBase() { Clear(); }
    int pad[0x104 / 4];
};

namespace Renderer {

class GDynamicVertexStream {
public:
    ~GDynamicVertexStream();
    int pad[0xC0 / 4];
};

class GRendererNode {
public:
    GRendererNode* pPrev;
    GRendererNode* pNext;
    bool IsEmpty() const { return pNext == this; }
    GRendererNode* GetFirst() const { return pNext; }
};

class GTextureBase {
public:
    virtual ~GTextureBase();
    int refCount;
};

class GTextureD3D9Impl : public GTextureBase, public GRendererNode {
public:
    void RemoveFromRenderer();
};

class ScaleformRenderer : public GRenderer {
public:
    class ShaderRecord {
    public:
        Multithreading::SynchSafePointer<int> shader;
        int pad[5];
    };
    class ShaderRecord32 {
    public:
        Multithreading::SynchSafePointer<int> shader;
        int pad[6];
    };
    virtual ~ScaleformRenderer();
    virtual void GetRenderCaps(RenderCaps*);
    virtual GTexture* CreateTexture();
    virtual void BeginFrame();
    virtual void BeginDisplay(unsigned int, void*, float, float, float, float);
    virtual void EndDisplay();
    virtual void SetMatrix(const float*);
    virtual void SetUserMatrix(const float*);
    virtual void SetCxform(const float*);
    virtual void PushBlendMode(int);
    virtual void PopBlendMode();
    virtual void SetVertexData();
    virtual void SetIndexData();
    virtual void ReleaseCachedData();
    virtual void DrawIndexedTriList(int, int, int, int, int);
    virtual void DrawLineStrip(int, int);
    virtual void LineStyleDisable();
    virtual void LineStyleColor(unsigned int);
    virtual void FillStyleDisable();
    virtual void FillStyleColor(unsigned int);
    virtual void FillStyleBitmap(const void*);
    virtual void FillStyleGouraud(int, void*, void*, void*);
    virtual void DrawBitmaps();
    virtual void BeginSubmitMask();
    virtual void EndSubmitMask();
    virtual void DisableMask();
    virtual void GetRenderStats();
    virtual void vf78();

    __forceinline void ReleaseTextures()
    {
        GLock::Locker guard(&lock);
        while (textures.pNext != &textures)
            ((GTextureD3D9Impl*)textures.pNext)->RemoveFromRenderer();
    }

    GLock lock;                 // 0x10
    ShaderRecord records0[7];   // 0x40
    int pad1;                   // 0x104
    ShaderRecord32 records1[5]; // 0x108
    int pad2[(0x23C - 0x1A8) / 4];
    GDynamicVertexStream stream; // 0x23C
    GArrayDataBase arr;          // 0x2FC
    GRendererNode textures;      // 0x400
};

}

// FUNCTION: 0x00A216C0
Renderer::ScaleformRenderer::~ScaleformRenderer()
{
    ReleaseTextures();
}
