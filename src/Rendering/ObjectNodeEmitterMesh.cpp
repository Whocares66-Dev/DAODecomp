#include "GraphicsStructures/ObjectNodeEmitterMesh.h"
#include "GraphicsStructures/MeshParticle.h"

// FUNCTION: 0x005832B0
template <>
void GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::GetMemoryFootprint(int *a, int *b)
{
    int *total = a;
    int *other = b;
    *total = 0;
    *other = 0;
    *total += sizeof(*this);
    int nodeTotal, nodeOther;
    ObjectNode::GetMemoryFootprint(&nodeTotal, &nodeOther);
    *total += nodeTotal;
    *other += nodeOther;
}

// FUNCTION: 0x005832F0
template <> int GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::GetKind()
{
    return 0x13;
}

// FUNCTION: 0x00583340
template <> GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::~ObjectNodeEmitterMesh()
{
}

// FUNCTION: 0x00583D10
template <>
GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::ObjectNodeEmitterMesh(
    Object *owner, ObjectNodeBlueprint *blueprint)
    : ObjectNodeEmitter(owner, blueprint), particles(0x100), queue(), unk564(0)
{
}

#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "Renderer/ISubmissionOperation.h"
namespace Renderer
{
void *__cdecl CreateAffinityDirective(int type, void *arg);
}

// FUNCTION: 0x00583420
template <> bool GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::InitializeDrawBatch()
{
    queue.Reset();
    const wchar_t *semantic = emitterBlueprint->GetSemanticName()->c_str();
    const wchar_t *material = emitterBlueprint->GetMaterialName()->c_str();
    Renderer::ISubmissionOperation *op =
        Renderer::ISubmissionOperation::Create(4, const_cast<wchar_t *>(material), const_cast<wchar_t *>(semantic), 0);
    Renderer::SubmissionStage *stage = queue.AddGroup()->AddClass();
    stage->AddOperation(reinterpret_cast<unsigned int>(op));
    stage->AddAffinityDirective(static_cast<Renderer::AffinityDirective *>(Renderer::CreateAffinityDirective(0, 0)));
    Object *model = static_cast<Object *>(emitterBlueprint->GetMeshParticleModel());
    Renderer::SubmissionQueue &batch = queue;
    batch.AddAll(model->GetRenderableNodes());
    return true;
}
