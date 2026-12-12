#include "PCH/GraphicsPCH.h"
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

#include "dao_vc8_intrin.h"
#include "Renderer/LightState.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "FixedArray.h"
#include "GraphicsStructures/Morph.h"
#include "GUI/HeadPreset.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <d3d9.h>
#include <limits>
#include <new>
#include <string.h>

namespace GraphicsStructures
{

// FUNCTION: 0x0057CB20
GraphicsStructures::ObjectNodeMesh *ObjectNodeMesh::Construct(void *where, Object *owner,
                                                              GraphicsStructures::ObjectNodeBlueprint *blueprint)
{
    return new (where) ObjectNodeMesh(owner, blueprint);
}

// FUNCTION: 0x0057CB80
void *ObjectNodeVFXMesh::Construct(void *where, Object *owner, GraphicsStructures::ObjectNodeBlueprint *blueprint)
{
    return new (where) ObjectNodeVFXMesh(owner, blueprint);
}

// FUNCTION: 0x0057CBE0 FixedArray<unsigned char>::FixedArray

static inline void CollectTextureFootprint(Multithreading::SynchSafePointer<Graphics::Texture> &texture,
                                           Graphics::MemoryFootprintTally *collector)
{
    if (texture.IsValid())
    {
        texture.Get()->CollectResourceFootprint(collector);
    }
}

// FUNCTION: 0x0057CC30
void ObjectNodeMeshBlueprint::AttachToObject(Object *object, GraphicsStructures::ObjectNode *node)
{
    ObjectNodeMesh *mesh = static_cast<ObjectNodeMesh *>(node);
    if (!object->lightState)
    {
        GraphicsStructuresManager *manager = GraphicsStructuresManager::Get();
        mesh->lightState1BC = manager->AcquireLightState();
        return;
    }
    mesh->lightState1BC = object->lightState;
}

// FUNCTION: 0x0057CC70
void ObjectNodeMeshBlueprint::CollectResourceFootprint(Graphics::MemoryFootprintTally *collector)
{
    ObjectNodeBlueprint::CollectResourceFootprint(collector);
    CollectTextureFootprint(diffuseMap, collector);
    CollectTextureFootprint(normalMap, collector);
    CollectTextureFootprint(specularMask, collector);
    CollectTextureFootprint(tintMask, collector);
    CollectTextureFootprint(heraldryMap, collector);
    if (indexBuffer != 0)
    {
        indexBuffer->CollectResourceFootprint(collector);
    }
    if (vertexBuffer != 0)
    {
        vertexBuffer->CollectResourceFootprint(collector);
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
    return isVFXMesh ? sizeof(ObjectNodeVFXMesh) : sizeof(ObjectNodeMesh);
}

// FUNCTION: 0x0057CED0
unsigned char ObjectNodeMeshBlueprint::GetByte_0x1A4()
{
    return castRuntimeShadow;
}

// FUNCTION: 0x0057CEE0
unsigned char ObjectNodeMeshBlueprint::GetByte_0x1A8()
{
    return cutAway;
}

// FUNCTION: 0x0057CEF0
unsigned char ObjectNodeMeshBlueprint::GetByte_0x1A9()
{
    return punchThrough;
}

// FUNCTION: 0x0057CF00
unsigned char ObjectNodeMeshBlueprint::GetUseVariationTint()
{
    return useVariationTint;
}

// FUNCTION: 0x0057CF30
void ObjectNodeMeshBlueprint::CollectMaterialNames(std::vector<ECBase::ECString> *names)
{
    if (!materialName.empty())
    {
        if (!materialName.EndsWithNoCase(L".mao", 4))
        {
            names->push_back(materialName + L".mao");
        }
        else
        {
            names->push_back(materialName);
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

static inline Graphics::RenderStream *GetIndexBuffer(const GraphicsStructures::Mesh &mesh)
{
    return mesh.deviceBuffer1;
}

static inline Graphics::RenderStream *GetVertexBuffer(const GraphicsStructures::Mesh &mesh)
{
    return mesh.deviceBuffer0;
}

static inline GraphicsStructures::ObjectNodeMesh *ConstructMeshNode(GraphicsStructures::ObjectNodeMeshBlueprint *self,
                                                                    char **cursor, GraphicsStructures::Object *owner)
{
    GraphicsStructures::ObjectNodeMesh *node = GraphicsStructures::ObjectNodeMesh::Construct(*cursor, owner, self);
    *cursor += sizeof(GraphicsStructures::ObjectNodeMesh);
    return node;
}

// FUNCTION: 0x0057D010
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeMeshBlueprint::Instantiate(
    char **cursor, void *aux, Object *owner, Object *crustTarget, ObjectBlueprint *blueprint,
    Graphics::GraphicsDriver *driverArg)
{
    Graphics::GraphicsDriver *driver = driverArg;
    ObjectNodeMesh *node;
    if (!isVFXMesh)
    {
        node = ConstructMeshNode(this, cursor, owner);
    }
    else
    {
        node = static_cast<ObjectNodeMesh *>(ObjectNodeVFXMesh::Construct(*cursor, owner, this));
        *cursor += sizeof(ObjectNodeVFXMesh);
        memcpy(&static_cast<ObjectNodeVFXMesh *>(node)->vfxColor, &vfxColor, sizeof(vfxColor));
    }
    node->byte1C8 = castRuntimeShadow;

    if (!boundingShape)
    {
        node->instantiated = 1;
    }
    else
    {
        if (defaultHidden)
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
            vertexBuffer = GetVertexBuffer(*blueprint->GetMesh(meshIndex)->Get());
        }

        MeshChunk *chunk = boundingShape;
        Graphics::RenderStream *buffer = vertexBuffer;
        unsigned int stride = chunk->vertexSize;
        int offset = chunk->vertexByteOffset;
        Renderer::VertexStreamEntry stream;
        stream.stream = buffer;
        stream.offset = 0;
        stream.stride = stride;
        stream.byteOffset = offset;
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
        Graphics::MaterialObjectInstance *material = node->GetMaterialInstance();
        if (material)
        {
            material->ApplyDeclaredTextures(L"");
            if (diffuseMap.IsValid())
                material->SetTextureParameterFromHandle(&s_diffuseName, &diffuseMap);
            if (normalMap.IsValid())
                material->SetTextureParameterFromHandle(&s_normalMapName, &normalMap);
            if (specularMask.IsValid())
                material->SetTextureParameterFromHandle(&s_specularMaskName, &specularMask);
            if (tintMask.IsValid())
                material->SetTextureParameterFromHandle(&s_tintMaskName, &tintMask);
            if (heraldryMap.IsValid())
                material->SetTextureParameterFromHandle(&s_heraldryMapName, &heraldryMap);
        }

        if (boneIndices.InlineSize() != 0)
        {
            unsigned int n = 3 * boneIndices.InlineSize();
            node->ptr1B0 = new Math::Float4[n];
            node->word1B4 = static_cast<unsigned short>(n);
        }
    }

    InitNode(owner, aux, node, driver);
    unsigned int count = children.size();
    unsigned int i = 0;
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
        owner->AddRenderableNode(node);
    }
    if (boundingShape)
    {
        node->instanceCount = boundingShape->instanceCount;
    }
    return node;
}

VertexElement *GroupVertexElementsByStream(VertexElement *, unsigned);
unsigned GetVertexStride(VertexElement *);

// FUNCTION: 0x0057D430
void ObjectNodeMeshBlueprint::ApplyMorphVertices(ObjectNodeMesh *node, Graphics::RenderStream *indexBuffer,
                                                 Graphics::RenderStream *vertexBuffer)
{
    Renderer::VertexStreamEntry stream;
    ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
    Multithreading::SynchSafePointer<Morph> *morphHandle;
    Morph::NodeInfo *entry;
    ECBase::ECString *key;
    Morph *morph;
    stream.stream = vertexBuffer;
    int baseStream = streams.InlineSize();
    stream.number = baseStream;
    unsigned int baseStride = boundingShape->vertexSize;
    unsigned int baseOffset = boundingShape->vertexByteOffset;
    stream.byteOffset = baseOffset;
    stream.stride = baseStride;
    streams.push_back(stream);
    VertexElement *mergedElements = 0;
    morphHandle = node->owner->GetMorphSafePointer();
    if (morphHandle->IsValid())
    {
        key = GetAddress_0xC0();
        morph = morphHandle->Get();
        entry = morph->nodes.Find(*key);
        if (entry->vertexStream != 0)
        {
            unsigned int morphVertexCount = entry->vertexCount;
            if (morphVertexCount == boundingShape->vertexCount)
            {
                stream.stream = entry->vertexStream;
                int morphStream = streams.InlineSize();
                stream.number = morphStream;
                VertexElement *morphDecl = entry->vertexDeclaration;
                const unsigned int stride = GetVertexStride(morphDecl);
                stream.stride = stride;
                stream.byteOffset = 0;
                streams.push_back(stream);
                unsigned int baseElementCount = CountVertexElements(boundingShape->vertexElements);
                VertexElement *morphElements = entry->vertexDeclaration;
                unsigned int morphElementCount = CountVertexElements(morphElements);
                GraphicsStructures::VertexElement *elements = new GraphicsStructures::VertexElement[baseElementCount];
                unsigned int count = baseElementCount - 1;
                for (unsigned int i = 0; i < count; ++i)
                {
                    elements[i].type = boundingShape->vertexElements[i].type;
                    elements[i].method = boundingShape->vertexElements[i].method;
                    elements[i].offset = boundingShape->vertexElements[i].offset;
                    elements[i].stream = boundingShape->vertexElements[i].stream;
                    elements[i].usage = boundingShape->vertexElements[i].usage;
                    elements[i].usageIndex = boundingShape->vertexElements[i].usageIndex;
                    for (unsigned int j = 0; j < morphElementCount - 1; ++j)
                    {
                        if (entry->vertexDeclaration[j].usage == boundingShape->vertexElements[i].usage &&
                            entry->vertexDeclaration[j].usageIndex == boundingShape->vertexElements[i].usageIndex)
                        {
                            elements[i].offset = entry->vertexDeclaration[j].offset;
                            elements[i].stream = morphStream;
                            break;
                        }
                    }
                }
                elements[baseElementCount - 1].stream = -1;
                mergedElements = GroupVertexElementsByStream(elements, baseElementCount - 1);
            }
        }
    }
    vertexCount = boundingShape->vertexCount;
    D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver *driver = mgr->GetCurrentDriver();
    if (node->drawBatch != 0)
    {
        Graphics::GraphicsDriver *submitDriver = Graphics::GetSubmitDriver();
        submitDriver->DestroyBatch(node->drawBatch);
        node->drawBatch = 0;
    }
    if (morphHandle->IsValid())
    {
        VertexElement *declaration = mergedElements ? mergedElements : boundingShape->vertexElements;
        if (boundingShape->indexCount > 0)
        {
            node->drawBatch = driver->CreateIndexedBatch(indexBuffer, &streams, boundingShape->indexCount,
                                                         boundingShape->primitiveType, boundingShape->baseVertex,
                                                         boundingShape->startIndex, 0, declaration, vertexCount, 0, 0);
        }
        else
        {
            node->drawBatch = driver->CreateBatch(&streams, vertexCount, boundingShape->primitiveType,
                                                  boundingShape->baseVertex, declaration, 0);
        }
    }
    ::operator delete(mergedElements);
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
    castRuntimeShadow = 0;
    castBakedShadow = 0;
    receiveRuntimeShadow = 0;
    receiveBakedShadow = 0;
    cutAway = 0;
    punchThrough = 0;
    meshIndex = 0;
    isVFXMesh = 0;
    // Copy the tint as four ordered 32-bit stores.
    unsigned int source[4];
    memcpy(source, &tint, sizeof(tint));
    volatile unsigned int *destination = vfxColor.v.m128_u32;
    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
    destination[3] = source[3];
    useVariationTint = 0;
    defaultHidden = 0;
}

} // namespace GraphicsStructures

#pragma function(memcpy)
namespace GraphicsStructures
{
typedef ECBase::ECDynArray<GUI::HeadPreset::ModelWeight> ModelWeights;

static inline float *PositionAt(void *buffer, unsigned offset)
{
    return reinterpret_cast<float *>(static_cast<unsigned char *>(buffer) + offset);
}

static __forceinline VertexElement *FindPosition(VertexElement *element)
{
    while (element->stream != -1)
    {
        if (element->type == D3DDECLTYPE_FLOAT4 && element->usage == D3DDECLUSAGE_POSITION &&
            element->usageIndex == 0 && element->stream == 0)
            return element;
        ++element;
    }
    return 0;
}

static inline bool EqualComponent(const float &input, const float &previous)
{
    return previous == input;
}

static inline const unsigned char &DuplicateFlag(unsigned int index, const unsigned char *data,
                                                 const FixedArray<unsigned char> &flags)
{
    return index >= flags.Size() ? FixedArray<unsigned char>::s_default : data[index];
}

// Both passes compare xyz with the preceding vertex. Only the base pass copies w.
static __forceinline int CopyPositions(FixedArray<unsigned char> &duplicates, int count, MeshChunk *const &chunk,
                                       void *source, const VertexElement *position, void *data,
                                       const VertexElement *elements, unsigned stride, float initial)
{
    int uniqueCount = count;
    float previous[3] = {initial, initial, initial};
    for (int vertexIndex = 0; vertexIndex < count; ++vertexIndex)
    {
        float *output = PositionAt(data, vertexIndex * stride + elements->offset);
        const unsigned inputOffset = vertexIndex * chunk->vertexSize + position->offset;
        const float *input = PositionAt(source, inputOffset);
        duplicates[vertexIndex] = 1;
        for (int axis = 0; axis < 3; ++axis)
        {
            duplicates[vertexIndex] &= static_cast<unsigned char>(EqualComponent(input[axis], previous[axis]));
            output[axis] = previous[axis] = input[axis];
        }
        const unsigned flagCount = duplicates.Size();
        output[3] = input[3];
        const unsigned char *last = &FixedArray<unsigned char>::s_default;
        if (static_cast<unsigned>(vertexIndex) < flagCount)
            last = duplicates.Data() + vertexIndex;
        if (*last)
            --uniqueCount;
        _ReadWriteBarrier();
    }
    return uniqueCount;
}

static __forceinline int CountPositions(FixedArray<unsigned char> &duplicates, int count, void *source,
                                        const VertexElement *position, unsigned stride, float initial)
{
    int uniqueCount = count;
    float previous[3] = {initial, initial, initial};
    unsigned byteOffset = 0;
    for (int vertexIndex = 0; vertexIndex < count; ++vertexIndex, byteOffset += stride)
    {
        const float *input = PositionAt(source, byteOffset + position->offset);
        duplicates[vertexIndex] = 1;
        for (int axis = 0; axis < 3; ++axis)
        {
            duplicates[vertexIndex] &= static_cast<unsigned char>(EqualComponent(input[axis], previous[axis]));
            previous[axis] = input[axis];
        }
        if (duplicates[vertexIndex])
            --uniqueCount;
        _ReadWriteBarrier();
    }
    return uniqueCount;
}
} // namespace GraphicsStructures
// NONMATCHING: 238 bytes differ; register allocation, range check and instruction ordering, slots 0x50/0x5c
// FUNCTION: 0x0057D940
void GraphicsStructures::ObjectNodeMeshBlueprint::ApplyMorph(void *morphHandle, const void *weights, char apply)
{
    Multithreading::SynchSafePointer<Morph> *handle =
        static_cast<Multithreading::SynchSafePointer<Morph> *>(morphHandle);
    if (!handle->IsValid())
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
    Morph::NodeInfo *info = owner->nodes.Find(*name);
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
        elements[0].type = D3DDECLTYPE_FLOAT4;
        elements[0].usage = D3DDECLUSAGE_POSITION;
        elements[0].usageIndex = 0;
        elements[0].method = D3DDECLMETHOD_DEFAULT;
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

    FixedArray<unsigned char> duplicates(count);
    // Adjacent vertices may repeat a position at a seam. Align targets by their distinct positions.
    int uniqueCount = CopyPositions(duplicates, count, boundingShape, source, position, blendedVertices, elements,
                                    stride, std::numeric_limits<float>::quiet_NaN());

    const ModelWeights &modelWeights = *static_cast<const ModelWeights *>(weights);
    for (unsigned weightIndex = 0; weightIndex < modelWeights.size(); ++weightIndex)
    {
        const Multithreading::SynchSafePointer<ObjectBlueprint> &blueprint = modelWeights[weightIndex].handle;
        if (!blueprint.IsValid())
            continue;
        // The executable checks the array index again for the node lookup.
        const Multithreading::SynchSafePointer<ObjectBlueprint> &target = modelWeights[weightIndex].handle;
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
        if (blueprint.Get()->meshes.InlineSize() != 0)
        {
            _ReadWriteBarrier();
            if (!blueprint.Get()->GetMesh(0)->IsValid())
                continue;
            if (!blueprint.Get()->GetMesh(0)->Get()->deviceBuffer0)
                continue;
        }
        unsigned offset = mesh->boundingShape->vertexByteOffset;
        Multithreading::SynchSafePointer<Mesh> *first = blueprint.Get()->GetMesh(0);
        Mesh *firstMesh = first->Get();
        Graphics::RenderStream *buffer = firstMesh->deviceBuffer0;
        void *morphSource = driver->LockBuffer(buffer, offset, mesh->boundingShape->GetVertexDataSize(), 2);
        if (!morphSource)
            continue;
        unsigned morphStride = mesh->boundingShape->vertexSize;
        int morphCount = mesh->boundingShape->vertexCount;
        FixedArray<unsigned char> morphDuplicates(morphCount);
        int morphUnique = CountPositions(morphDuplicates, morphCount, morphSource, morphPosition, morphStride,
                                         std::numeric_limits<float>::quiet_NaN());
        if (morphUnique != uniqueCount)
        {
            Graphics::RenderStream *locked = blueprint.Get()->GetMesh(0)->Get()->deviceBuffer0;
            driver->UnlockBuffer(locked);
            continue;
        }
        {
            int morphIndex = 0;
            int baseIndex = 0;
            // The morph cursor advances independently at seams in either mesh.
            const unsigned char *morphData = morphDuplicates.Data();
            while (baseIndex < count && morphIndex < morphCount)
            {
                if (DuplicateFlag(morphIndex, morphData, morphDuplicates) && !duplicates[baseIndex])
                {
                    ++morphIndex;
                    continue;
                }
                if (duplicates[baseIndex] && !DuplicateFlag(morphIndex, morphData, morphDuplicates))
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
                    delta = modelWeights[weightIndex].weight * delta;
                    output[axis] += delta;
                }
                ++baseIndex;
                ++morphIndex;
            }
            if (modelWeights[weightIndex].weight != 0.0f && hasPositionDelta)
                hasWeightedDelta = true;
        }
        Graphics::RenderStream *locked = blueprint.Get()->GetMesh(0)->Get()->deviceBuffer0;
        driver->UnlockBuffer(locked);
    }
    driver->UnlockBuffer(vertexBuffer);
    if (needsStream)
    {
        if (hasPositionDelta)
        {
            Graphics::VertexRenderStream *result =
                handle->Get()->manager->CreateVertexStream(blendedVertices, bytes, 3, 1, 0, 0);
            if (!result)
            {
                ::operator delete(blendedVertices);
                delete[] elements;
                return;
            }
            ECBase::ECString *key = GetAddress_0xC0();
            Morph *morph = handle->Get();
            Morph::NodeInfo &created = morph->nodes[*key];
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
        Graphics::VertexRenderStream *stream = info->vertexStream;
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

GraphicsStructures::ObjectNodeMeshBlueprint *GraphicsStructures::ObjectNodeBlueprint::GetMeshBlueprint()
{
    return 0;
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
    return false;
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

bool GraphicsStructures::ObjectNodeBlueprint::vf20()
{
    return false;
}

GraphicsStructures::ObjectNodeMeshBlueprint *GraphicsStructures::ObjectNodeBlueprint::vf68()
{
    return 0;
}
