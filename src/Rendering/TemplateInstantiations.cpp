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


// the particle pool's indexed batch: the arguments are evaluated before the
// call's constant pushes (the exe keeps the zero in a register for them)
static __forceinline Graphics::Batch *CreateParticleBatch(Graphics::GraphicsDriver *device, void *indexBuffer,
                                                          void *streams, void *declaration)
{
    return device->CreateIndexedBatch(indexBuffer, streams, 0x600, 0, 0, 0, 0, declaration, 0x400, 0, 1);
}

// From
// src/Rendering/0x005861A0_GraphicsStructures_ObjectNodeEmitterSpriteLinked_CreateDrawBatch.cpp
// FUNCTION: 0x005861A0
template <class T> bool GraphicsStructures::ObjectNodeEmitterSpriteLinked<T>::CreateDrawBatch(void *declaration)
{
    this->ReleaseDrawBatch();
    int stride = this->GetVertexStride();
    D3DDriver::VertexStreamBinding elem;
    elem.stream = reinterpret_cast<D3DDriver::D3DVertexStreamDriver *>(g_particleStandardVertexPool->unk24);
    elem.number = 0;
    elem.offset = 0;
    elem.stride = stride;
    ECBase::ECDynArray<D3DDriver::VertexStreamBinding> batch(0);
    batch.push_back(elem);
    Graphics::GraphicsDriver *device = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    this->drawBatch =
        CreateParticleBatch(device, reinterpret_cast<void *>(g_particleStandardVertexPool->unk28), &batch, declaration);
    return true;
}

template bool GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::CreateDrawBatch(
    void *declaration);


