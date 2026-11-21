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
    void SetDword_0xC(int v);
};
}

namespace General {
class SafePointer {
public:
    void* Assign(void* target);
};
}

class ResourceHandle {
public:
    void operator=(void* other);
};

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    void* target;
    unsigned char weak;
    SynchSafePointer(void* object);
    SynchSafePointer(const SynchSafePointer&);
    void Release();
    ~SynchSafePointer() { Release(); }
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

class DeviceObj {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual int vfC0(void* data, unsigned int size);
};

namespace TexManager {
class TextureManager {
public:
    static Multithreading::SynchSafePointer<void> __stdcall LoadWithD3DX(void* data, unsigned int size, void* existing, int flag);
};
}

// FUNCTION: 0x00845910
Multithreading::SynchSafePointer<void> __stdcall TexManager::TextureManager::LoadWithD3DX(void* data, unsigned int size, void* existing, int flag)
{
    D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    DeviceObj* dev = (DeviceObj*)mgr->vf1C();
    Multithreading::SynchSafePointer<void> local(0);
    int one = 1;
    if (existing == 0) {
        int r = dev->vfC0(data, size);
        if (r != 0) {
            Graphics::Texture* tex = new Graphics::Texture(one);
            ((Stub::Folded*)tex)->SetDword_0xC(r);
            ((General::SafePointer*)&local)->Assign(tex);
        } else {
            return Multithreading::SynchSafePointer<void>(0);
        }
    } else {
        ((Graphics::Texture*)((Stub::Folded*)existing)->GetDword_0x0())->ReleaseNative();
        int r = dev->vfC0(data, size);
        ((Stub::Folded*)((Stub::Folded*)existing)->GetDword_0x0())->SetDword_0xC(r);
        ((ResourceHandle*)&local)->operator=(existing);
    }
    return local;
}
