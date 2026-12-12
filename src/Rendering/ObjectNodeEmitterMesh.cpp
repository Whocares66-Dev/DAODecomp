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
#include <string.h>
#include "Graphics/MaterialObject.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialPass.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"

// FUNCTION: 0x005832B0
template <>
void GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::GetMemoryFootprint(int *total,
                                                                                                     int *other)
{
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

// FUNCTION: 0x00583300 GraphicsStructures::Array<GraphicsStructures::MeshParticle>::operator[]
// FUNCTION: 0x00583310 GraphicsStructures::Array<GraphicsStructures::MeshParticle>::~Array

// FUNCTION: 0x00583340
template <> GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::~ObjectNodeEmitterMesh()
{
}

// FUNCTION: 0x00583420
template <> bool GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::InitializeDrawBatch()
{
    queue.Reset();
    const wchar_t *semantic = emitterBlueprint->GetSemanticName()->c_str();
    const wchar_t *material = emitterBlueprint->GetMaterialName()->c_str();
    Renderer::ISubmissionOperation *op = Renderer::ISubmissionOperation::Create(4, material, semantic, 0);
    Renderer::SubmissionStage *stage = queue.AddGroup()->AddClass();
    stage->AddOperation(op);
    stage->AddAffinityDirective(Renderer::CreateAffinityDirective(0, 0));
    Object *model = static_cast<Object *>(emitterBlueprint->GetMeshParticleModel());
    queue.AddAll(model->GetRenderableNodes());
    return true;
}

// FUNCTION: 0x00583500 GraphicsStructures::Array<GraphicsStructures::MeshParticle>::SetCapacity

// Draws every particle: the model is placed at the particle and submitted to the queue.
// FUNCTION: 0x00583640
template <>
void GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::Render(
    Renderer::RenderContext *context)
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
            Renderer::RenderContext *renderContext = context;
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
                emitterBlueprint->EvaluateAgeMap(colour, &scaleX, &scaleY, &emitterBlueprint->ageMap, percent,
                                                 params.ageMapColorMultiplier, params.ageMapScaleXMultiplier,
                                                 params.ageMapScaleYMultiplier, particle.scale);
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
                particle.GetOrientation(&orientation, &params.vD0.x);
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
void GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::RenderPasses(
    Renderer::RenderContext *context, Graphics::MaterialPass *pass, unsigned int index)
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
                emitterBlueprint->EvaluateAgeMap(colour, &scaleX, &scaleY, &emitterBlueprint->ageMap, percent,
                                                 params.ageMapColorMultiplier, params.ageMapScaleXMultiplier,
                                                 params.ageMapScaleYMultiplier, particle.scale);
                colour.w = colour.w * opacity;
                if (emitterBlueprint->GetUseVariationTint())
                {
                    const float *tint = &owner->variationTint.x;
                    colour.x *= tint[0];
                    colour.y *= tint[1];
                    colour.z *= tint[2];
                    colour.w *= tint[3];
                }
                memcpy(&context->externalColor, &colour, sizeof(colour));
                if (emitterBlueprint->flip.flag0)
                    context->flipbookCoord = particle.flipbookPosition;
                model->SetPlaceXYZ(&particle.position.x);
                particle.GetOrientation(&orientation, &params.vD0.x);
                model->SetOrientation(&orientation);
                model->SetUniformScale(scaleX);
                model->UpdateTransforms(0);
                queue.Render(context);
            }
        }
    }
}

// FUNCTION: 0x00583C80 GraphicsStructures::Array<GraphicsStructures::MeshParticle>::Array
// FUNCTION: 0x00583CB0 GraphicsStructures::Array<GraphicsStructures::MeshParticle>::SetSize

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
void GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::SpawnParticle(
    float *position, float *direction, EmitterUpdateContext *updateContext, bool directionGiven)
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
        Birth(&p->position.v, position, direction, directionGiven);
        p->InitRoll(updateContext, &params, emitterBlueprint->initialRollBase, emitterBlueprint->initialRollRange,
                    &worldRotation);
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

// The caller skips empty arrays. Keep the array's own bounds check and fallback
// separate so VC8 emits both tests before GetShapeVolume.
static inline const Physics::ShapeRef *CheckedFirstShape(const Physics::ShapeRef *first, unsigned int count)
{
    if (count > 0)
        return first;
    return &ECBase::ECDynArray<Physics::ShapeRef>::s_default;
}

// NONMATCHING: 78 bytes differ; stack slots, register allocation and instruction order in the particle and spawn loops
// FUNCTION: 0x00583F80
template <>
void GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::Update(bool presimulate,
                                                                                         float presimulateTime)
{
    if (clearRequested)
    {
        particles.SetSize(0);
        if (splatObject != 0)
            splatObject->arr.SetSize(0);
        clearRequested = false;
    }
    UpdateMotionFrames(false);
    unsigned int steps;
    float dt;
    if (presimulate)
    {
        if (presimulateTime < 0.0f)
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
        Graphics::ICamera *camera = scene->GetCamera();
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
        float flipRate = 0.0f;
        if (emitterBlueprint->flip.flag0)
        {
            flipRate = (emitterBlueprint->flip.framesPerSecond * g_graphics->frameSeconds) /
                       (float)(unsigned)(emitterBlueprint->flip.flag2 * emitterBlueprint->flip.flag1);
        }
        for (unsigned int i = 0; i < count; ++i)
        {
            Array<MeshParticle> *arr = &particles;
            MeshParticle *p = &(*arr)[i];
            if (p->age >= 0.0f)
                p->age += dt;
            bool dead = true;
            if (!(p->age < 0.0f))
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
                p->flipbookPosition += flipRate;
            }
        }
        Vector3f movement(_mm_sub_ps(worldPosition.v, previousWorldPosition.v));
        unsigned int spawnCount = ComputeSpawnCount(&movement.x, dt);
        if (particles.GetCapacity() < 0x100)
            particles.SetCapacity(0x100);
        Vector3f spawnDirection;
        Vector3f spawnPosition;
        if (attachmentBound)
        {
            if (spawnCount > 0)
            {
                EmitterAttachmentShape *it;
                EmitterAttachmentShape *end;
                shapes.GetRange(&it, &end);
                for (; it != end; ++it)
                {
                    Physics::PhysicsActor *actor = it->actor;
                    if (actor == 0)
                        continue;
                    unsigned int shapeCount = actor->shapes.InlineSize();
                    const Physics::ShapeRef *shape =
                        shapeCount != 0 ? CheckedFirstShape(actor->shapes.RawFirst(), shapeCount) : 0;
                    if (shape == 0)
                        continue;
                    float volume = Physics::GetShapeVolume(shape->ptr);
                    float accumulated = (float)spawnCount * (volume / attachmentTotalVolume) + it->spawnAccumulator;
                    it->spawnAccumulator = accumulated;
                    if (accumulated > 1.0f)
                    {
                        unsigned int n = DAO_FloatToInt(it->spawnAccumulator);
                        it->spawnAccumulator = it->spawnAccumulator - (float)n;
                        for (unsigned int k = n; k > 0; --k)
                        {
                            if (it->spawnOnSurface)
                                actor->GetRandomPointAndNormalInShape(shape->ptr, &spawnPosition, &spawnDirection);
                            else
                            {
                                NxShape *target = shape->ptr;
                                Math::Vector4f point;
                                spawnPosition.simd = _mm_load_ps(actor->GetRandomPointInShape(&point.x, target));
                            }
                            SpawnParticle(&spawnPosition.x, &spawnDirection.x, &context, it->useNormalForVelocity);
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
                SpawnParticle(&emitPosition.x, &spawnDirection.x, &context, false);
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

unsigned char GraphicsStructures::ObjectNodeEmitter::SetVectorParameter(ECBase::ECString *name, Math::VectorUA4f *value)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->SetParameter(*name, *value, false);
        return 1;
    }
    return 0;
}

bool GraphicsStructures::ObjectNodeEmitter::SetVector4ArrayParameter(ECBase::ECString *name,
                                                                     ECBase::ECDynArray<Math::VectorUA4f> *array)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->SetVector4ArrayParameter(name, array, false);
        return true;
    }
    return false;
}

unsigned char GraphicsStructures::ObjectNodeEmitter::SetFloatParameter(ECBase::ECString *name, float value)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->SetFloatParameter(name, &value, false);
        return 1;
    }
    return 0;
}

bool GraphicsStructures::ObjectNodeEmitter::SetTextureParameter(ECBase::ECString *name, ECBase::ECString *value)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->SetTextureParameter(*name, *value);
        return true;
    }
    return false;
}

int GraphicsStructures::ObjectNodeEmitter::GetPrimitiveCount()
{
    Batch *batch = GetDrawBatch();
    int count = 0;
    if (batch != 0)
    {
        count = batch->GetPrimitiveCount();
    }
    return count;
}

bool GraphicsStructures::ObjectNodeEmitter::GetTextureDefaultName(ECBase::ECString *name, ECBase::ECString *out)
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
                    ECBase::ECString *paramName = (*artParams)[k]->GetName();
                    if (name->EqualsNoCase(*paramName) == true)
                    {
                        if ((*artParams)[k]->GetType() != 0)
                        {
                            return false;
                        }
                        ECBase::ECString *defName =
                            static_cast<MaterialArtTexture *>((*artParams)[k])->GetDefaultName();
                        *out = *defName;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

Math::Matrix4x4f *GraphicsStructures::ObjectNodeEmitter::GetWorldMatrix()
{
    return &worldMatrix;
}

Graphics::MaterialObjectInstance *GraphicsStructures::ObjectNodeEmitter::GetMaterialInstance()
{
    return materialInstance;
}

int GraphicsStructures::ObjectNodeEmitter::GetVertexCount()
{
    Batch *batch = GetDrawBatch();
    int count = 0;
    if (batch != 0)
    {
        count = batch->GetVertexCount();
    }
    return count;
}

bool GraphicsStructures::ObjectNodeEmitter::RemoveTextureParameter(ECBase::ECString *name)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->RemoveTextureParameter(name);
    }
    return true;
}

Math::Matrix4x4f *GraphicsStructures::ObjectNodeEmitter::GetModelWorldMatrix()
{
    return &objectWorldMatrix;
}

// the exe folds these trivial emitter virtuals with Stub::NoOp (0x005BDCF0) / Stub::NoOp_4 (0x00455850)
template <> void ObjectNodeEmitterMesh<MeshParticle>::UpdateBonePalette()
{
}

template <> void ObjectNodeEmitterMesh<MeshParticle>::RegisterPhysics(Physics::IPhysicsScene *)
{
}

template <> void ObjectNodeEmitterMesh<MeshParticle>::UnregisterPhysics(Physics::IPhysicsScene *)
{
}

} // namespace GraphicsStructures
