// The original translation unit of the object 0x00563500..0x005657D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias(                                                                                                 \
    "NxMat34.h",                                                                                                       \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
// clang-format off
#pragma include_alias(<NxMat34.h>, <C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h>)
// clang-format on
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#include <cloth/NxCloth.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include "GraphicsStructures/ObjectNodeCloth.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Graphics/ISceneInstance.h"
#include "EclipseGame.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/MaterialObjectManager.h"
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/ObjectNodeClothBlueprint.h"
#include "GraphicsStructures/VertexElement.h"
#include "Physics/IPhysicsScene.h"
#include "Physics/PhysicsCloth.h"
#include "Physics/MeshFootprint.h"
#include "Physics/PhysicsObject.h"
#include "Physics/PhysicsScene.h"
#include "Renderer/VertexStreamList.h"
#include <algorithm>
#include <functional>
#include <new>
#include <string.h>
#include <utility>
#include <vector>
#include "Graphics/IRenderableNode.h"
#include "ECBase/ECString.h"
#include "Graphics/Batch.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Renderer/EclipseUmbraScene.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialPass.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"
#include "ECBase/ECDynArray.h"

extern Eclipse::IGraphicsInternal *g_graphics;

namespace ECMemory
{
void __cdecl Free(void *memory);

}

namespace D3DDriver
{
unsigned int __cdecl VertexElementSizeOf(int type);

}

typedef GraphicsStructures::ObjectNodeCloth::VertexRange RangePair;

typedef ECBase::ECDynArray<RangePair> RangeVec;

template <> inline __declspec(noinline) ECBase::ECDynArray<RangePair>::ECDynArray(unsigned int count)
{
    if (count > 0)
    {
        RangePair value;
        value.first = 0;
        value.second = 0;
        resize(count, value);
    }
}

template <> inline __declspec(noinline) void std::vector<RangePair>::resize(size_type n)
{
    RangePair value;
    value.first = 0;
    value.second = 0;
    resize(n, value);
}

static __forceinline bool HasParentData(const Physics::PhysicsCloth *cloth)
{
    const Physics::MeshFootprint *mesh = static_cast<const Physics::MeshFootprint *>(cloth->meshData);
    return mesh->parentIndicesBegin != 0 || mesh->numParentIndicesPtr != 0;
}

bool __cdecl MaskedFlagsDiffer(unsigned int mask, unsigned int a, unsigned int b);

// FUNCTION: 0x00563500
void GraphicsStructures::ObjectNodeCloth::ClearPhysicsActor()
{
    physicsCloth = 0;
}

// FUNCTION: 0x00563510
void GraphicsStructures::ObjectNodeCloth::UpdateBonePalette()
{
    if (physicsCloth != 0)
    {
        Graphics::Batch *batch = static_cast<Graphics::Batch *>(GetDrawBatch());
        batch->SetElementCount(*static_cast<Physics::MeshFootprint *>(physicsCloth->meshData)->numIndicesPtr);
    }
}

// FUNCTION: 0x00563550
bool GraphicsStructures::ObjectNodeCloth::SetRestMesh(int unused, MeshChunk *prototype, bool tearable)
{
    restMesh = prototype;
    this->tearable = tearable;
    return true;
}

// FUNCTION: 0x00563570
void GraphicsStructures::ObjectNodeCloth::EnableSimulation()
{
    physicsCloth->ClearStatic();
    simulationEnabled = true;
}

// FUNCTION: 0x00563590
void GraphicsStructures::ObjectNodeCloth::DisableSimulation()
{
    physicsCloth->SetStatic();
    simulationEnabled = false;
}

// FUNCTION: 0x005635B0
void GraphicsStructures::ObjectNodeCloth::SetWindEnabled(bool enabled)
{
    windEnabled = enabled;
    if (!enabled && physicsCloth != 0)
    {
        physicsCloth->physicsObject->scene->SetClothParameter(physicsCloth->nxCloth, 0.0f, 0xc);
        physicsCloth->physicsObject->scene->SetClothParameter(physicsCloth->nxCloth, 0.0f, 0xd);
        physicsCloth->physicsObject->scene->SetClothParameter(physicsCloth->nxCloth, 0.0f, 0xe);
    }
}

// FUNCTION: 0x00563620
void GraphicsStructures::ObjectNodeCloth::SetWindSpace(int space)
{
    windSpace = space;
}

// FUNCTION: 0x00563630
void GraphicsStructures::ObjectNodeCloth::ReleaseMeshData(Physics::MeshFootprint *meshData)
{
    if (meshData != 0)
    {
        if (meshData->verticesPosBegin != 0)
        {
            ECMemory::Free(meshData->verticesPosBegin);
            meshData->verticesPosBegin = 0;
        }
        if (meshData->numVerticesPtr != 0)
        {
            ECMemory::Free(meshData->numVerticesPtr);
            meshData->numVerticesPtr = 0;
        }
        if (meshData->indicesBegin != 0)
        {
            ECMemory::Free(meshData->indicesBegin);
            meshData->indicesBegin = 0;
        }
        if (meshData->numIndicesPtr != 0)
        {
            ECMemory::Free(meshData->numIndicesPtr);
            meshData->numIndicesPtr = 0;
        }
        if (meshData->parentIndicesBegin != 0)
        {
            ECMemory::Free(meshData->parentIndicesBegin);
            meshData->parentIndicesBegin = 0;
        }
        if (meshData->numParentIndicesPtr != 0)
        {
            ECMemory::Free(meshData->numParentIndicesPtr);
            meshData->numParentIndicesPtr = 0;
        }
        ECMemory::Free(meshData);
        workingVertices = 0;
        hasUploadedSimulationResults = false;
    }
}

// FUNCTION: 0x005636D0
void GraphicsStructures::ObjectNodeCloth::ReleaseRenderBuffers()
{
    Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
    if (vertexBuffer != 0)
    {
        driver->DestroyStream(vertexBuffer);
        vertexBuffer = 0;
    }
    if (indexBuffer != 0)
    {
        driver->DestroyStream(indexBuffer);
        indexBuffer = 0;
    }
}

// FUNCTION: 0x00563720
void GraphicsStructures::ObjectNodeCloth::FreeVertexDeclaration()
{
    if (vertexDeclaration)
    {
        delete[] vertexDeclaration;
    }
}

// FUNCTION: 0x00563740
bool GraphicsStructures::ObjectNodeCloth::CreateMaterialInstance(void *materialName)
{
    if (materialInstance != 0)
    {
        delete materialInstance;
    }
    Graphics::MaterialObjectManager *manager = Graphics::MaterialObjectManager::Get();
    Graphics::MaterialObjectInstance *instance =
        static_cast<Graphics::MaterialObjectInstance *>(manager->CreateInstance(materialName));
    materialInstance = instance;
    if (instance != 0)
    {
        return true;
    }
    return false;
}

void *GraphicsStructures::ObjectNodeCloth::GetBoundingSphere()
{
    return const_cast<Math::Sphere *>(static_cast<const ObjectNodeCloth *>(this)->GetBoundingSphere());
}

// FUNCTION: 0x00563780
const Math::Sphere *GraphicsStructures::ObjectNodeCloth::GetBoundingSphere() const
{
    return &clothBounds;
}

namespace GraphicsStructures
{
using namespace Graphics;

// FUNCTION: 0x00563790
int ObjectNodeMesh::GetVertexCount()
{
    Batch *batch = static_cast<Batch *>(GetDrawBatch());
    int count = 0;
    if (batch != 0)
    {
        count = batch->GetVertexCount();
    }
    return count;
}

} // namespace GraphicsStructures

// FUNCTION: 0x005637B0
void GraphicsStructures::ObjectNodeCloth::UpdateWorldTransform(void *a, void *matrix, void *c)
{
    ObjectNode::UpdateWorldTransform(a, matrix, c);
    if (!physicsCloth)
    {
        return;
    }
    if (physicsCloth->IsDynamic() || simulationEnabled)
    {
        if (static_cast<Physics::IPhysicsScene *>(owner->GetScene()->GetPhysicsScene(0))->vfunction28())
        {
            return;
        }
    }
    Math::Matrix4x4f *world = static_cast<Math::Matrix4x4f *>(matrix);
    if (memcmp(world, &simulationWorldMatrix, 64) != 0)
    {
        Math::Matrix4x4f copy;
        Math::Matrix4x4f inverse;
        Math::Matrix4x4f result;
        simulationWorldMatrix.InverseRigid(&inverse.m00);
        copy = *world;
        // Exe quirk (0x005637B0): computes the delta matrix `result` and never uses it.
        Math::Matrix4x4f::Multiply(&result, &copy, &inverse);
        simulationWorldMatrix = copy;
        physicsCloth->ClearStatic();
        physicsCloth->WakeUp();
        simulationTransformChanged = true;
    }
}

static __forceinline const float *ScaleComponents(const Math::Vector4f &scale)
{
    return &scale.x;
}

struct ClothWindUpdate
{
    ClothWindUpdate()
    {
    }
    Math::Vector4f wind;
    Math::Vector4f position;
};

// FUNCTION: 0x00563950
void GraphicsStructures::ObjectNodeCloth::Update()
{
    float scale;
    Vector3 *windPosition;
    NxCloth *cloth;
    Math::Vector4f cameraOffset;
    ClothWindUpdate windUpdate;
    Math::Vector4f rotatedWind;

    physicsCloth->GetBoundingSphere(&clothBounds);
    if (boundSphere == 0)
    {
        boundSphere = new Math::Sphere;
    }
    *boundSphere = clothBounds;

    Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
    if (scene != 0)
    {
        cameraOffset.x = 0.0f;
        cameraOffset.y = 0.0f;
        cameraOffset.z = 0.0f;
        Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(scene->GetCamera());
        if (camera != 0)
        {
            camera->GetPosition(&cameraOffset.x);
            cameraOffset.v = _mm_sub_ps(cameraOffset.v, clothBounds.center.v);
            scale = cameraOffset.y * cameraOffset.y + cameraOffset.x * cameraOffset.x + cameraOffset.z * cameraOffset.z;
            if (s_updateDistanceSq < scale)
            {
                beyondUpdateDistance = true;
            }
            else
            {
                beyondUpdateDistance = false;
            }
        }
    }

    ObjectNode *node = this;
    node->UpdateUmbraObjectBounds(static_cast<void **>(umbraBlock));
    scale = clothBounds.radius;
    Math::Matrix4x4f::FromQuaternionTranslationScale(&windWorldMatrix, &Math::VectorUA4f::UnitW()->x,
                                                     &clothBounds.center.x,
                                                     ScaleComponents(Math::Vector4f(scale, scale, scale)));

    if (!simulationEnabled)
    {
        if (simulationTransformChanged)
        {
            physicsCloth->PutToSleep();
            physicsCloth->SetStatic();
            simulationResultsPending = true;
            simulationTransformChanged = false;
        }
        return;
    }

    if (!static_cast<Physics::IPhysicsScene *>(owner->GetScene()->GetPhysicsScene(0))->vfunction28())
    {
        simulationResultsPending = true;
        simulationEnabled = false;
        return;
    }

    if ((owner->GetFlags() & 0x20) == 0 || !simulateGate || unk5B0 || beyondUpdateDistance)
    {
        if (physicsCloth->IsDynamic())
        {
            physicsCloth->SetStatic();
        }
        return;
    }
    if (!physicsCloth->IsDynamic())
    {
        physicsCloth->WakeUp();
        physicsCloth->ClearStatic();
    }
    owner->placeChanged = true;
    owner->transformsPending = true;
    windDeltaTime = static_cast<float>(g_graphics->sceneTime * 0.0010000000474974513);

    if (!(*physicsCloth->footprint->numIndicesPtr > 0))
    {
        return;
    }
    cloth = physicsCloth->nxCloth;
    if (!windEnabled)
    {
        simulationResultsPending = true;
        return;
    }

    windUpdate.position.x = 0.0f;
    windUpdate.position.y = 0.0f;
    windUpdate.position.z = 0.0f;
    windUpdate.position.w = 1.0f;
    node->GetWorldTranslation(&windUpdate.position.x);
    ClothWind *clothWind = &wind;
    windPosition =
        static_cast<Vector3 *>(reinterpret_cast<Vector3 *>(&cameraOffset)->FromHomogeneous(&windUpdate.position));
    clothWind->Update(windDeltaTime, windPosition);
    clothWind->GetWindVector(&windUpdate.wind.x);
    if (windSpace == 1)
    {
        Quaternion orientation = owner->GetOrientation();
        const Vector3 *result = Quaternion::RotateVector(reinterpret_cast<Vector3 *>(&rotatedWind), &orientation,
                                                         reinterpret_cast<const Vector3 *>(&windUpdate.wind));
        windUpdate.wind.v = *reinterpret_cast<const __m128 *>(result);
    }
    physicsCloth->physicsObject->scene->SetClothParameter(cloth, windUpdate.wind.x, 0xc);
    physicsCloth->physicsObject->scene->SetClothParameter(cloth, windUpdate.wind.y, 0xd);
    physicsCloth->physicsObject->scene->SetClothParameter(cloth, windUpdate.wind.z, 0xe);
    physicsCloth->nxCloth->wakeUp(0.39999998f);
    simulationResultsPending = true;
}

// FUNCTION: 0x00563D60
bool GraphicsStructures::ObjectNodeCloth::CreateRenderBuffers(Physics::MeshFootprint *meshData)
{
    ReleaseRenderBuffers();
    if (meshData->verticesPosBegin != 0 && meshData->verticesNormalBegin != 0 && meshData->indicesBegin != 0 &&
        vertexStride != 0)
    {
        vertexBuffer = 0;
        indexBuffer = 0;
        D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver *dev = mgr->GetCurrentDriver();
        vertexBuffer = static_cast<D3DDriver::D3DVertexStream *>(
            dev->CreateVertexStream(0, meshData->maxVertices * vertexStride, 3, 1, 0, 0));
        indexBuffer = dev->CreateIndexStream(0, meshData->maxIndices * 4, 3, 1);
        if (indexBuffer != 0 && vertexBuffer != 0)
        {
            return true;
        }
        ReleaseRenderBuffers();
    }
    return false;
}

// FUNCTION: 0x00563E20
bool GraphicsStructures::ObjectNodeCloth::BuildVertexDeclaration(void *vertexElements)
{
    FreeVertexDeclaration();
    unsigned int count = CountVertexElements(vertexElements);
    vertexDeclaration = new VertexElement[count];
    if (vertexDeclaration == 0)
    {
        return false;
    }
    memcpy((void *)vertexDeclaration, vertexElements, count * sizeof(VertexElement));
    if (count - 1 > 0)
    {
        unsigned int nextElement = 1;
        for (unsigned int offset = 0; offset < count - 1; ++offset)
        {
            if (vertexDeclaration[offset].usage == 0 || vertexDeclaration[offset].usage == 3)
            {
                int diff =
                    D3DDriver::VertexElementSizeOf(vertexDeclaration[offset].type) - D3DDriver::VertexElementSizeOf(2);
                vertexDeclaration[offset].type = 2;
                if (nextElement < count)
                {
                    unsigned int remaining = count - nextElement;
                    unsigned int next = offset + 1;
                    do
                    {
                        VertexElement *element = vertexDeclaration + next;
                        if (element->stream != -1)
                        {
                            element->offset -= diff;
                        }
                        ++next;
                        --remaining;
                    } while (remaining != 0);
                }
            }
            ++nextElement;
        }
    }
    return true;
}

// FUNCTION: 0x00563F80
void GraphicsStructures::ObjectNodeCloth::CollectResourceFootprint(void *visitor)
{
    Graphics::MemoryFootprintTally *tally = static_cast<Graphics::MemoryFootprintTally *>(visitor);
    unsigned int saved = tally->flags;
    tally->flags = 0x10;
    ObjectNode::CollectResourceFootprint(visitor);
    if (vertexBuffer != 0)
    {
        vertexBuffer->CollectResourceFootprint(tally);
    }
    if (indexBuffer != 0)
    {
        indexBuffer->CollectResourceFootprint(tally);
    }
    tally->flags = saved;
}

// FUNCTION: 0x005641B0
bool GraphicsStructures::ObjectNodeCloth::CopyParentVertexData()
{
    if (HasParentData(physicsCloth))
    {
        Physics::MeshFootprint *mesh = static_cast<Physics::MeshFootprint *>(physicsCloth->meshData);
        unsigned int numVertices = *mesh->numVerticesPtr;
        char *dst = static_cast<char *>(workingVertices);
        const unsigned int *parentPtr = static_cast<const unsigned int *>(mesh->parentIndicesBegin) + restVertexCount;
        for (unsigned int v = 0; v < numVertices; ++v)
        {
            char *src = static_cast<char *>(workingVertices) + (*parentPtr) * vertexStride;
            unsigned int rangeCount = uvRanges.size();
            for (unsigned int i = 0; i < rangeCount; ++i)
            {
                memcpy(dst + uvRanges[i].first, src + uvRanges[i].first, uvRanges[i].second);
            }
        }
        restVertexCount = numVertices;
    }
    return true;
}

static __forceinline void *GetVertexShadowForUpload(D3DDriver::D3DVertexStream *stream, unsigned int size)
{
    stream->t.a = size;
    stream->t.b = 0;
    stream->t.c = 1;
    return stream->GetShadowCopy();
}

static __forceinline void *GetIndexShadowForUpload(Graphics::IndexRenderStream *stream, unsigned int size)
{
    _ReadWriteBarrier();
    stream->t.a = size;
    stream->t.b = 0;
    stream->t.c = 1;
    return stream->GetShadowCopy();
}

// FUNCTION: 0x00564300
void GraphicsStructures::ObjectNodeCloth::UploadSimulationResults()
{
    if (*physicsCloth->footprint->numIndicesPtr > 0)
    {
        CopyParentVertexData();
        D3DDriver::D3DGraphicsDriverManager *manager = D3DDriver::D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver *driver = manager->GetCurrentDriver();

        unsigned int vertexBytes = *physicsCloth->footprint->numVerticesPtr * vertexStride;
        D3DDriver::D3DVertexStream *stream = vertexBuffer;
        _ReadWriteBarrier();
        void *dst = GetVertexShadowForUpload(stream, vertexBytes);
        memcpy(dst, physicsCloth->footprint->verticesPosBegin, *physicsCloth->footprint->numVerticesPtr * vertexStride);
        dst = driver->LockBuffer(vertexBuffer, 0, 0, 1);
        memcpy(dst, physicsCloth->footprint->verticesPosBegin, *physicsCloth->footprint->numVerticesPtr * vertexStride);
        driver->UnlockBuffer(vertexBuffer);

        unsigned int indexBytes = *physicsCloth->footprint->numIndicesPtr * 4;
        dst = GetIndexShadowForUpload(indexBuffer, indexBytes);
        memcpy(dst, physicsCloth->footprint->indicesBegin, *physicsCloth->footprint->numIndicesPtr * 4);
        dst = driver->LockBuffer(indexBuffer, 0, 0, 1);
        memcpy(dst, physicsCloth->footprint->indicesBegin, *physicsCloth->footprint->numIndicesPtr * 4);
        driver->UnlockBuffer(indexBuffer);

        hasUploadedSimulationResults = true;
        simulationResultsPending = false;
    }
}

// FUNCTION: 0x00564700
void GraphicsStructures::ObjectNodeCloth::Render(void *context)
{
    if (simulationResultsPending)
    {
        UploadSimulationResults();
    }
    if (hasUploadedSimulationResults)
    {
        UpdateBonePalette();
        materialInstance->Render(GetDrawBatch(), context, instanceCount);
    }
}

// FUNCTION: 0x00564760
void GraphicsStructures::ObjectNodeCloth::RenderPasses(void *context, void *pass, void *index)
{
    if (simulationResultsPending)
    {
        UploadSimulationResults();
    }
    if (hasUploadedSimulationResults)
    {
        materialInstance->RenderPasses(GetDrawBatch(), context, instanceCount,
                                       static_cast<Graphics::MaterialPass *>(pass),
                                       reinterpret_cast<unsigned int>(index));
    }
}

// FUNCTION: 0x00564810
GraphicsStructures::ObjectNodeCloth::~ObjectNodeCloth()
{
    if (physicsCloth != 0)
    {
        physicsCloth->simulatableNode = 0;
    }
    ReleaseRenderBuffers();
    FreeVertexDeclaration();
    ObjectNode::ReleaseDrawBatch();
}

// FUNCTION: 0x00564940
int GraphicsStructures::ObjectNodeCloth::GetKind()
{
    return 10;
}

namespace GraphicsStructures
{
// FUNCTION: 0x00564950
int ObjectNodeMesh::GetRoomId()
{
    return GetAssignedRoomId();
}

} // namespace GraphicsStructures

// FUNCTION: 0x00564980
float *GraphicsStructures::ObjectNodeCloth::GetWorldMatrix()
{
    return static_cast<float *>(Math::Matrix4x4f::GetIdentity());
}

// FUNCTION: 0x00564EB0
GraphicsStructures::ObjectNodeCloth::ObjectNodeCloth(void *owner, void *blueprint)
    : ObjectNode(static_cast<Object *>(owner), static_cast<ObjectNodeBlueprint *>(blueprint)), blueprintFlag(false),
      physicsCloth(0), restMesh(0), tearable(false), uvRanges(0), vertexDeclaration(0),
      simulationWorldMatrix(reinterpret_cast<const float *>(Math::Matrix4x4f::GetIdentity())), vertexStride(0),
      simulationResultsPending(false), hasUploadedSimulationResults(false), simulateGate(true), simulationEnabled(true),
      simulationTransformChanged(false), workingVertices(0), restVertexCount(0), vertexBuffer(0), indexBuffer(0),
      windEnabled(false), windSpace(1),
      windWorldMatrix(reinterpret_cast<const float *>(Math::Matrix4x4f::GetIdentity())), unk5B0(false),
      beyondUpdateDistance(false), windDeltaTime(0.0f)
{
    if (EclipseGame::Get() != 0)
    {
        if (EclipseGame::Get()->f258 != 0)
        {
            s_updateDistanceSq = 2147483648.0f;
        }
    }
}

// FUNCTION: 0x005650E0
bool GraphicsStructures::ObjectNodeCloth::CreateDrawBatch(Physics::MeshFootprint *meshData)
{
    ObjectNode::ReleaseDrawBatch();
    if (meshData != 0 && vertexBuffer != 0 && indexBuffer != 0)
    {
        Renderer::VertexStreamEntry elem;
        elem.stream = vertexBuffer;
        elem.offset = 0;
        elem.byteOffset = 0;
        elem.stride = meshData->verticesPosByteStride;
        ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
        streams.push_back(elem);
        Graphics::GraphicsDriver *device = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
        drawBatch = device->CreateIndexedBatch(indexBuffer, &streams, 0, 0, 0, 0, 0, vertexDeclaration,
                                               meshData->maxVertices, 0, 1);
        return true;
    }
    return false;
}

// FUNCTION: 0x005651F0
void GraphicsStructures::ObjectNodeCloth::CollectVertexRanges(VertexElement *elements, int *outOffset, RangeVec *ranges)
{
    if (outOffset != 0)
    {
        *outOffset = -1;
    }

    int *elem = (int *)elements;
    RangeVec *vec = (RangeVec *)ranges;
    bool found = false;

    if (*elem != -1)
    {
        elem += 3;
        do
        {
            int usage = elem[0];
            if (usage == 3)
            {
                if (!found)
                {
                    if (outOffset != 0)
                    {
                        *outOffset = elem[-2];
                    }
                    found = true;
                }
            }
            else if (usage == 5 && elem[-3] == 0)
            {
                RangePair pr;
                pr.second = D3DDriver::VertexElementSizeOf(elem[-1]);
                pr.first = elem[-2];
                vec->push_back(pr);
            }
            elem += 6;
        } while (elem[-3] != -1);
    }

    if (vec->size() > 0)
    {
        std::sort(vec->begin(), vec->end(), std::less<RangePair>());
        int count = (int)vec->size();
        for (int i = 0; i < count - 1; ++i)
        {
            if ((*vec)[i + 1].first == (*vec)[i].first + (*vec)[i].second)
            {
                (*vec)[i].second += (*vec)[i + 1].second;
                vec->VectorEraseAt(i + 1);
            }
        }
    }
}

namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(VertexElement *elements);

}

static __forceinline GraphicsStructures::VertexElement *GetVertexElements(const GraphicsStructures::MeshChunk &mesh)
{
    return mesh.vertexElements;
}

// FUNCTION: 0x005653A0
Physics::MeshFootprint *GraphicsStructures::ObjectNodeCloth::CreateMeshData()
{
    int normalOffset;
    if (!BuildVertexDeclaration(GetVertexElements(*restMesh)))
    {
        return 0;
    }

    vertexStride = GetVertexStride(vertexDeclaration);
    uvRanges.resize(0);
    {
        int collectedOffset;
        CollectVertexRanges(vertexDeclaration, &collectedOffset, &uvRanges);
        normalOffset = collectedOffset;
    }

    unsigned int restCount = restMesh->vertexCount;
    unsigned int maxVertices = ((tearable != 0) + 1) * restCount;
    unsigned int bytes = vertexStride * maxVertices;
    workingVertices = new unsigned char[bytes];
    memset(workingVertices, 0, vertexStride * maxVertices);

    Physics::MeshFootprint *meshData = new Physics::MeshFootprint;
    meshData->verticesPosBegin = workingVertices;
    meshData->verticesNormalBegin = (normalOffset == -1) ? 0 : (static_cast<char *>(workingVertices) + normalOffset);
    meshData->verticesPosByteStride = vertexStride;
    meshData->verticesNormalByteStride = normalOffset == -1 ? 0 : vertexStride;
    meshData->maxVertices = maxVertices;
    meshData->numVerticesPtr = new unsigned int(0);

    unsigned int indexCount = restMesh->indexCount;
    meshData->indicesBegin = new unsigned int[indexCount];
    meshData->indicesByteStride = sizeof(unsigned int);
    meshData->maxIndices = indexCount;
    meshData->numIndicesPtr = new unsigned int(0);

    if (meshData->verticesPosBegin == 0 || meshData->numVerticesPtr == 0 || meshData->indicesBegin == 0 ||
        meshData->numIndicesPtr == 0)
    {
        ReleaseMeshData(meshData);
        return 0;
    }

    if (tearable)
    {
        meshData->parentIndicesBegin = new unsigned int[maxVertices];
        meshData->parentIndicesByteStride = sizeof(unsigned int);
        meshData->maxParentIndices = maxVertices;
        meshData->numParentIndicesPtr = new unsigned int(0);
        if (meshData->parentIndicesBegin == 0 || meshData->numParentIndicesPtr == 0)
        {
            ReleaseMeshData(meshData);
            return 0;
        }
    }

    RangeVec srcRanges(0);
    CollectVertexRanges(GetVertexElements(*restMesh), 0, &srcRanges);
    unsigned int srcStride = GetVertexStride(GetVertexElements(*restMesh));

    char *dst = static_cast<char *>(workingVertices);
    const char *src = static_cast<const char *>(restMesh->indexData);
    unsigned int copyCount = restMesh->vertexCount;
    for (unsigned int v = 0; v < copyCount; ++v)
    {
        unsigned int rangeCount = uvRanges.size();
        for (unsigned int r = 0; r < rangeCount; ++r)
        {
            memcpy(dst + uvRanges[r].first, src + srcRanges[r].first, srcRanges[r].second);
        }
        dst += vertexStride;
        src += srcStride;
    }

    restVertexCount = restMesh->vertexCount;
    *meshData->numVerticesPtr = 0;
    *meshData->numIndicesPtr = 0;
    return meshData;
}

// FUNCTION: 0x00565740
void GraphicsStructures::ObjectNodeCloth::CreatePhysicsActors(void *physicsObject)
{
    ObjectNode::CreatePhysicsActors(physicsObject);
    Physics::MeshFootprint *meshData = CreateMeshData();
    if (meshData != 0)
    {
        if (!CreateRenderBuffers(meshData))
        {
            ReleaseMeshData(meshData);
            return;
        }
        if (!CreateDrawBatch(meshData))
        {
            ReleaseMeshData(meshData);
            return;
        }
        ObjectNodeClothBlueprint *clothBlueprint = blueprint->GetClothBlueprint();
        physicsCloth = static_cast<Physics::PhysicsObject *>(physicsObject)
                           ->CreateCloth(reinterpret_cast<Physics::ClothDesc *>(clothBlueprint->clothDesc),
                                         static_cast<Physics::PhysicsCloth *>(GetName()), meshData);
    }
}

float GraphicsStructures::ObjectNodeCloth::s_updateDistanceSq = 10000.0f;

// Overrides with the same code as a sibling class's (the linker folded each pair).
namespace GraphicsStructures
{
using namespace Graphics;
IRenderable *GraphicsStructures::ObjectNodeCloth::GetOwnerRenderable()
{
    return owner;
}

Graphics::IBaseObject *GraphicsStructures::ObjectNodeCloth::GetOwnerObject()
{
    return owner;
}

int GraphicsStructures::ObjectNodeCloth::GetPrimitiveCount()
{
    Batch *batch = static_cast<Batch *>(GetDrawBatch());
    int count = 0;
    if (batch != 0)
    {
        count = batch->GetPrimitiveCount();
    }
    return count;
}

void *GraphicsStructures::ObjectNodeCloth::GetMaterialInstance()
{
    return materialInstance;
}

int GraphicsStructures::ObjectNodeCloth::GetVertexCount()
{
    Batch *batch = static_cast<Batch *>(GetDrawBatch());
    int count = 0;
    if (batch != 0)
    {
        count = batch->GetVertexCount();
    }
    return count;
}

int GraphicsStructures::ObjectNodeCloth::GetRoomId()
{
    return GetAssignedRoomId();
}

bool GraphicsStructures::ObjectNodeCloth::RemoveTextureParameter(void *name)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->RemoveTextureParameter(name);
    }
    return true;
}

void *GraphicsStructures::ObjectNodeCloth::GetName()
{
    return ObjectNode::GetName();
}

} // namespace GraphicsStructures
// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GraphicsStructures::ObjectNodeCloth::slot0F()
{
    return 1;
}

// folded in the exe with GraphicsStructures::ObjectNodeCloth::GetWorldMatrix (0x00564980)
float *GraphicsStructures::ObjectNodeCloth::GetModelWorldMatrix()
{
    return static_cast<float *>(Math::Matrix4x4f::GetIdentity());
}

// folded in the exe with Graphics::MaterialTechnique::GetPasses (0x0050FC90)
Renderer::LightState *GraphicsStructures::ObjectNodeCloth::GetLightState()
{
    return &lightState;
}
