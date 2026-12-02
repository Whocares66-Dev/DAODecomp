#include "ResourceHandle.h"
#include "GraphicsStructures/ObjectNodeMeshBlueprint.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "GraphicsStructures/ObjectNodeVFXMesh.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/Object.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/IRenderableNode.h"
#include "Renderer/VertexStreamList.h"

#include "D3DDriver/D3DIndexStreamDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/Texture.h"
#include "Math/Float4.h"

#include <intrin.h>
#include <new>
#include <string.h>
#include "Renderer/LightStatePool.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "GraphicsStructures/ByteBuffer.h"
#include "GraphicsStructures/Morph.h"
#include "GUI/HeadPreset.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"

template <> ECBase::ECDynArray<void *>::ECDynArray(unsigned int);
template <> __forceinline ECBase::ECDynArray<void *>::~ECDynArray()
{
}
template <> void std::vector<void *>::_Tidy() throw();
template <> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString &);

namespace GraphicsStructures
{

static __forceinline void CollectTextureFootprint(Multithreading::SynchSafePointer<void> &texture, void *collector)
{
    if (texture.IsValid())
    {
        static_cast<Graphics::Texture *>(texture.Get())->CollectResourceFootprint(reinterpret_cast<int>(collector));
    }
}

// FUNCTION: 0x0057CC30
void ObjectNodeMeshBlueprint::AttachToObject(void *owner, void *node)
{
    Object *object = static_cast<Object *>(owner);
    ObjectNodeMesh *mesh = static_cast<ObjectNodeMesh *>(node);
    if (object->lightState == 0)
    {
        GraphicsStructuresManager *manager = GraphicsStructuresManager::Get();
        Renderer::LightStatePool *pool = reinterpret_cast<Renderer::LightStatePool *>(manager);
        mesh->lightState1BC = pool->AcquireConstructed();
        return;
    }
    mesh->lightState1BC = object->lightState;
}

// FUNCTION: 0x0057CC70
void ObjectNodeMeshBlueprint::CollectResourceFootprint(void *collector)
{
    ObjectNodeBlueprint::CollectResourceFootprint(collector);
    CollectTextureFootprint(diffuseMap, collector);
    CollectTextureFootprint(normalMap, collector);
    CollectTextureFootprint(specularMask, collector);
    CollectTextureFootprint(tintMask, collector);
    CollectTextureFootprint(heraldryMap, collector);
    Graphics::MemoryFootprintTally *tally = static_cast<Graphics::MemoryFootprintTally *>(collector);
    if (indexBuffer != 0)
    {
        static_cast<Graphics::IndexRenderStream *>(indexBuffer)->CollectResourceFootprint(tally);
    }
    if (vertexBuffer != 0)
    {
        static_cast<D3DDriver::D3DVertexStream *>(vertexBuffer)->CollectResourceFootprint(tally);
    }
}

// FUNCTION: 0x0057CD50
void ObjectNodeMeshBlueprint::GetMemoryFootprint(int *a, int *b)
{
    int localA;
    int localB;
    *a = 0;
    *b = 0;
    *a += sizeof(ObjectNodeMeshBlueprint);
    *a += materialName.size() * sizeof(wchar_t);
    *a += meshName.size() * sizeof(wchar_t);
    ObjectNodeBlueprint::GetMemoryFootprint(&localA, &localB);
    *a += localA;
    *b += localB;
}

// FUNCTION: 0x0057CDB0
ObjectNodeMeshBlueprint::~ObjectNodeMeshBlueprint()
{
    if (drawBatch != 0)
    {
        Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
        driver->DestroyBatch(drawBatch);
        drawBatch = 0;
    }
}

// FUNCTION: 0x0057CEB0
unsigned ObjectNodeMeshBlueprint::GetNodeSize()
{
    return ((isVFXMesh != 0 ? -1 : 0) & 0x10) + sizeof(ObjectNodeMeshBlueprint);
}

// FUNCTION: 0x0057CED0
unsigned char ObjectNodeMeshBlueprint::GetByte_0x1A4()
{
    return unk1A4;
}

// FUNCTION: 0x0057CEE0
unsigned char ObjectNodeMeshBlueprint::GetByte_0x1A8()
{
    return unk1A8;
}

// FUNCTION: 0x0057CEF0
unsigned char ObjectNodeMeshBlueprint::GetByte_0x1A9()
{
    return unk1A9;
}

// FUNCTION: 0x0057CF00
unsigned char ObjectNodeMeshBlueprint::GetUseVariationTint()
{
    return useVariationTint;
}

// FUNCTION: 0x0057CF30
void ObjectNodeMeshBlueprint::CollectMaterialNames(std::vector<std::wstring> *names)
{
    // The inherited declaration still uses std::wstring. Its callers pass a
    // vector of ECStrings.
    std::vector<ECBase::ECString> *materialNames = reinterpret_cast<std::vector<ECBase::ECString> *>(names);
    if (!materialName.empty())
    {
        if (!materialName.EndsWithNoCase(L".mao", 4))
        {
            materialNames->push_back(materialName + L".mao");
        }
        else
        {
            materialNames->push_back(materialName);
        }
    }
    ObjectNodeBlueprint::CollectMaterialNames(names);
}

// The executable constructs these five ECStrings in CRT startup routines
// (0x00ACFAA0..0x00ACFB20).
ECBase::ECString s_diffuseName(L"mml_tDiffuse");
ECBase::ECString s_normalMapName(L"mml_tNormalMap");
ECBase::ECString s_specularMaskName(L"mml_tSpecularMask");
ECBase::ECString s_tintMaskName(L"mml_tTintMask");
ECBase::ECString s_heraldryMapName(L"mml_tHeraldryMap");

static __forceinline Graphics::RenderStream *GetIndexBuffer(const GraphicsStructures::Mesh &mesh)
{
    return mesh.deviceBuffer1;
}

static __forceinline Graphics::RenderStream *GetVertexBuffer(const GraphicsStructures::Mesh &mesh)
{
    return mesh.deviceBuffer0;
}

static __forceinline GraphicsStructures::ObjectNodeMesh *ConstructMeshNode(
    GraphicsStructures::ObjectNodeMeshBlueprint *self, char **cursor, GraphicsStructures::Object *owner)
{
    GraphicsStructures::ObjectNodeMesh *node = static_cast<GraphicsStructures::ObjectNodeMesh *>(
        GraphicsStructures::ObjectNodeMesh::Construct(*cursor, owner, self));
    *cursor += sizeof(GraphicsStructures::ObjectNodeMesh);
    return node;
}

// FUNCTION: 0x0057D010
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeMeshBlueprint::Instantiate(
    char **cursor, void *aux, Object *owner, Object *crustTarget, ObjectBlueprint *blueprint, int *driverArg)
{
    Graphics::GraphicsDriver *driver = reinterpret_cast<Graphics::GraphicsDriver *>(driverArg);
    ObjectNodeMesh *node;
    if (!isVFXMesh)
    {
        node = ConstructMeshNode(this, cursor, owner);
    }
    else
    {
        node = static_cast<ObjectNodeMesh *>(ObjectNodeVFXMesh::Construct(*cursor, owner, this));
        *cursor += sizeof(ObjectNodeVFXMesh);
        memcpy((void *)(&static_cast<ObjectNodeVFXMesh *>(node)->field1D0), &vfxColor, sizeof(vfxColor));
    }
    node->byte1C8 = unk1A4;

    if (!boundingShape)
    {
        node->instantiated = 1;
    }
    else
    {
        if (unk1AB)
        {
            Graphics::IRenderableNode *render = node;
            unsigned int old = node->flags;
            _ReadWriteBarrier();
            unsigned int value = old | 0x400;
            render->flags = value;
            if (value != old)
            {
                render->SyncUmbraProperties(old);
            }
        }

        if (!blueprint->meshes.empty())
        {
            indexBuffer = GetIndexBuffer(*blueprint->GetMesh(meshIndex)->Get());
            _ReadWriteBarrier();
            vertexBuffer = GetVertexBuffer(*blueprint->GetMesh(meshIndex)->Get());
        }

        MeshChunk *chunk = boundingShape;
        Graphics::RenderStream *buffer = vertexBuffer;
        _ReadWriteBarrier();
        unsigned int stride = chunk->vertexSize;
        int offset = chunk->vertexByteOffset;
        Renderer::VertexStreamEntry stream;
        stream.stream = buffer;
        stream.offset = 0;
        stream.stride = stride;
        stream.unk8 = offset;
        ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
        streams.push_back(stream);

        if (!drawBatch)
        {
            MeshChunk *mesh = boundingShape;
            if (mesh->indexCount > 0)
            {
                drawBatch = driver->CreateIndexedBatch(indexBuffer, &streams, mesh->indexCount, mesh->primitiveType,
                                                       mesh->baseVertex, mesh->startIndex, 0, mesh->vertexElements,
                                                       vertexCount, 0, false);
            }
            else
            {
                drawBatch = driver->CreateBatch(&streams, vertexCount, mesh->primitiveType, mesh->baseVertex,
                                                mesh->vertexElements, 0);
            }
        }

        node->CreateMaterialInstance(&materialName);
        Graphics::MaterialObjectInstance *material =
            static_cast<Graphics::MaterialObjectInstance *>(node->GetMaterialInstance());
        if (material)
        {
            material->ApplyDeclaredTextures(L"");
            if (diffuseMap.target)
                material->SetTextureParameterFromHandle(&s_diffuseName, &diffuseMap);
            if (normalMap.target)
                material->SetTextureParameterFromHandle(&s_normalMapName, &normalMap);
            if (specularMask.target)
                material->SetTextureParameterFromHandle(&s_specularMaskName, &specularMask);
            if (tintMask.target)
                material->SetTextureParameterFromHandle(&s_tintMaskName, &tintMask);
            if (heraldryMap.target)
                material->SetTextureParameterFromHandle(&s_heraldryMapName, &heraldryMap);
        }

        if (unk1C0.InlineSize() != 0)
        {
            unsigned int n = 3 * unk1C0.InlineSize();
            node->ptr1B0 = reinterpret_cast<int>(new Math::Float4[n]);
            node->word1B4 = static_cast<unsigned short>(n);
        }
    }

    InitNode(owner, aux, node, driver);
    unsigned int count = children.size();
    unsigned int i = 0;
    _ReadWriteBarrier();
    if (count > 0)
    {
        do
        {
            ObjectNode *child = children[i]->Instantiate(cursor, aux, owner, crustTarget, blueprint, driverArg);
            if (child)
                node->AddChild(child);
            ++i;
        } while (i < count);
    }

    if (!node->instantiated && node->materialInstance)
    {
        owner->AddRenderableNode(static_cast<Graphics::IRenderableNode *>(node));
    }
    if (boundingShape)
    {
        node->instanceCount = boundingShape->instanceCount;
    }
    return node;
}

// FUNCTION: 0x0057D7D0
ObjectNodeMeshBlueprint::ObjectNodeMeshBlueprint() : vfxColor(0.0f, 0.0f, 0.0f, 0.0f)
{
    Math::Float4 tint;
    tint.x = 1.0f;
    tint.y = 1.0f;
    tint.z = 1.0f;
    tint.w = 1.0f;
    boundingShape = 0;
    vertexCount = 0;
    unk1A4 = 0;
    unk1A5 = 0;
    unk1A6 = 0;
    unk1A7 = 0;
    unk1A8 = 0;
    unk1A9 = 0;
    meshIndex = 0;
    isVFXMesh = 0;
    // Copy the tint as four ordered 32-bit stores.
    const unsigned int *source = reinterpret_cast<const unsigned int *>(&tint);
    volatile unsigned int *destination = reinterpret_cast<volatile unsigned int *>(&vfxColor);
    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
    destination[3] = source[3];
    useVariationTint = 0;
    unk1AB = 0;
}

} // namespace GraphicsStructures

#include "GraphicsStructures/ObjectNodeMesh.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Morph.h"
#include "Renderer/VertexStreamList.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
namespace GraphicsStructures
{
void *GroupVertexElementsByStream(VertexElement *, unsigned);
unsigned GetVertexStride(VertexElement *);
} // namespace GraphicsStructures

// FUNCTION: 0x0057D430
void GraphicsStructures::ObjectNodeMeshBlueprint::ApplyMorphVertices(ObjectNodeMesh *node,
                                                                     Graphics::RenderStream *indexBuffer,
                                                                     Graphics::RenderStream *vertexBuffer)
{
    Renderer::VertexStreamEntry e;
    ECBase::ECDynArray<Renderer::VertexStreamEntry> list(0);
    Multithreading::SynchSafePointer<Morph> *counter;
    Morph::NodeInfo *entry;
    ECBase::ECString *key;
    Morph *morph;
    e.stream = vertexBuffer;
    int n1 = list.InlineSize();
    e.number = n1;
    unsigned int stride0 = boundingShape->vertexSize;
    unsigned int kind0 = boundingShape->vertexByteOffset;
    e.byteOffset = kind0;
    e.stride = stride0;
    list.push_back(e);
    void *param3 = 0;
    counter = node->owner->GetMorphSafePointer();
    if (counter->target != 0)
    {
        key = GetAddress_0xC0();
        morph = counter->Get();
        entry = morph->nodes.FindOrDefault(*key);
        if (entry->vertexStream != 0)
        {
            unsigned int id = entry->vertexCount;
            if (id == boundingShape->vertexCount)
            {
                e.stream = entry->vertexStream;
                int n2 = list.InlineSize();
                e.number = n2;
                VertexElement *morphDecl = entry->vertexDeclaration;
                const unsigned int stride = GetVertexStride(morphDecl);
                e.stride = stride;
                e.byteOffset = 0;
                list.push_back(e);
                unsigned int nVert = CountVertexElements(boundingShape->vertexElements);
                VertexElement *morphElements = entry->vertexDeclaration;
                unsigned int nEntry = CountVertexElements(morphElements);
                GraphicsStructures::VertexElement *elems = new GraphicsStructures::VertexElement[nVert];
                unsigned int count = nVert - 1;
                for (unsigned int i = 0; i < count; ++i)
                {
                    elems[i].type = boundingShape->vertexElements[i].type;
                    elems[i].method = boundingShape->vertexElements[i].method;
                    elems[i].offset = boundingShape->vertexElements[i].offset;
                    elems[i].stream = boundingShape->vertexElements[i].stream;
                    elems[i].usage = boundingShape->vertexElements[i].usage;
                    elems[i].usageIndex = boundingShape->vertexElements[i].usageIndex;
                    for (unsigned int j = 0; j < nEntry - 1; ++j)
                    {
                        if (entry->vertexDeclaration[j].usage == boundingShape->vertexElements[i].usage &&
                            entry->vertexDeclaration[j].usageIndex == boundingShape->vertexElements[i].usageIndex)
                        {
                            elems[i].offset = entry->vertexDeclaration[j].offset;
                            elems[i].stream = n2;
                            break;
                        }
                    }
                }
                elems[nVert - 1].stream = -1;
                param3 = GroupVertexElementsByStream(elems, nVert - 1);
            }
        }
    }
    vertexCount = boundingShape->vertexCount;
    D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver *pGVar8 = mgr->GetCurrentDriver();
    if (node->drawBatch != 0)
    {
        Graphics::GraphicsDriver *sub = Graphics::GetSubmitDriver();
        sub->DestroyBatch(node->drawBatch);
        node->drawBatch = 0;
    }
    if (counter->target != 0)
    {
        void *pvVar4 = param3 ? param3 : boundingShape->vertexElements;
        if ((unsigned)boundingShape->indexCount > 0)
        {
            node->drawBatch = pGVar8->CreateIndexedBatch(indexBuffer, &list, boundingShape->indexCount,
                                                         boundingShape->primitiveType, boundingShape->baseVertex,
                                                         boundingShape->startIndex, 0, pvVar4, vertexCount, 0, 0);
        }
        else
        {
            node->drawBatch = pGVar8->CreateBatch(&list, vertexCount, boundingShape->primitiveType,
                                                  boundingShape->baseVertex, pvVar4, 0);
        }
    }
    ::operator delete(param3);
}

#pragma function(memcpy)
template <>
GraphicsStructures::Morph::NodeInfo &GraphicsStructures::Morph::NodeMap::Map::operator[](const ECBase::ECString &);
namespace GraphicsStructures
{
__forceinline ByteBuffer::~ByteBuffer() throw()
{
    Free();
}
unsigned GetVertexStride(VertexElement *);
typedef ECBase::ECDynArray<GUI::HeadPreset::ModelWeight> ModelWeights;

static __forceinline float *PositionAt(void *buffer, unsigned offset)
{
    return reinterpret_cast<float *>(static_cast<unsigned char *>(buffer) + offset);
}

static __forceinline float *PositionAt2(unsigned offset, void *buffer)
{
    offset += reinterpret_cast<unsigned>(buffer);
    return reinterpret_cast<float *>(offset);
}
static __forceinline VertexElement *FindPosition(VertexElement *element)
{
    while (element->stream != -1)
    {
        if (element->type == 3 && element->usage == 0 && element->usageIndex == 0 && element->stream == 0)
            return element;
        ++element;
    }
    return 0;
}
static __forceinline ObjectBlueprint *BlueprintOf(const GUI::HeadPreset::ModelWeight &weight)
{
    return static_cast<ObjectBlueprint *>(reinterpret_cast<ResourceHandle &>(const_cast<GUI::HeadPreset::ModelWeight &>(weight).handle).GetDword_0x0());
}
static __forceinline unsigned MeshCount(ObjectBlueprint &blueprint)
{
    return blueprint.meshes.InlineSize();
}
static __forceinline bool HasMeshes(const ECBase::ECDynArray<Multithreading::SynchSafePointer<Mesh> > &meshes)
{
    return meshes.InlineSize() != 0;
}
static __forceinline Multithreading::SynchSafePointer<ObjectBlueprint> &BlueprintHandle(
    const GUI::HeadPreset::ModelWeight &weight)
{
    return const_cast<Multithreading::SynchSafePointer<ObjectBlueprint> &>(weight.handle);
}

static __forceinline bool EqualComponent(const float &input, const float &previous)
{
    return previous == input;
}

template <bool copyPositions>
static __forceinline int PreparePositions(ByteBuffer &duplicates, int count, MeshChunk *const &chunk, void *source,
                                          const VertexElement *position, void *data, const VertexElement *elements,
                                          unsigned stride, float (&previous)[3], float initial)
{
    int uniqueCount = count;
    previous[2] = previous[1] = previous[0] = initial;
    int vertexIndex = 0;
    // The morph instance initialises its byte offset together with the vertex index, before the count guard
    // (one for-loop init in the original morph loop); the copy instance initialises it inside the guard.
    unsigned byteOffset;
    if (!copyPositions)
        byteOffset = 0;
    if (count > 0)
    {
        if (copyPositions)
            byteOffset = 0;
        do
        {
            if (copyPositions)
            {
                float *output = PositionAt(data, vertexIndex * stride + elements->offset);
                const float *input = PositionAt2(vertexIndex * chunk->vertexSize + position->offset, source);
                float *prev = previous;
                duplicates.At(vertexIndex) = 1;
                for (int axis = 0; axis < 3; ++axis)
                {
                    duplicates.At(vertexIndex) &= EqualComponent(input[axis], prev[axis]);
                    output[axis] = prev[axis] = input[axis];
                }
                const unsigned char *last = &ECBase::ECStaticArray<unsigned char>::s_default;
                const bool inRange = static_cast<unsigned>(vertexIndex) < duplicates.count;
                output[3] = input[3];
                if (inRange)
                    last = static_cast<const unsigned char *>(duplicates.data) + vertexIndex;
                if (*last)
                    --uniqueCount;
                _ReadWriteBarrier();
            }
            else
            {
                const float *input = PositionAt(source, byteOffset + position->offset);
                duplicates.At(vertexIndex) = 1;
                for (int axis = 0; axis < 3; ++axis)
                {
                    duplicates.At(vertexIndex) &=
                        static_cast<unsigned char>(EqualComponent(input[axis], previous[axis]));
                    previous[axis] = input[axis];
                }
                if (duplicates.At(vertexIndex))
                    --uniqueCount;
                _ReadWriteBarrier();
            }
            byteOffset += stride;
        } while (++vertexIndex < count);
    }
    return uniqueCount;
}
} // namespace GraphicsStructures
// NONMATCHING: 279 bytes differ; register/stack-slot choice and order only (a jb as setb/test, slots 0x50/0x5c)
// FUNCTION: 0x0057D940
void GraphicsStructures::ObjectNodeMeshBlueprint::ApplyMorph(void *morphHandle, const void *weights, char apply)
{
    // The executable stores this single-precision quiet NaN as 0x7FC00000.
    static union {
        unsigned bits;
        float value;
    } s_quietNaN = {0x7fc00000};
    Multithreading::SynchSafePointer<Morph> *handle =
        static_cast<Multithreading::SynchSafePointer<Morph> *>(morphHandle);
    if (!handle->target)
        return;
    ObjectNodeBlueprint::ApplyMorph(morphHandle, weights, apply);
    bool hasWeightedDelta = false;
    bool hasPositionDelta = false;
    if (materialName.size() <= 0 || !boundingShape)
        return;
    VertexElement *position = FindPosition(boundingShape->vertexElements);
    if (!position)
        return;
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    unsigned sourceOffset = boundingShape->vertexByteOffset;
    void *source = driver->LockBuffer(vertexBuffer, sourceOffset, boundingShape->GetVertexDataSize(), 2);
    if (!source)
        return;
    ECBase::ECString *name = GetAddress_0xC0();
    Morph *owner = handle->Get();
    Morph::NodeInfo *info = owner->nodes.FindOrDefault(*name);
    bool needsStream;
    VertexElement *elements;
    int count;
    unsigned stride, bytes;
    void *blendedVertices;
    Graphics::RenderStream *existing = info->vertexStream;
    if (existing)
    {
        needsStream = false;
        elements = info->vertexDeclaration;
        count = info->vertexCount;
        stride = GetVertexStride(elements);
        bytes = stride * count;
        if (count != boundingShape->vertexCount)
        {
            driver->UnlockBuffer(vertexBuffer);
            return;
        }
        blendedVertices = ::operator new(bytes);
        if (!blendedVertices)
        {
            driver->UnlockBuffer(vertexBuffer);
            return;
        }
    }
    else
    {
        needsStream = true;
        elements = new VertexElement[2];
        elements[0].stream = 0;
        elements[0].offset = 0;
        elements[0].type = 3;
        elements[0].usage = 0;
        elements[0].usageIndex = 0;
        elements[0].method = 0;
        elements[1].stream = -1;
        count = boundingShape->vertexCount;
        stride = GetVertexStride(elements);
        bytes = stride * count;
        blendedVertices = ::operator new(bytes);
        if (!blendedVertices)
        {
            delete[] elements;
            return;
        }
    }

    float previous[3];
    ByteBuffer duplicates(count);
    // Adjacent vertices may repeat a position at a seam. Align targets by their distinct positions.
    int uniqueCount = PreparePositions<true>(duplicates, count, boundingShape, source, position, blendedVertices,
                                             elements, stride, previous, s_quietNaN.value);

    ModelWeights &modelWeights = *const_cast<ModelWeights *>(static_cast<const ModelWeights *>(weights));
    for (unsigned weightIndex = 0; weightIndex < modelWeights.size(); ++weightIndex)
    {
        const GUI::HeadPreset::ModelWeight *weight = &modelWeights[weightIndex];
        if (!weight->handle.target)
            continue;
        const Multithreading::SynchSafePointer<ObjectBlueprint> &target = BlueprintHandle(modelWeights[weightIndex]);
        ECBase::ECString *key = GetAddress_0xC0();
        ObjectNodeBlueprint *node = handle->Get()->FindBlueprintNode(target, *key);
        if (!node)
            continue;
        ObjectNodeMeshBlueprint *mesh = node->vf68();
        if (!mesh || mesh->materialName.size() <= 0 || !mesh->boundingShape)
            continue;
        VertexElement *morphPosition = FindPosition(mesh->boundingShape->vertexElements);
        if (!morphPosition)
            continue;
        ECBase::ECDynArray<Multithreading::SynchSafePointer<Mesh> > *meshes = &BlueprintOf(*weight)->meshes;
        if (meshes->InlineSize() != 0)
        {
            if (!BlueprintHandle(*weight).Get()->GetMesh(0)->target)
                continue;
            if (!BlueprintHandle(*weight).Get()->GetMesh(0)->Get()->deviceBuffer0)
                continue;
        }
        unsigned offset = mesh->boundingShape->vertexByteOffset;
        Multithreading::SynchSafePointer<Mesh> *first = BlueprintHandle(*weight).Get()->GetMesh(0);
        Mesh *firstMesh = first->Get();
        Graphics::RenderStream *buffer = firstMesh->deviceBuffer0;
        void *morphSource = driver->LockBuffer(buffer, offset, mesh->boundingShape->GetVertexDataSize(), 2);
        if (!morphSource)
            continue;
        unsigned morphStride = mesh->boundingShape->vertexSize;
        int morphCount = mesh->boundingShape->vertexCount;
        float morphPrevious[3];
        ByteBuffer morphDuplicates(morphCount);
        int morphUnique = PreparePositions<false>(morphDuplicates, morphCount, mesh->boundingShape, morphSource,
                                                  morphPosition, 0, 0, morphStride, morphPrevious, s_quietNaN.value);
        if (morphUnique != uniqueCount)
        {
            Graphics::RenderStream *locked = BlueprintHandle(*weight).Get()->GetMesh(0)->Get()->deviceBuffer0;
            driver->UnlockBuffer(locked);
            continue;
        }
        {
            int morphIndex = 0;
            int baseIndex = 0;
            const ByteBuffer &morphFlags = morphDuplicates;
            const unsigned char *morphData = static_cast<const unsigned char *>(morphFlags.data);
            while (baseIndex < count && morphIndex < morphCount)
            {
                if ((*(static_cast<unsigned>(morphIndex) >= morphDuplicates.count
                           ? &ECBase::ECStaticArray<unsigned char>::s_default
                           : morphData + morphIndex)) &&
                    !duplicates.At(baseIndex))
                {
                    ++morphIndex;
                    continue;
                }
                if (duplicates.At(baseIndex) && !(*(static_cast<unsigned>(morphIndex) >= morphDuplicates.count
                                                        ? &ECBase::ECStaticArray<unsigned char>::s_default
                                                        : morphData + morphIndex)))
                {
                    --morphIndex;
                }
                const float *base = PositionAt(source, baseIndex * boundingShape->vertexSize + position->offset);
                float *output = PositionAt(blendedVertices, baseIndex * stride + elements->offset);
                const float *morph = PositionAt(morphSource, morphIndex * morphStride + morphPosition->offset);
                for (int axis = 0; axis < 3; ++axis)
                {
                    float delta = morph[axis] - base[axis];
                    if (delta != 0.0f)
                        hasPositionDelta = true;
                    const GUI::HeadPreset::ModelWeight &blendWeight = modelWeights[weightIndex];
                    delta = blendWeight.weight * delta;
                    output[axis] += delta;
                }
                ++baseIndex;
                ++morphIndex;
            }
            if (modelWeights[weightIndex].weight != 0.0f && hasPositionDelta)
                hasWeightedDelta = true;
        }
        Graphics::RenderStream *locked = BlueprintHandle(*weight).Get()->GetMesh(0)->Get()->deviceBuffer0;
        driver->UnlockBuffer(locked);
    }
    driver->UnlockBuffer(vertexBuffer);
    if (needsStream)
    {
        if (hasPositionDelta)
        {
            Graphics::VertexRenderStream *result = static_cast<Graphics::GraphicsDriver *>(handle->Get()->manager)
                                                       ->CreateVertexStream(blendedVertices, bytes, 3, 1, 0, 0);
            if (!result)
            {
                ::operator delete(blendedVertices);
                delete[] elements;
                return;
            }
            ECBase::ECString *key = GetAddress_0xC0();
            Morph *morph = handle->Get();
            Morph::NodeInfo &created = morph->nodes.map[*key];
            created.vertexDeclaration = elements;
            created.vertexStream = result;
            created.vertexCount = count;
            created.hasVertexDeltas = hasWeightedDelta;
        }
        else
            delete[] elements;
    }
    else
    {
        Graphics::RenderStream *targetStream = info->vertexStream;
        void *destination = driver->LockBuffer(targetStream, 0, 0, 1);
        memcpy(destination, blendedVertices, bytes);
        driver->UnlockBuffer(info->vertexStream);
        D3DDriver::D3DVertexStream *stream = static_cast<D3DDriver::D3DVertexStream *>(info->vertexStream);
        stream->t.b = 0;
        stream->t.a = 0;
        stream->t.c = 1;
        void *copied = stream->GetShadowCopy();
        memcpy(copied, blendedVertices, bytes);
        info->hasVertexDeltas = hasWeightedDelta;
    }
    ::operator delete(blendedVertices);
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ObjectNodeBlueprint::GetAmbientLightBlueprint()
{
    return 0;
}

GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ObjectNodeBlueprint::GetBoneBlueprint()
{
    return 0;
}

GraphicsStructures::ObjectNodeClothBlueprint *GraphicsStructures::ObjectNodeBlueprint::GetClothBlueprint()
{
    return 0;
}

GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ObjectNodeBlueprint::GetCrustBlueprint()
{
    return 0;
}

GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ObjectNodeBlueprint::GetEmitterBlueprint()
{
    return 0;
}

GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ObjectNodeBlueprint::GetEmitterGroupBlueprint()
{
    return 0;
}

GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ObjectNodeBlueprint::GetEmitterTargetBlueprint()
{
    return 0;
}

GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ObjectNodeBlueprint::GetLightProbeBlueprint()
{
    return 0;
}

GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ObjectNodeBlueprint::GetMeshBlueprint()
{
    return this;
}

GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ObjectNodeBlueprint::GetPointLightBlueprint()
{
    return 0;
}

GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ObjectNodeBlueprint::GetSnaptoPointBlueprint()
{
    return 0;
}

GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ObjectNodeBlueprint::GetTerrainBlueprint()
{
    return 0;
}

GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ObjectNodeBlueprint::GetUsePointBlueprint()
{
    return 0;
}

GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ObjectNodeBlueprint::GetWeapontrailBlueprint()
{
    return 0;
}

bool GraphicsStructures::ObjectNodeBlueprint::IsAmbientLight()
{
    return false;
}

bool GraphicsStructures::ObjectNodeBlueprint::IsBone()
{
    return false;
}

bool GraphicsStructures::ObjectNodeBlueprint::IsCloth()
{
    return false;
}

bool GraphicsStructures::ObjectNodeBlueprint::IsCrust()
{
    return false;
}

bool GraphicsStructures::ObjectNodeBlueprint::IsEmitter()
{
    return false;
}

bool GraphicsStructures::ObjectNodeBlueprint::IsEmitterGroup()
{
    return false;
}

bool GraphicsStructures::ObjectNodeBlueprint::IsEmitterTarget()
{
    return false;
}

bool GraphicsStructures::ObjectNodeBlueprint::IsLightProbe()
{
    return false;
}

bool GraphicsStructures::ObjectNodeBlueprint::IsMesh()
{
    return true;
}

bool GraphicsStructures::ObjectNodeBlueprint::IsPointLight()
{
    return false;
}

bool GraphicsStructures::ObjectNodeBlueprint::IsSnaptoPoint()
{
    return false;
}

bool GraphicsStructures::ObjectNodeBlueprint::IsTerrain()
{
    return false;
}

bool GraphicsStructures::ObjectNodeBlueprint::IsUsePoint()
{
    return false;
}

bool GraphicsStructures::ObjectNodeBlueprint::IsWeapontrail()
{
    return false;
}

void GraphicsStructures::ObjectNodeBlueprint::vf20()
{
}

GraphicsStructures::ObjectNodeMeshBlueprint *GraphicsStructures::ObjectNodeBlueprint::vf68()
{
    return static_cast<ObjectNodeMeshBlueprint *>(this);
}

unsigned char ECBase::ECStaticArray<unsigned char>::s_default;
