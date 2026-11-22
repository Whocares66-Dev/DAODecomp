#include <windows.h>
#include "ResourceHandle.h"
#include "GFxImageResource.h"  // verified class header (tools/adopt.py)

void operator_delete(void*);
namespace std { class string { public:
    int unk0;
    union { char buf[16]; char* ptr; };
    unsigned size;
    unsigned cap;
    ~string() { if (cap >= 16) operator_delete(ptr); cap = 15; size = 0; buf[0] = 0; }
    const char* c_str() const { return cap >= 16 ? ptr : buf; }
}; }

namespace std {
class wstring {
public:
    char pad[0x1c];
    wstring();
    ~wstring();
    string FUN_004C3AE0();
};
}

namespace Graphics { class Texture; }
namespace Multithreading {
template<class T> class SynchSafePointer : public ResourceHandle {
public:
    SynchSafePointer(void* obj);
    void Release();
    ~SynchSafePointer() { Release(); }
};
}


class GRenderer;
class GTexture : public GRefCountBaseImpl {
public:
    class ChangeHandler {
    public:
        ChangeHandler() throw() {}
        virtual ~ChangeHandler() throw();
        virtual void vf04(int, int);
        virtual bool vf08(GRenderer*);
    };

    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24(ChangeHandler*);
    virtual void f10(ChangeHandler*);
};

class GRenderer : public GRefCountBase<GRenderer> {
public:
    virtual void GetRenderCaps();
    virtual GTexture* CreateTexture();
};

class GImageInfo : public GImageInfoBase {
public:
    virtual int vfunction2();
    virtual int vfunction3();
    void SetTexture(void*, int, int);
};

__forceinline unsigned int GFxImageResource::GetWidth() {
    GImageInfo* p = (GImageInfo*)image.pObject;
    return p ? p->vfunction2() : 0;
}
__forceinline unsigned int GFxImageResource::GetHeight() {
    GImageInfo* p = (GImageInfo*)image.pObject;
    return p ? p->vfunction3() : 0;
}

#include "Eclipse/IGraphics.h"
namespace Renderer {
class GTextureD3D9Impl : public GTexture {
public:
 virtual void InitTextureFromResource(ResourceHandle*, int, int);
};
}
__forceinline bool IsLastReference(LONG oldCount) { return oldCount - 1 == 0; }
template<class T> class TextureReference {
public:
 T* p;
 TextureReference(T& value) : p(&value) {}
 ~TextureReference() { if (IsLastReference(InterlockedExchangeAdd((LONG*)&p->refCount, -1))) delete p; }
 T* operator->() const { return p; }
 operator T*() const { return p; }
};
class GFxMovieDef {
public:
    virtual void vf00();
    virtual void vf04();
    virtual unsigned int vf08();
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
    virtual void vf48();
    virtual void vf4C();
    virtual GFxImageResource* vf50(const char* name);
};

class GFxMovieRoot {
public:
    virtual void vf00();
    virtual GFxMovieDef* vf04();
};

namespace TexManager {
class TextureManager {
public:
    Multithreading::SynchSafePointer<Graphics::Texture> CreateRenderTarget(void* name, int width, int height, int format, int unused, unsigned char clear, unsigned char flagA, unsigned char flagB);
    static TextureManager* Get();
};
}

void operator_delete(void* p);
namespace ECBase { namespace ECString { void __cdecl Format(void* dest, const wchar_t* fmt, ...); } }
extern Eclipse::IGraphics* g_graphics;

class GuiMovie {
public:
    char pad0[0x1c];
    GFxMovieRoot* movieView;
    Multithreading::SynchSafePointer<Graphics::Texture> BindRenderTargetImage( std::wstring* imageName, int width, int height);
};

// FUNCTION: 0x0051A5D0
Multithreading::SynchSafePointer<Graphics::Texture> GuiMovie::BindRenderTargetImage( std::wstring* imageName, int width, int height)
{
    static int s_nameCounter;
    Multithreading::SynchSafePointer<Graphics::Texture> handle(0);
    GFxMovieDef* a = movieView->vf04();
    GFxImageResource* b = a->vf50(imageName->FUN_004C3AE0().c_str());
    if (b != 0) {
        unsigned int r = b->vfunction3();
        if ((r & 0xff00) == 0x100) {
            if (width == -1) {
                width = b->GetWidth();
            }
            if (height == -1) {
                height = b->GetHeight();
            }
            std::wstring label;
            int counter = s_nameCounter;
            s_nameCounter = counter + 1;
            ECBase::ECString::Format(&label, L"%s%d", imageName->FUN_004C3AE0().c_str(), counter);
            ((ResourceHandle&)handle).operator=(
                TexManager::TextureManager::Get()->CreateRenderTarget(&label, width, height, 1, 3, 1, 0, 1));
            TextureReference<Renderer::GTextureD3D9Impl> tex(*(Renderer::GTextureD3D9Impl*)((GRenderer*)g_graphics->GetScaleformRenderer())->CreateTexture());
            unsigned int uVar5 = b->GetHeight();
            int uVar6 = b->GetWidth();
            tex->InitTextureFromResource(&handle, uVar6, uVar5);
            GImageInfo* image = (GImageInfo*)b->image.pObject;
            image->SetTexture(tex, image->vfunction2(), image->vfunction3());

        }
    }
    return handle;
}

