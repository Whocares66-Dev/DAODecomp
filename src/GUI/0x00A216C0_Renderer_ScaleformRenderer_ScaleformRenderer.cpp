// best attempt, score 4 (0 = match), Claude Opus (subscription): NAME: 0x00419020 ??1GRefCountBaseImpl@@UAE@XZ cannot be right because it is the undemangled MSVC symbol of exactly `public: virtual __thiscall GRefCountBaseImpl::~GRefCountBaseImpl(void)`, which is what this file declares (base dtor called after the GRenderer vftable store); the library should store the demangled name GRefCountBaseImpl::~GRefCountBaseImpl. Bytes are identical (0 differ, score 4 from this one name only). What made the bytes match: GFx shape `GLock::Locker guard(&lock)` with an inline ctor `pLock = plock; pLock->Lock();`, and `while (textures.pNext != &textures) ((GTextureD3D9Impl*)textures.pNext)->RemoveFromRenderer();` with textures a GRendererNode {pPrev,pNext} at 0x400 and GTextureD3D9Impl : GTextureBase(8 bytes), GRendererNode (this removed the loop alignment pad and fixed the ebp/edi swap). ShaderRecord (0x1c) and the 0x20-stride record at 0x108 both hold a Multithreading::SynchSafePointer at +0 with an inline ~SynchSafePointer() { Release(); }; their implicit dtors fold to 0xA216B0. The 0x20 record's class name (ShaderRecord32 here) is a stand-in, not known.
// Candidate for 0x00A216C0 Renderer::ScaleformRenderer::~ScaleformRenderer.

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

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl();
    int refCount;
};

class GRenderer : public GRefCountBaseImpl {
public:
    virtual ~GRenderer() {}
    int pad0[2];
};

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
