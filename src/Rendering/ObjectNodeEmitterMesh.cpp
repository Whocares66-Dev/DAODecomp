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

// folded with 0x00550300
template <> unsigned int GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::GetParticleCount()
{
    return particles.size;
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

#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/EmitterParameters.h"
#include "Renderer/RenderContext.h"
#include "Math/VectorUA4f.h"
#include "Quaternion.h"

typedef GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle> MeshEmitter;

// Draws every particle: the model is placed at the particle and submitted to the queue.
static __forceinline void RenderMeshParticles(MeshEmitter *self, void *context)
{
    using namespace GraphicsStructures;
    float zero = 0.0f;
    if (!(self->opacity <= zero))
    {
        unsigned int count = self->particles.size;
        if (count != 0)
        {
            Object *model = static_cast<Object *>(self->emitterBlueprint->GetMeshParticleModel());
            float percent;
            float scaleX, scaleY;
            Quaternion orientation(0.0f, 0.0f, 0.0f, 1.0f);
            Math::PointUA4f colour(0.0f, 0.0f, 0.0f, 0.0f);
            MeshParticle particle;
            Renderer::RenderContext *renderContext = static_cast<Renderer::RenderContext *>(context);
            for (unsigned int i = 0; i < self->particles.size; ++i)
            {
                particle = self->particles[i];
                double p;
                if (particle.inverseLife == -1.0f)
                    percent = 0.0f;
                else if (particle.age < 0.0f)
                    goto one;
                else if ((p = particle.age * particle.inverseLife) >= 1.0f)
                {
                one:
                    percent = 1.0f;
                }
                else
                    percent = (float)p;
                self->emitterBlueprint->EvaluateAgeMap(
                    colour, &scaleX, &scaleY, &self->emitterBlueprint->unk1D4, percent,
                    *reinterpret_cast<const Math::PointUA4f *>(self->params.ageMapColorMultiplier),
                    self->params.ageMapScaleXMultiplier, self->params.ageMapScaleYMultiplier, particle.scale);
                colour.w = colour.w * self->opacity;
                if (self->emitterBlueprint->GetUseVariationTint())
                {
                    const float *tint = &self->owner->variationTint.x;
                    colour.x *= tint[0];
                    colour.y *= tint[1];
                    colour.z *= tint[2];
                    colour.w *= tint[3];
                }
                reinterpret_cast<Math::PointUA4f &>(renderContext->externalColor) = colour;
                if (self->emitterBlueprint->flip.flag0)
                    renderContext->flipbookCoord = particle.flipbookPosition;
                model->SetPlaceXYZ(&particle.position.x);
                particle.GetOrientation(&orientation.x, &self->params.vD0.x);
                model->SetOrientation(&orientation);
                model->SetUniformScale(scaleX);
                model->UpdateTransforms(0);
                self->queue.Render(renderContext);
            }
        }
    }
}

// FUNCTION: 0x00583640
template <> void GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::Render(void *context)
{
    RenderMeshParticles(this, context);
}

// FUNCTION: 0x00583960
template <>
void GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::RenderPasses(void *context, void *,
                                                                                                void *)
{
    RenderMeshParticles(this, context);
}

namespace GraphicsStructures
{
unsigned ParticleRandomSeedMesh;
}

// FUNCTION: 0x00583DC0
template <>
void GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::SpawnParticle(void *position,
                                                                                                void *direction,
                                                                                                void *updateContext,
                                                                                                bool directionGiven)
{
    if (particles.size < 0x100)
    {
        particles.SetSize(particles.size + 1);
        MeshParticle *p = &particles[particles.size - 1];
        ObjectNodeEmitterMesh *__restrict self = this;
        unsigned s1 = ParticleRandomSeedMesh * 0x343fd + 0x269ec3;
        float t = (float)((double)(int)((s1 >> 16) & 0x7fff) * 6.103701889514923e-05 - 1.0);
        float life = t * params.lifeRange + params.life;
        float zero = 0.0f;
        if (life <= zero)
            life = params.life;
        s1 = s1 * 0x343fd + 0x269ec3;
        p->inverseLife = 1.0f / life;
        p->age = 0.0f;
        int v2 = (int)((s1 >> 16) & 0x7fff);
        s1 = s1 * 0x343fd + 0x269ec3;
        ParticleRandomSeedMesh = s1;
        MeshParticle *__restrict spinParticle = p;
        float t2 = (float)((double)v2 * 6.103701889514923e-05 - 1.0);
        spinParticle->rotationSpeed = t2 * self->params.initialRotationSpeedRange + self->params.initialRotationSpeed;
        int v3 = (int)((s1 >> 16) & 0x7fff);
        float t3 = (float)((double)v3 * 6.103701889514923e-05 - 1.0);
        p->scale = t3 * self->params.scaleRange + 1.0f;
        if (emitterBlueprint->flip.flag3 != 0)
        {
            unsigned s4 = s1 * 0x343fd + 0x269ec3;
            ParticleRandomSeedMesh = s4;
            p->flipbookPosition = (float)((double)(int)((s4 >> 16) & 0x7fff) * 3.0518509447574615e-05);
        }
        else
        {
            p->flipbookPosition = 0.0f;
        }
        Birth(&p->position.x, static_cast<const float *>(position), static_cast<const float *>(direction),
              directionGiven);
        p->InitRoll(updateContext, reinterpret_cast<const EmitterParams *>(&params), emitterBlueprint->unk19C,
                    emitterBlueprint->unk1A0, &worldRotation);
        ++unk564;
    }
}
