#include <windows.h>
#include <ResourceHandle.h>

#include <istream>
namespace std { template<> basic_string<wchar_t>::~basic_string(); }
namespace ECBase { struct ECString { std::wstring text; }; }
namespace std {
template<class C, class T, class A> class basic_stringstream {
public:
 basic_stringstream(); ~basic_stringstream(); int pad[0x88/4];
 ECBase::ECString FUN_004D2660();
 __forceinline void reset() { ((basic_istream<C,T>*)this)->clear(); }
 __forceinline basic_ostream<C,T>& os() { return *(basic_ostream<C,T>*)((char*)this+8); }
};
typedef basic_stringstream<wchar_t,char_traits<wchar_t>,allocator<wchar_t> > wstringstream;
}

class ResourceHandle;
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

namespace Graphics {
class ISceneInstance {
public:
    char pad0[0x10];
    bool unk10;
    bool unk11;
    char pad1[0x8c - 0x12];
    bool unk8C;
    __forceinline void SetFlag8C(bool v) { unk8C=v; }
};

}

struct Vec4;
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

namespace Graphics { class IBaseObject; }
namespace GraphicsStructures { class Object { public:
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
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual const ResourceHandle& GetMorphSafePointer();
}; }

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

struct Vec4 {
    float x, y, z, w;
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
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
    __forceinline void SetSceneFlag8C(bool b) { GetScene()->SetFlag8C(b); }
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
            std::wstringstream ss;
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
            field30c->p84->unk10 = 0;
            field30c->SetSceneFlag8C(true);
            field30c->p80->SetClearColor(Vec4(0.0f,0.0f,0.0f,0.0f));
        }
        CCObject* o = attr5c.Get();
        Graphics::IBaseObject* mo = o->GetModelObject();
        GraphicsStructures::Object* model = mo ? (GraphicsStructures::Object*)((char*)mo - 8) : 0;
        CCCreature* o2 = attr5c.Get();
        CAppearance* m = o2->model7b0;
        const ResourceHandle& h = model->GetMorphSafePointer();
        m->h1e4 = h;
        field30c->SetCreature(attr5c.Get(), false, false, 0);
        { Multithreading::SynchSafePointer<int> bc2((void*)0);
        CCCreature* o3 = attr5c.Get();
        o3->GetAppearance()->h1e4 = bc2;

        }
        field30c->p84->unk11 = 1;
    }
}




