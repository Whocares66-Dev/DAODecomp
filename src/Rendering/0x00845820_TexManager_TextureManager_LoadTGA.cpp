#include <windows.h>

namespace Graphics {
class Texture {
public:
    int pad0[0x6c / 4];
    Texture(int a);
    void ReleaseNative();
};
}

namespace Stub {
class Folded {
public:
    Graphics::Texture* GetDword_0x0();
    void SetDword_0xC(void* v);
};
}

namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(void* object);
};
template<class T> class SynchSafePointerT {
public:
    SynchSafePointerT(void* object);
};
}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void* vf1C();
};
}

namespace TexManager {
void* __cdecl CreateTextureFromTGA(const void* tgaHeader, void* device);

class TextureManager {
public:
    static void* __stdcall LoadTGA(void* out, void* data, void* existing, int size);
};
}

// FUNCTION: 0x00845820
void* __stdcall TexManager::TextureManager::LoadTGA(void* out, void* data, void* existing, int size)
{
    volatile int tmp = 0;
    D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    void* dev = mgr->vf1C();
    if (existing == 0) {
        Graphics::Texture* tex = new Graphics::Texture(1);
        void* r = CreateTextureFromTGA(data, dev);
        ((Stub::Folded*)tex)->SetDword_0xC(r);
        ((Multithreading::SynchSafePointerT<void>*)out)->Multithreading::SynchSafePointerT<void>::SynchSafePointerT(tex);
    } else {
        ((Graphics::Texture*)((Stub::Folded*)existing)->GetDword_0x0())->ReleaseNative();
        void* r = CreateTextureFromTGA(data, dev);
        ((Stub::Folded*)((Stub::Folded*)existing)->GetDword_0x0())->SetDword_0xC(r);
        ((Multithreading::SynchSafePointer*)out)->Multithreading::SynchSafePointer::SynchSafePointer(existing);
    }
    return out;
}
