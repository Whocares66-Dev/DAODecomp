#include <windows.h>

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    void Release();
    ~SynchSafePointer() { Release(); }
    int unk0[2];
};
}

namespace TexManager {
class TextureManager {
public:
    Multithreading::SynchSafePointer<int> Load(void* name, int flags, unsigned char allowAsync);
    static TextureManager* Get();
};
}

namespace Renderer {
struct ResourceHandle {
    void* ptr;
    int unk4;
    void operator=(const Multithreading::SynchSafePointer<int>& p);
};

class FrameBufferResource {
public:
    virtual void SetAttribute();
    virtual void IsValid();
    virtual void OnEvent();
    virtual ~FrameBufferResource();
    virtual void BlendFrom();
    int kind;
    int exposeMode;
    int unk0C[7];
    unsigned char dirty;
    unsigned char exposed;
    unsigned char animatable;
    unsigned char unk2B;
    ResourceHandle handle;
    int unk34[5];
    int texHandle;
};

class FBTextureResource : public FrameBufferResource {
public:
    virtual void SetAttribute();
    virtual bool Create();
    virtual ~FBTextureResource();
};
}

// FUNCTION: 0x00461E10
bool Renderer::FBTextureResource::Create()
{
    int t = this->texHandle;
    if (t != 0) {
        this->handle = TexManager::TextureManager::Get()->Load(this->unk34, 1, 0);
        if (this->handle.ptr != 0) {
            this->dirty = 1;
            return true;
        }
    }
    return false;
}
