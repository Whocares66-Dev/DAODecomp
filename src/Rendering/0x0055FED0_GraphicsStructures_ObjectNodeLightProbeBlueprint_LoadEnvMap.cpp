#include "Graphics/Texture.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace Graphics {

}

namespace Multithreading {
class SynchSafePointer {
public:
    void* target;
    int unk4;
    void Release();
    ~SynchSafePointer();
};
}

namespace GraphicsStructures {
class ResourceHandle : public Multithreading::SynchSafePointer {
public:
    ResourceHandle() {}
    ResourceHandle& operator=(const Multithreading::SynchSafePointer& other);
    Graphics::Texture* GetDword_0x0();
};
}

namespace TexManager {
class TextureManager {
public:
    static TextureManager* __cdecl Get();
    Multithreading::SynchSafePointer Load(const std::wstring& name, int flags, unsigned char allowAsync);
};
}

namespace GraphicsStructures {
class ObjectNodeLightProbeBlueprint {
public:
    char pad0[0x130];
    std::wstring envMapName;
    ResourceHandle envMapHandle;
    void LoadEnvMap(std::wstring* name);
};
}

// FUNCTION: 0x0055FED0
void GraphicsStructures::ObjectNodeLightProbeBlueprint::LoadEnvMap(std::wstring* name)
{
    envMapName = *name;
    Multithreading::SynchSafePointer h = TexManager::TextureManager::Get()->Load(envMapName, 1, 0);
    envMapHandle = h;
    if (envMapHandle.GetDword_0x0()->GetType() != 2) {
        {
            std::wstring bad(L"bad_cubemap");
            ((GraphicsStructures::ResourceHandle&)h) = TexManager::TextureManager::Get()->Load(bad, 1, 0);
        }
        envMapHandle = h;
    }
}
