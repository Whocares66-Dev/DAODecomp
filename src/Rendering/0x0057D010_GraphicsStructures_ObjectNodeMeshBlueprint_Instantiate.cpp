#include <intrin.h>
#include <new>
#include <string.h>
#include "GraphicsStructures/ObjectNodeMeshBlueprint.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "GraphicsStructures/ObjectNodeVFXMesh.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/Object.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/IRenderableNode.h"

#include "Renderer/VertexStreamList.h"
#include "Math/Float4.h"

namespace GraphicsStructures {
// The executable constructs these five ECStrings in CRT startup routines (0x00ACFAA0..0x00ACFB20).
extern ECBase::ECString s_diffuseName;
extern ECBase::ECString s_normalMapName;
extern ECBase::ECString s_specularMaskName;
extern ECBase::ECString s_tintMaskName;
extern ECBase::ECString s_heraldryMapName;
}

static __forceinline Graphics::RenderStream* GetIndexBuffer(const GraphicsStructures::Mesh& mesh)
{
    return mesh.deviceBuffer1;
}

static __forceinline Graphics::RenderStream* GetVertexBuffer(const GraphicsStructures::Mesh& mesh)
{
    return mesh.deviceBuffer0;
}

static __forceinline GraphicsStructures::ObjectNodeMesh* ConstructMeshNode(
    GraphicsStructures::ObjectNodeMeshBlueprint* self, char** cursor, GraphicsStructures::Object* owner)
{
    GraphicsStructures::ObjectNodeMesh* node =
        static_cast<GraphicsStructures::ObjectNodeMesh*>(
            GraphicsStructures::ObjectNodeMesh::Construct(*cursor, owner, self));
    *cursor += sizeof(GraphicsStructures::ObjectNodeMesh);
    return node;
}

// FUNCTION: 0x0057D010
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeMeshBlueprint::Instantiate(
    char** cursor, void* aux, Object* owner, Object* crustTarget,
    ObjectBlueprint* blueprint, int* driverArg)
{
    Graphics::GraphicsDriver* driver = reinterpret_cast<Graphics::GraphicsDriver*>(driverArg);
    ObjectNodeMesh* node;
    if (!unk1AC) {
        node = ConstructMeshNode(this, cursor, owner);
    } else {
        node = static_cast<ObjectNodeMesh*>(ObjectNodeVFXMesh::Construct(*cursor, owner, this));
        *cursor += sizeof(ObjectNodeVFXMesh);
        memcpy(&static_cast<ObjectNodeVFXMesh*>(node)->field1D0, &unk1B0, sizeof(unk1B0));
    }
    node->byte1C8 = unk1A4;

    if (!boundingShape) {
        node->instantiated = 1;
    } else {
        if (unk1AB) {
            Graphics::IRenderableNode* render = node;
            unsigned int old = node->flags;
            _ReadWriteBarrier();
            unsigned int value = old | 0x400;
            render->flags = value;
            if (value != old) {
                render->SyncUmbraProperties(old);
            }
        }

        if (!blueprint->meshes.empty()) {
            indexBuffer = GetIndexBuffer(*blueprint->GetMesh(unk154)->Get());
            _ReadWriteBarrier();
            vertexBuffer = GetVertexBuffer(*blueprint->GetMesh(unk154)->Get());
        }

        MeshChunk* chunk = boundingShape;
        Graphics::RenderStream* buffer = vertexBuffer;
        _ReadWriteBarrier();
        unsigned int stride = chunk->vertexSize;
        int offset = chunk->unk44;
        Renderer::VertexStreamEntry stream;
        stream.stream = buffer;
        stream.offset = 0;
        stream.stride = stride;
        stream.unk8 = offset;
        ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
        streams.push_back(stream);

        if (!drawBatch) {
            MeshChunk* mesh = boundingShape;
            if (mesh->indexCount > 0) {
                drawBatch = driver->CreateIndexedBatch(
                    indexBuffer, &streams, mesh->indexCount, mesh->unk30,
                    mesh->unk40, mesh->unk50, 0, mesh->vertexElements, vertexCount, 0, false);
            } else {
                drawBatch = driver->CreateBatch(
                    &streams, vertexCount, mesh->unk30, mesh->unk40, mesh->vertexElements, 0);
            }
        }

        node->CreateMaterialInstance(&name158);
        Graphics::MaterialObjectInstance* material =
            static_cast<Graphics::MaterialObjectInstance*>(node->GetMaterialInstance());
        if (material) {
            material->ApplyDeclaredTextures(L"");
            if (unk174.target) material->SetTextureParameterFromHandle(&s_diffuseName, &unk174);
            if (unk17C.target) material->SetTextureParameterFromHandle(&s_normalMapName, &unk17C);
            if (unk184.target) material->SetTextureParameterFromHandle(&s_specularMaskName, &unk184);
            if (unk18C.target) material->SetTextureParameterFromHandle(&s_tintMaskName, &unk18C);
            if (unk194.target) material->SetTextureParameterFromHandle(&s_heraldryMapName, &unk194);
        }

        if (!unk1C0.empty()) {
            unsigned int n = 3 * unk1C0.size();
            node->ptr1B0 = reinterpret_cast<int>(new Math::Float4[n]);
            node->word1B4 = static_cast<unsigned short>(n);
        }
    }

    InitNode(owner, aux, node, driver);
    unsigned int count = children.size();
    unsigned int i = 0;
    _ReadWriteBarrier();
    if (count > 0) {
        do {
            ObjectNode* child = children[i]->Instantiate(cursor, aux, owner, crustTarget, blueprint, driverArg);
            if (child) node->AddChild(child);
            ++i;
        } while (i < count);
    }

    if (!node->instantiated && node->materialInstance) {
        owner->AddRenderableNode(static_cast<Graphics::IRenderableNode*>(node));
    }
    if (boundingShape) {
        node->unk158 = boundingShape->unk54;
    }
    return node;
}