#include "GRefCountBase.h"
#include "GRefCountImpl.h"
#include <windows.h>
#include "ResourceHandle.h"
#include "GFxImageResource.h"  // verified class header (tools/adopt.py)
#include "GRenderer.h"
#include "GImageInfo.h"  // verified class header (tools/adopt.py)

namespace std { class string { public:
    int unk0;
    union { char buf[16]; char* ptr; };
    unsigned size;
    unsigned cap;
    ~string() { if (cap >= 16) ::operator delete(ptr); cap = 15; size = 0; buf[0] = 0; }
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



namespace Eclipse {
// Leftover private view: this file still carries its own stand-ins for std/ECBase, so it cannot take the real header.
class IGraphicsInternal {
public:
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void* GetScaleformRenderer();
};
}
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
 ~TextureReference() { if (IsLastReference(InterlockedExchangeAdd((LONG*)&p->RefCount, -1))) delete p; }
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

namespace ECBase { namespace ECString { void __cdecl Format(void* dest, const wchar_t* fmt, ...); } }
extern Eclipse::IGraphicsInternal* g_graphics;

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
        unsigned int r = b->GetResourceTypeCode();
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
            GImageInfo* image = (GImageInfo*)b->GetImageInfo();
            image->SetTexture(tex, image->GetWidth(), image->GetHeight());

        }
    }
    return handle;
}

