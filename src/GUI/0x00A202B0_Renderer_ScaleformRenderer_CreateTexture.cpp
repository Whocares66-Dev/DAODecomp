class GLock
{
  public:
    void Lock();
    void Unlock();
};

namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}

namespace Renderer
{
class ScaleformRenderer;

class GTextureD3D9Impl
{
  public:
    GTextureD3D9Impl(ScaleformRenderer *renderer);
    int pad0[0x44 / 4];
};

class ScaleformRenderer
{
  public:
    virtual ~ScaleformRenderer();
    virtual void GetRenderCaps();
    virtual void *CreateTexture();
    int pad0[(0x10 - 4) / 4];
    GLock dataLock; // 0x10
};
} // namespace Renderer

class GLockScope
{
  public:
    GLock *lock;
    GLockScope(GLock *l) : lock(l)
    {
        lock->Lock();
    }
    ~GLockScope()
    {
        lock->Unlock();
    }
};

__forceinline void *operator new(unsigned int size)
{
    return GMemory::Alloc(size);
}
void operator delete(void *p) throw();

// FUNCTION: 0x00A202B0
void *Renderer::ScaleformRenderer::CreateTexture()
{
    GLockScope guard(&dataLock);
    Renderer::GTextureD3D9Impl *t = new Renderer::GTextureD3D9Impl(this);
    return t;
}
