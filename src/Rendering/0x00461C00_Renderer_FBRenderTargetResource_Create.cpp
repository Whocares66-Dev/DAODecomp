#include "Renderer/FBEclipseResource.h"
// Candidate for 0x00461C00 Renderer::FBRenderTargetResource::Create.

class Stub {
public:
    void* GetDword_0x0();
};

namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
    wstring operator+(const wchar_t* b);
    wstring FUN_004C3580(unsigned n);
    const wchar_t* c_str() const;
};
}

#include "ResourceHandle.h"

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    int raw;
    int unk4;
    ~SynchSafePointer() { Release(); }
    void Release();
};
}

#include "Graphics/RenderTarget.h"
namespace Graphics {
class IViewport : public General::Token {
public:
    virtual ~IViewport();
    virtual void Set(int x, int y, int width, int height, float minZ, float maxZ);
};
}
__forceinline Graphics::IViewport* GetViewport(Graphics::RenderTarget* s) { return (Graphics::IViewport*)s->viewport; }
__forceinline void ResetViewport(Graphics::RenderTarget* s) {
    ((Graphics::IViewport*)s->viewport)->Set(0,0,s->vf04(),s->vf08(),0.0f,1.0f);
}

class AttrObj {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual Graphics::RenderTarget* vf48();
};

namespace SmartData {
class Attribute {
public:
    AttrObj* Get();
};
}

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    Multithreading::SynchSafePointer<int> CreateRenderTarget(void* name, int width, int height, int format, int unused, unsigned char clear, unsigned char flagA, unsigned char flagB);
};
}

namespace Renderer {
class FBRenderTargetResource : public FrameBufferResource {
public:
    bool Create();
    __forceinline std::wstring& GetName() { return *(std::wstring*)unk0C; }
    __forceinline void AssignTarget(TexManager::TextureManager* tm, const std::wstring& n, unsigned char fB, unsigned char fA) {
        int mode = unk3C;
        int height = unk30;
        int width = unk2C;
        unk58 = *(ResourceHandle*)&tm->CreateRenderTarget((void*)&n, width, height, 1, mode, fB, fA, 0);
    }
    void AdoptShared(void* sharedHandle);
    void ReleaseTexture();

    int unk2C;
    int unk30;
    float unk34;
    float unk38;
    int unk3C;
    int pad40[(0x4C - 0x40) / 4];
    unsigned unk4C;
    int unk50;
    Graphics::RenderTarget* unk54;
    ResourceHandle unk58;
};

void* GetSharedTarget(void* name);
void RegisterSharedTarget(void* name, ResourceHandle* handle);
void AddClearedResource(FBRenderTargetResource* effect);
}

// FUNCTION: 0x00461C00
bool Renderer::FBRenderTargetResource::Create()
{
    static unsigned s_anonymousCount;
    if (!(unk4C & 8)) {
        if (unk4C & 0x10) {
            if ((unsigned char)Renderer::FBEclipseResource::IsRegistered(&GetName())) {
                AdoptShared(Renderer::GetSharedTarget(&GetName()));
                return *(bool*)&dirty;
            }
        }
        if ((unk4C & 3) == 0) {
            return false;
        }
        ReleaseTexture();
        TexManager::TextureManager* tm = TexManager::TextureManager::Get();
        unsigned flags = unk4C;
        unsigned char fB = (unsigned char)((flags >> 1) & 1);
        unsigned char fA = (unsigned char)((flags >> 2) & 1);
        unsigned cnt = s_anonymousCount;
        s_anonymousCount = cnt + 1;
        {
        AssignTarget(tm, (GetName() + L"_FBE").FUN_004C3580(cnt), fB, fA);
        }
        if (unk58.target != 0) {
            AttrObj* o = ((SmartData::Attribute*)((Stub*)&unk58)->GetDword_0x0())->Get();
            if (o != 0) {
                unk54 = o->vf48();
            }
        }
        if (unk54 != 0) {
            dirty = true;
            GetViewport(unk54)->Set(0,0,unk54->vf04(),unk54->vf08(),0.0f,1.0f);
            *(float*)&unk54->pad0[0] = unk34;
            *(float*)&unk54->pad0[1] = unk38;
        }
        if (unk4C & 0x10) {
            RegisterSharedTarget(&GetName(), &unk58);
        }
        if (dirty && (unk4C & 0x80) != 0) {
            AddClearedResource(this);
        }
    }
    return *(bool*)&dirty;
}
