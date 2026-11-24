#include "Graphics/Texture.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"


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
    Multithreading::SynchSafePointer Load(const ECBase::ECString& name, int flags, unsigned char allowAsync);
};
}

namespace GraphicsStructures {
class ObjectNodeLightProbeBlueprint {
public:
    char pad0[0x130];
    ECBase::ECString envMapName;
    ResourceHandle envMapHandle;
    void LoadEnvMap(ECBase::ECString* name);
};
}

// FUNCTION: 0x0055FED0
void GraphicsStructures::ObjectNodeLightProbeBlueprint::LoadEnvMap(ECBase::ECString* name)
{
    envMapName = *name;
    Multithreading::SynchSafePointer h = TexManager::TextureManager::Get()->Load(envMapName, 1, 0);
    envMapHandle = h;
    if (envMapHandle.GetDword_0x0()->GetType() != 2) {
        {
            ((GraphicsStructures::ResourceHandle&)h) = TexManager::TextureManager::Get()->Load(L"bad_cubemap", 1, 0);
        }
        envMapHandle = h;
    }
}
