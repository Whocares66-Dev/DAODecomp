#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeEmitterMesh.h"
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/MeshParticle.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "Renderer/ISubmissionOperation.h"
#include "GraphicsStructures/EmitterParameters.h"
#include "Renderer/RenderContext.h"
#include "Math/VectorUA4f.h"
#include "Quaternion.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "dao_x87.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Animation/AnimationManager.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "Physics/PhysicsActor.h"
#include "Math/Vector3f.h"
#include "GraphicsStructures/SplatObject.h"
#include <stdlib.h>
#include <string.h>
#include <intrin.h>
#include "Graphics/MaterialObject.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialPass.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"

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

// FUNCTION: 0x00583300
template <>
GraphicsStructures::MeshParticle &GraphicsStructures::Array<GraphicsStructures::MeshParticle>::operator[](
    unsigned int index)
{
    return data[index];
}

// FUNCTION: 0x00583310
template <> GraphicsStructures::Array<GraphicsStructures::MeshParticle>::~Array()
{
    if (data != 0)
    {
        delete[] data;
    }
}

// FUNCTION: 0x00583340
template <> GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::~ObjectNodeEmitterMesh()
{
}

template <>
GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::ObjectNodeEmitterMesh(
    Object *owner, ObjectNodeBlueprint *blueprint);

namespace Renderer
{
void *__cdecl CreateAffinityDirective(int type, void *arg);

} // namespace Renderer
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

// FUNCTION: 0x00583500
template <> void GraphicsStructures::Array<GraphicsStructures::MeshParticle>::SetCapacity(unsigned int n)
{
    MeshParticle *old = data;
    capacity = n;
    data = new MeshParticle[n];
    for (unsigned int i = 0; i < size; ++i)
    {
        MeshParticle &dest = data[i];
        const MeshParticle &source = old[i];
        dest.position.v = source.position.v;
        dest.velocity.v = source.velocity.v;
        dest.age = source.age;
        dest.inverseLife = source.inverseLife;
        dest.scale = source.scale;
        dest.rotationSpeed = source.rotationSpeed;
        dest.flipbookPosition = source.flipbookPosition;
        dest.spinAxis.v = source.spinAxis.v;
        dest.spinAngle = source.spinAngle;
        dest.movementSpreadDisabled = source.movementSpreadDisabled;
    }
    if (old != 0)
    {
        delete[] old;
    }
}

// Draws every particle: the model is placed at the particle and submitted to the queue.
// FUNCTION: 0x00583640
template <> void GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::Render(void *context)
{
    float zero = 0.0f;
    if (!(opacity <= zero))
    {
        unsigned int count = particles.size;
        if (count != 0)
        {
            Object *model = static_cast<Object *>(emitterBlueprint->GetMeshParticleModel());
            float percent;
            float scaleX, scaleY;
            Quaternion orientation(0.0f, 0.0f, 0.0f, 1.0f);
            Math::PointUA4f colour(0.0f, 0.0f, 0.0f, 0.0f);
            MeshParticle particle;
            Renderer::RenderContext *renderContext = static_cast<Renderer::RenderContext *>(context);
            for (unsigned int i = 0; i < particles.size; ++i)
            {
                particle = particles[i];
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
                emitterBlueprint->EvaluateAgeMap(
                    colour, &scaleX, &scaleY, &emitterBlueprint->ageMap, percent,
                    *reinterpret_cast<const Math::PointUA4f *>(params.ageMapColorMultiplier),
                    params.ageMapScaleXMultiplier, params.ageMapScaleYMultiplier, particle.scale);
                colour.w = colour.w * opacity;
                if (emitterBlueprint->GetUseVariationTint())
                {
                    const float *tint = &owner->variationTint.x;
                    colour.x *= tint[0];
                    colour.y *= tint[1];
                    colour.z *= tint[2];
                    colour.w *= tint[3];
                }
                memcpy(&renderContext->externalColor, &colour, sizeof(colour));
                if (emitterBlueprint->flip.flag0)
                    renderContext->flipbookCoord = particle.flipbookPosition;
                model->SetPlaceXYZ(&particle.position.x);
                particle.GetOrientation(&orientation.x, &params.vD0.x);
                model->SetOrientation(&orientation);
                model->SetUniformScale(scaleX);
                model->UpdateTransforms(0);
                queue.Render(renderContext);
            }
        }
    }
}

// The same drawing as Render, written out again (the exe holds two copies of the code).
// FUNCTION: 0x00583960
template <>
void GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::RenderPasses(void *context, void *,
                                                                                               void *)
{
    float zero = 0.0f;
    if (!(opacity <= zero))
    {
        unsigned int count = particles.size;
        if (count != 0)
        {
            Object *model = static_cast<Object *>(emitterBlueprint->GetMeshParticleModel());
            float percent;
            float scaleX, scaleY;
            Quaternion orientation(0.0f, 0.0f, 0.0f, 1.0f);
            Math::PointUA4f colour(0.0f, 0.0f, 0.0f, 0.0f);
            MeshParticle particle;
            for (unsigned int i = 0; i < particles.size; ++i)
            {
                particle = particles[i];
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
                emitterBlueprint->EvaluateAgeMap(
                    colour, &scaleX, &scaleY, &emitterBlueprint->ageMap, percent,
                    *reinterpret_cast<const Math::PointUA4f *>(params.ageMapColorMultiplier),
                    params.ageMapScaleXMultiplier, params.ageMapScaleYMultiplier, particle.scale);
                colour.w = colour.w * opacity;
                if (emitterBlueprint->GetUseVariationTint())
                {
                    const float *tint = &owner->variationTint.x;
                    colour.x *= tint[0];
                    colour.y *= tint[1];
                    colour.z *= tint[2];
                    colour.w *= tint[3];
                }
                memcpy(&static_cast<Renderer::RenderContext *>(context)->externalColor, &colour, sizeof(colour));
                if (emitterBlueprint->flip.flag0)
                    static_cast<Renderer::RenderContext *>(context)->flipbookCoord = particle.flipbookPosition;
                model->SetPlaceXYZ(&particle.position.x);
                particle.GetOrientation(&orientation.x, &params.vD0.x);
                model->SetOrientation(&orientation);
                model->SetUniformScale(scaleX);
                model->UpdateTransforms(0);
                queue.Render(static_cast<Renderer::RenderContext *>(context));
            }
        }
    }
}

// FUNCTION: 0x00583C80
template <> GraphicsStructures::Array<GraphicsStructures::MeshParticle>::Array(unsigned int n)
{
    size = 0;
    capacity = 0;
    data = 0;
    if (n != 0)
    {
        SetCapacity(n);
    }
}

// FUNCTION: 0x00583CB0
template <> void GraphicsStructures::Array<GraphicsStructures::MeshParticle>::SetSize(unsigned int n)
{
    if (n == 0)
    {
        if (data != 0)
        {
            delete[] data;
            data = 0;
            capacity = 0;
        }
    }
    else if (n > capacity)
    {
        SetCapacity(n);
    }
    size = n;
}

// FUNCTION: 0x00583D10
template <>
GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::ObjectNodeEmitterMesh(
    Object *owner, ObjectNodeBlueprint *blueprint)
    : ObjectNodeEmitter(owner, blueprint), particles(0x100), queue(), unk564(0)
{
}

namespace GraphicsStructures
{
unsigned ParticleRandomSeedMesh;

} // namespace GraphicsStructures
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
        p->InitRoll(updateContext, reinterpret_cast<const EmitterParams *>(&params), emitterBlueprint->initialRollBase,
                    emitterBlueprint->initialRollRange, &worldRotation);
        ++unk564;
    }
}

namespace Physics
{
float __cdecl GetShapeVolume(NxShape *shape);

} // namespace Physics
extern Eclipse::IGraphicsInternal *g_graphics;

extern const double g_particleSubstepDivisor;

extern const float g_particleSubstepSeconds;

// The actor's first shape, or 0 when it has none.
static __forceinline Physics::ShapeRef *FirstShape(Physics::PhysicsActor *actor)
{
    unsigned int count = actor->shapes.InlineSize();
    return count != 0 ? (0 < count ? actor->shapes.RawFirst() : &ECBase::ECDynArray<Physics::ShapeRef>::s_default) : 0;
}

// NONMATCHING: 440 bytes differ; exact size (1875 B); register colouring swaps this/particle (esi/edi) and scratch slots, plus FirstShape jump-threading
// FUNCTION: 0x00583F80
template <>
void GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::Update(bool presimulate,
                                                                                         float presimulateTime)
{
    if (b4dc)
    {
        particles.SetSize(0);
        if (splatObject != 0)
            splatObject->arr.SetSize(0);
        b4dc = false;
    }
    UpdateMotionFrames(false);
    unsigned int steps;
    float dt;
    float zero = 0.0f;
    if (presimulate)
    {
        if (presimulateTime < zero)
            presimulateTime = owner->slot43()->Get()->presimulateTime;
        steps = (unsigned int)(presimulateTime / g_particleSubstepDivisor);
        dt = g_particleSubstepSeconds;
    }
    else
    {
        Object *o = owner;
        dt = (float)(Animation::AnimationManager::Get()->GetFrameDelta((o->flags & 0x2000) == 0) * o->animationSpeed);
        steps = 1;
    }
    Vector3f forward(*Vector3::UnitY());
    Vector3f cameraUp(Vector3f::UnitZ());
    Vector3f cameraRight(Vector3f::UnitX());
    Vector3f position;
    Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
    if (scene)
    {
        Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(scene->GetCamera());
        if (camera)
        {
            camera->GetForward(&forward.x);
            camera->GetUp(&cameraUp.x);
            camera->GetRight(&cameraRight.x);
            camera->GetPosition(&position.x);
        }
    }
    unsigned int count = particles.size;
    for (; steps > 0; --steps)
    {
        EmitterUpdateContext context;
        BuildUpdateContext(&context, &position.x, &forward.x, &cameraUp.x, &cameraRight.x);
        float flipRate = zero;
        if (emitterBlueprint->flip.flag0)
        {
            flipRate = (emitterBlueprint->flip.framesPerSecond * g_graphics->frameSeconds) /
                       (float)(unsigned)(emitterBlueprint->flip.flag2 * emitterBlueprint->flip.flag1);
        }
        for (unsigned int i = 0; i < count; ++i)
        {
            Array<MeshParticle> *arr = &particles;
            MeshParticle *p = &(*arr)[i];
            if (p->age >= zero)
                p->age = dt + p->age;
            bool dead = true;
            if (!(p->age < zero))
                dead = 1.0 <= p->inverseLife * p->age;
            if (dead)
            {
                unsigned int last = arr->size - 1;
                if (i != last)
                {
                    MeshParticle *from = &(*arr)[last];
                    MeshParticle *to = &(*arr)[i];
                    memcpy(to, from, sizeof(MeshParticle));
                }
                particles[i].~MeshParticle();
                particles.SetSize(last);
                --i;
                --count;
            }
            else
            {
                p->Update(&context, &params, dt);
                p->UpdateSpinAndMovementSpread(&context, &params, dt);
                p->flipbookPosition = flipRate + p->flipbookPosition;
            }
        }
        Vector3f movement(_mm_sub_ps(worldPosition.v, previousWorldPosition.v));
        unsigned int spawnCount = ComputeSpawnCount(&movement.x, dt);
        if (particles.GetCapacity() < 0x100)
            particles.SetCapacity(0x100);
        Vector3f spawnDirection;
        Vector3f spawnPosition;
        if (b4c0)
        {
            if (spawnCount > 0)
            {
                EmitterAttachmentShape *it;
                EmitterAttachmentShape *end;
                shapes.GetRange(&it, &end);
                for (; it != end; ++it)
                {
                    Physics::PhysicsActor *actor = static_cast<Physics::PhysicsActor *>(it->actor);
                    if (actor == 0)
                        continue;
                    Physics::ShapeRef *shape = FirstShape(actor);
                    if (shape == 0)
                        continue;
                    float volume = Physics::GetShapeVolume(shape->ptr);
                    float accumulated = (float)spawnCount * (volume / f4d4) + it->spawnAccumulator;
                    it->spawnAccumulator = accumulated;
                    if (accumulated > 1.0f)
                    {
                        unsigned int n = DAO_FloatToInt(it->spawnAccumulator);
                        it->spawnAccumulator = it->spawnAccumulator - (float)n;
                        for (unsigned int k = 0; k < n; ++k)
                        {
                            if (it->spawnOnSurface)
                                actor->GetRandomPointAndNormalInShape(shape->ptr, &spawnPosition, &spawnDirection);
                            else
                            {
                                Math::Vector4f point;
                                spawnPosition = *reinterpret_cast<const Vector3f *>(
                                    actor->GetRandomPointInShape(&point.x, shape->ptr));
                            }
                            SpawnParticle(&spawnPosition, &spawnDirection, &context, it->useNormalForVelocity);
                        }
                    }
                }
            }
        }
        else
        {
            Vector3f emitPosition;
            for (unsigned int i = 0; i < spawnCount; ++i)
            {
                ParticleRandomSeedMesh = ParticleRandomSeedMesh * 0x343fd + 0x269ec3;
                emitPosition.simd =
                    _mm_add_ps(movement
                                   .ScaledDirection(
                                       (float)((int)((ParticleRandomSeedMesh >> 16) & 0x7fff) * 3.0518509447574615e-05))
                                   .simd,
                               previousWorldPosition.v);
                SpawnParticle(&emitPosition, &spawnDirection, &context, false);
            }
        }
    }
}

// Overrides with the same code as a sibling class's (the linker folded each pair).

namespace GraphicsStructures
{
using namespace Graphics;

IRenderable *GraphicsStructures::ObjectNodeEmitter::GetOwnerRenderable()
{
    return owner;
}

unsigned char GraphicsStructures::ObjectNodeEmitter::SetVectorParameter(void *name, void *value)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->SetParameter(name, value, 0);
        return 1;
    }
    return 0;
}

bool GraphicsStructures::ObjectNodeEmitter::SetVector4ArrayParameter(int name, void *array)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->SetVector4ArrayParameter(reinterpret_cast<void *>(name), array, false);
        return true;
    }
    return false;
}

unsigned char GraphicsStructures::ObjectNodeEmitter::SetFloatParameter(void *name, float value)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->SetFloatParameter(name, &value, false);
        return 1;
    }
    return 0;
}

bool GraphicsStructures::ObjectNodeEmitter::SetTextureParameter(void *name, void *value)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->SetTextureParameter(*static_cast<ECBase::ECString *>(name), *static_cast<ECBase::ECString *>(value));
        return true;
    }
    return false;
}

int GraphicsStructures::ObjectNodeEmitter::GetPrimitiveCount()
{
    Batch *batch = static_cast<Batch *>(GetDrawBatch());
    int count = 0;
    if (batch != 0)
    {
        count = batch->GetPrimitiveCount();
    }
    return count;
}

bool GraphicsStructures::ObjectNodeEmitter::GetTextureDefaultName(void *name, void *out)
{
    MaterialObjectInstance *inst = materialInstance;
    if (inst != 0)
    {
        Multithreading::SynchSafePointer<MaterialObject> *objectHandle = inst->GetMaterialObjectHandle();
        MaterialObject *object = objectHandle->Get();
        Multithreading::SynchSafePointer<Material> *handle = object->GetMaterialHandle();
        Material *mat = handle->Get();

        ECBase::ECDynArray<MaterialSemantic *> *semantics = mat->GetSemantics();
        int semCount = static_cast<int>(semantics->size());
        for (int i = 0; i < semCount; ++i)
        {
            MaterialSemantic *semantic = (*semantics)[i];
            MaterialTechnique *tech = semantic->GetTechnique();
            ECBase::ECDynArray<MaterialPass *> *passes = tech->GetPasses();
            int passCount = static_cast<int>(passes->size());
            for (int j = 0; j < passCount; ++j)
            {
                MaterialPass *pass = (*passes)[j];
                ECBase::ECDynArray<MaterialArtParameter *> *artParams = pass->GetArtParameters();
                int paramCount = static_cast<int>(artParams->size());
                for (int k = 0; k < paramCount; ++k)
                {
                    ECBase::ECString *paramName = static_cast<ECBase::ECString *>((*artParams)[k]->GetName());
                    if (static_cast<ECBase::ECString *>(name)->EqualsNoCase(*paramName) == true)
                    {
                        if ((*artParams)[k]->GetType() != 0)
                        {
                            return false;
                        }
                        ECBase::ECString *defName = static_cast<ECBase::ECString *>(
                            static_cast<MaterialArtTexture *>((*artParams)[k])->GetDefaultName());
                        *static_cast<ECBase::ECString *>(out) = *defName;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

float *GraphicsStructures::ObjectNodeEmitter::GetWorldMatrix()
{
    return worldMatrix.Floats();
}

void *GraphicsStructures::ObjectNodeEmitter::GetMaterialInstance()
{
    return materialInstance;
}

int GraphicsStructures::ObjectNodeEmitter::GetVertexCount()
{
    Batch *batch = static_cast<Batch *>(GetDrawBatch());
    int count = 0;
    if (batch != 0)
    {
        count = batch->GetVertexCount();
    }
    return count;
}

bool GraphicsStructures::ObjectNodeEmitter::RemoveTextureParameter(void *name)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->RemoveTextureParameter(name);
    }
    return true;
}

float *GraphicsStructures::ObjectNodeEmitter::GetModelWorldMatrix()
{
    return objectWorldMatrix.Floats();
}

// the exe folds these trivial emitter virtuals with Stub::NoOp (0x005BDCF0) / Stub::NoOp_4 (0x00455850)
template <> void ObjectNodeEmitterMesh<MeshParticle>::UpdateBonePalette()
{
}

template <> void ObjectNodeEmitterMesh<MeshParticle>::RegisterPhysics(void *)
{
}

template <> void ObjectNodeEmitterMesh<MeshParticle>::UnregisterPhysics(void *)
{
}

} // namespace GraphicsStructures
