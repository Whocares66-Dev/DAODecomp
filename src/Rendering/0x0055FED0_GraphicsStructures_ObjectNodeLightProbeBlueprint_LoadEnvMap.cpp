#include "Graphics/Texture.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "Multithreading/SynchSafePointer.h"


namespace TexManager {
class TextureManager {
public:
    static TextureManager* __cdecl Get();
    Multithreading::SynchSafePointer<Graphics::Texture> Load(const ECBase::ECString& name, int flags, unsigned char allowAsync);
};
}

namespace GraphicsStructures {
class ObjectNodeLightProbeBlueprint {
public:
    char pad0[0x130];
    ECBase::ECString envMapName;
    Multithreading::SynchSafePointer<Graphics::Texture> envMapHandle;
    void LoadEnvMap(ECBase::ECString* name);
};
}

// FUNCTION: 0x0055FED0
void GraphicsStructures::ObjectNodeLightProbeBlueprint::LoadEnvMap(ECBase::ECString* name)
{
    envMapName = *name;
    Multithreading::SynchSafePointer<Graphics::Texture> h = TexManager::TextureManager::Get()->Load(envMapName, 1, 0);
    envMapHandle = h;
    if (envMapHandle.Get()->GetType() != 2) {
        h = TexManager::TextureManager::Get()->Load(L"bad_cubemap", 1, 0);
        envMapHandle = h;
    }
}
