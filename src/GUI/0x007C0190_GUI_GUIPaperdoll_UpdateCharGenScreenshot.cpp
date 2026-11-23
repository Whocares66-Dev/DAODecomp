#include <windows.h>
#include <ResourceHandle.h>
#include "ECBase/ECString.h"

// The scene header's small container declarations are private to that interface.
#include <xmmintrin.h>
#include <new>
#include <utility>
namespace SceneStd { using ::std::pair; }
#define std SceneStd
#define Multithreading SceneMultithreading
#include "Graphics/ISceneInstance.h"
#undef Multithreading
#undef std

// Stream operations used by the screenshot name builder.
class ScreenshotStream {
public:
 ScreenshotStream(); ~ScreenshotStream(); int pad[0x88/4];
 ECBase::ECString FUN_004D2660();
 __forceinline void reset() { ((std::basic_istream<wchar_t>*)this)->clear(); }
 __forceinline std::basic_ostream<wchar_t>& os() { return *(std::basic_ostream<wchar_t>*)((char*)this+8); }
};

class CCObject;
class CCCreature;
namespace SmartData {
class Attribute {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20();
    CCCreature* Get();
};
}

namespace Renderer {
class Renderer {
public:
    void SetClearColor(const ::Vec4& rgba);
};
}

namespace Multithreading {
template<class T> class SynchSafePointer : public ResourceHandle {
public:
    SynchSafePointer& operator=(const SynchSafePointer& p) { ResourceHandle::operator=(p); return *this; }
    SynchSafePointer() {}
    ~SynchSafePointer() { Release(); }
    SynchSafePointer(const SynchSafePointer& p) { CopyFrom(p); }
    void CopyFrom(const SynchSafePointer&);
    SynchSafePointer(void* p);
    void Release();
};
}

class CAppearance {
public:
    char pad0[0x1e4];
    ResourceHandle h1e4;
};

// The morph-capable model extends the scene object's primary interface.
class MorphObject : public GraphicsStructures::Object {
public:
    virtual void MorphSlotAC();
    virtual void MorphSlotB0();
    virtual void MorphSlotB4();
    virtual void MorphSlotB8();
    virtual void MorphSlotBC();
    virtual void MorphSlotC0();
    virtual void MorphSlotC4();
    virtual void MorphSlotC8();
    virtual void MorphSlotCC();
    virtual void MorphSlotD0();
    virtual void MorphSlotD4();
    virtual void MorphSlotD8();
    virtual void MorphSlotDC();
    virtual void MorphSlotE0();
    virtual const ResourceHandle& GetMorphSafePointer();
};

class CCObject { public: Graphics::IBaseObject* GetModelObject(); };
class CCCreature : public CCObject {
public:
    char pad0[0x7b0];
    CAppearance* model7b0;
    __forceinline CAppearance* GetAppearance() { return model7b0; }
};

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    Multithreading::SynchSafePointer<int> CreateRenderTarget(const ECBase::ECString& name, int width, int height, int format, int unused, unsigned char clear, unsigned char flagA, unsigned char flagB);
};
}

struct ClearColor : Vec4 {
    __forceinline ClearColor(float a, float b, float c, float d) { x=a; y=b; z=c; w=d; }
};

namespace GUI {
class GUIPaperdoll {
public:
    GUIPaperdoll(int a, int b);
    char pad0[0x5c];
    SmartData::Attribute attr5c;
    char pad3[0x80 - 0x60];
    Renderer::Renderer* p80;
    Graphics::ISceneInstance* p84;
    char pad4[0xd9 - 0x88];
    unsigned char unkD9;
    char pad5[0x30c - 0xda];
    GUIPaperdoll* field30c;
    Multithreading::SynchSafePointer<int> field310;
    char pad318[8];
    __forceinline Graphics::ISceneInstance* GetScene() { return p84; }
    __forceinline Renderer::Renderer* GetRenderer() { return p80; }
    __forceinline void SetClearColor(const Vec4& c) { p80->SetClearColor(c); }
    __forceinline void SetSceneFlag8C(bool b) { GetScene()->unk8C=b; }
    void UpdateCharGenScreenshot();
    void SetTextureHandle(Multithreading::SynchSafePointer<int> handlePtr);
    void Setup();
    void SetCreature(CCCreature* c, bool a, bool b, int d);
};
}

// FUNCTION: 0x007C0190
void GUI::GUIPaperdoll::UpdateCharGenScreenshot()
{
    static unsigned s_screenshotIndex;
    if (attr5c.Get() != 0) {
        if (field30c == 0) {
            ScreenshotStream ss;
            {
            ss.reset();
            std::operator<<(ss.os(), L"CharGenScreenshot");
            unsigned value = s_screenshotIndex;
            s_screenshotIndex = value + 1;
            ss.reset();
            ss.os().operator<<(value);
            field310 = TexManager::TextureManager::Get()->CreateRenderTarget(ss.FUN_004D2660(), 0x100, 0x200, 1, 3, 0, 1, 0);
            }
            if (field310.target == 0) {
                return;
            }
            field30c = new GUIPaperdoll(-1, -1);
            field30c->unkD9 = 0;
            field30c->SetTextureHandle(field310);
            field30c->Setup();
            field30c->p84->drawEnabled = 0;
            field30c->SetSceneFlag8C(true);
            field30c->p80->SetClearColor(ClearColor(0.0f,0.0f,0.0f,0.0f));
        }
        CCObject* o = attr5c.Get();
        Graphics::IBaseObject* mo = o->GetModelObject();
        MorphObject* model = mo ? (MorphObject*)((char*)mo - 8) : 0;
        CCCreature* o2 = attr5c.Get();
        CAppearance* m = o2->model7b0;
        const ResourceHandle& h = model->GetMorphSafePointer();
        m->h1e4 = h;
        field30c->SetCreature(attr5c.Get(), false, false, 0);
        { Multithreading::SynchSafePointer<int> bc2((void*)0);
        CCCreature* o3 = attr5c.Get();
        o3->GetAppearance()->h1e4 = bc2;
        }
        field30c->p84->drawOnce = 1;
    }
}
