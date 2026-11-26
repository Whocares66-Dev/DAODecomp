#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/Object.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

extern ECBase::ECString g_mmhExtension;

namespace ECMemory {
void __cdecl PushPoolId(unsigned int id);
void __cdecl PopPoolId(unsigned int id) throw();
}

namespace GraphicsStructures {
void __cdecl ApplyLightmapsOrTextureVariant(void* object, void* lightmaps, void* variant);
}

struct PoolScope {
    int id;
    PoolScope(int n) : id(n) { ECMemory::PushPoolId(n); }
    ~PoolScope() throw() { ECMemory::PopPoolId(id); }
};

// FUNCTION: 0x0057B370
void* GraphicsStructures::GraphicsStructuresManager::CreateObjectDirect(
    void* name, void* objectName, int a3, int pool, int w1, int w2, int w3,
    void* replaceNode, void* variant, void* lightmaps)
{
    PoolScope scope(pool);
    ECBase::ECString lowered = static_cast<const ECBase::ECString*>(name)->ToLowerAscii();
    unsigned int idx = lowered.find(g_mmhExtension, 0);
    if (idx != (unsigned int)-1)
        lowered = lowered.CheckedSubstring(0, idx);

    Multithreading::SynchSafePointer<ObjectBlueprint> handle = FindObjectBlueprint(&lowered);
    if (!handle.target) {
        handle = LoadObjectBlueprint(&lowered);
        if (!handle.target)
            return 0;
    }

    Object* inst = handle.Get()->Instantiate(
        *static_cast<const ECBase::ECString*>(objectName), w1, w2, w3,
        ECBase::ECDynArray<Multithreading::SynchSafePointer<ObjectBlueprint> >(0));
    void* result;
    if (inst) {
        inst->CacheSoundMaterial();
        if (static_cast<ECBase::ECString*>(replaceNode)->size() != 0)
            ReplaceFirstMeshNode(static_cast<Graphics::IBaseObject*>(inst), replaceNode);
        result = static_cast<Graphics::IBaseObject*>(inst);
        ApplyLightmapsOrTextureVariant(result, lightmaps, variant);
    } else {
        result = 0;
    }
    return result;
}
