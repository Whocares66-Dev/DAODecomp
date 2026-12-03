#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObject.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/MaterialParameterNames.h"
#include "Graphics/MaterialParam.h" // verified class header (tools/adopt.py)
#include "Graphics/TemplateShaderParam.h"
#include "Graphics/GraphicsDriver.h"
#include "Math/Matrix4x4f.h"
#include "Math/Vector4f.h"
#include "Multithreading/SynchSafePointer.h"
#include <vector>
#include <new>
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/ObjectNode.h" // verified class header (tools/adopt.py)
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/ObjectNodeEmitterMesh.h"
#include "GraphicsStructures/ObjectNodeEmitterSpriteLinked.h"
#include "GraphicsStructures/ParticleVertexPool.h"
#include "Multithreading/Mutex.h" // verified class header (tools/adopt.py)
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DBatch.h"
#include "TexManager/TextureManager.h"
#include "Resources.h"

namespace Math
{
class VectorUA4f;
}

extern GraphicsStructures::ParticleVertexPool *g_particleStandardVertexPool;

template <> inline ECBase::ECDynArray<D3DDriver::VertexStreamBinding>::~ECDynArray()
{
}
template __declspec(noinline) __declspec(nothrow) void std::vector<D3DDriver::VertexStreamBinding>::_Tidy();

// From
// src/Rendering/0x004F25D0_Graphics_MaterialObjectInstance_IParameterValueProvider_IParameterValueProvider.cpp
// FUNCTION: 0x004F25D0 Graphics::MaterialObjectInstance::IParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f>>::~IParameterValueProvider
template Graphics::MaterialObjectInstance::IParameterValueProvider<
    ECBase::ECDynArray<Math::VectorUA4f> >::~IParameterValueProvider();

// Find's body is visible here, as the original unit's template gave it (one
// folded out-of-line body for 4-byte keys and values, 0x004FF140): the caller
// keeps the found node in a register across the call only so.
template <class K, class V> typename Map<K, V>::Iterator Map<K, V>::Find(const K &key)
{
    Iterator result;
    typename Tree::iterator found(entries.find(key));
    const typename Tree::iterator end(entries.end());
    if (found != end)
    {
        result.valid = true;
        result.it = found;
    }
    return result;
}

// From
// src/Rendering/0x004FF730_Graphics_MaterialObject_FindVector4ArrayParameter.cpp
// FUNCTION: 0x004FF730
ECBase::ECDynArray<Math::Float4> *Graphics::MaterialObject::FindVector4ArrayParameter(void *param_1)
{
    MaterialParameterNames *names = MaterialParameterNames::Get();
    param_1 = (void *)names->FindId(param_1);
    Map<unsigned int, ECBase::ECDynArray<Math::Float4> >::Iterator found =
        vector4ArrayDefaults.Find(reinterpret_cast<unsigned int &>(param_1));
    return found.valid ? vector4ArrayDefaults.ValuePtr(found) : 0;
}

// From src/Rendering/0x0053F3D0_GraphicsStructures_Array_Array.cpp
// FUNCTION: 0x0053F3D0
template <> GraphicsStructures::Array<Math::Vector4f>::Array(unsigned int initialCapacity)
{
    size = 0;
    capacity = 0;
    data = 0;
    if (initialCapacity != 0)
    {
        SetCapacity(initialCapacity);
    }
}

// From
// src/Rendering/0x00560080_GraphicsStructures_ObjectNodeEmitterBlueprint_ConstructMeshNode.cpp
// FUNCTION: 0x00560080
void *GraphicsStructures::ObjectNodeEmitterBlueprint::ConstructMeshNode(void *memory, void *owner, void *blueprint)
{
    return new (memory) ObjectNodeEmitterMesh<MeshParticle>(static_cast<Object *>(owner),
                                                            static_cast<ObjectNodeBlueprint *>(blueprint));
}

// From
// src/Rendering/0x00845BE0_TexManager_TextureManager_GetResourceTexture.cpp
// FUNCTION: 0x00845BE0
TexManager::TextureManager::TexturePtr TexManager::TextureManager::GetResourceTexture(Resources *resource)
{
    void *d = resource->Data();
    if (d == 0)
    {
        return TexturePtr(0);
    }
    return *static_cast<TexturePtr *>(resource->Data());
}

// From
// src/Rendering/0x0086B330_D3DDriver_D3DGraphicsDriver_UnregisterResetable.cpp
// FUNCTION: 0x0086B330
void D3DDriver::D3DGraphicsDriver::UnregisterResetable(D3DResetable *resetable)
{
    resetablesMutex.Lock(-1);
    resetables.RemoveValue(resetable);
    resetablesMutex.Unlock();
}
