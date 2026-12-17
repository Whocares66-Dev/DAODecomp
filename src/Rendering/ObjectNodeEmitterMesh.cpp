#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ParticleRandom.h"
#include "GraphicsStructures/ObjectNodeEmitterMesh.h"
#include "GraphicsStructures/Array.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/MeshParticle.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "Renderer/ISubmissionOperation.h"
#include "GraphicsStructures/EmitterParameters.h"
#include "GraphicsStructures/EmitterUpdateTask.h"
#include "Renderer/RenderContext.h"
#include "Math/VectorUA4f.h"
#include "Quaternion.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "Eclipse/IGraphicsInternal.h"
#include "GraphicsStructures/ObjectFrameDelta.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "GraphicsStructures/ParticleUpdate.h"
#include "Physics/PhysicsUserRecord.h"
#include "Math/Vector3f.h"
#include "Math/Vector3Scale.h"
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
template <class T> void GraphicsStructures::ObjectNodeEmitterMesh<T>::GetMemoryFootprint(int *total, int *other)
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
template <class T> unsigned int GraphicsStructures::ObjectNodeEmitterMesh<T>::GetParticleCount()
{
    return particles.size;
}

// FUNCTION: 0x005832F0
template <class T> int GraphicsStructures::ObjectNodeEmitterMesh<T>::GetKind()
{
    return 0x13;
}

// FUNCTION: 0x00583300 GraphicsStructures::Array<GraphicsStructures::MeshParticle>::operator[]
// FUNCTION: 0x00583310 GraphicsStructures::Array<GraphicsStructures::MeshParticle>::~Array

// FUNCTION: 0x00583340
template <class T> GraphicsStructures::ObjectNodeEmitterMesh<T>::~ObjectNodeEmitterMesh()
{
}

// FUNCTION: 0x005833D0 [thunk]:GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::`vector deleting destructor'
// FUNCTION: 0x005833E0 [thunk]:GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::`vector deleting destructor'
// FUNCTION: 0x005833F0 [thunk]:GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::`vector deleting destructor'
// FUNCTION: 0x00583400 [thunk]:GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::GetKind`adjustor{384}'
// FUNCTION: 0x00583410 [thunk]:GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::`vector deleting destructor'

namespace GraphicsStructures
{
static inline Object *ParticleModel(const ObjectNodeEmitter *emitter)
{
    return static_cast<Object *>(emitter->emitterBlueprint->GetMeshParticleModel());
}
} // namespace GraphicsStructures

// FUNCTION: 0x00583420
template <class T> bool GraphicsStructures::ObjectNodeEmitterMesh<T>::InitializeDrawBatch()
{
    queue.Reset();
    const wchar_t *semantic = emitterBlueprint->GetSemanticName()->c_str();
    const wchar_t *material = emitterBlueprint->GetMaterialName()->c_str();
    Renderer::ISubmissionOperation *op = Renderer::ISubmissionOperation::Create(4, material, semantic, 0);
    Renderer::SubmissionStage *stage = queue.AddGroup()->AddClass();
    stage->AddOperation(op);
    stage->AddAffinityDirective(Renderer::CreateAffinityDirective(0, 0));
    queue.AddAll(ParticleModel(this)->GetRenderableNodes());
    return true;
}

// FUNCTION: 0x005834E0 GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::`scalar deleting destructor'

// FUNCTION: 0x00583500 GraphicsStructures::Array<GraphicsStructures::MeshParticle>::SetCapacity

// Draws every particle: the model is placed at the particle and submitted to the queue.
// FUNCTION: 0x00583640
template <class T> void GraphicsStructures::ObjectNodeEmitterMesh<T>::Render(Renderer::RenderContext *context)
{
    float zero = 0.0f;
    if (!(opacity <= zero))
    {
        unsigned int count = particles.size;
        if (count != 0)
        {
            Object *model = ParticleModel(this);
            float percent;
            float scaleX, scaleY;
            Quaternion orientation(0.0f, 0.0f, 0.0f, 1.0f);
            Math::PointUA4f colour(0.0f, 0.0f, 0.0f, 0.0f);
            T particle;
            for (unsigned int i = 0; i < particles.size; ++i)
            {
                particle = particles[i];
                double elapsed;
                if (particle.inverseLife == -1.0f)
                    percent = 0.0f;
                else if (particle.age < 0.0f)
                    goto one;
                else if ((elapsed = particle.age * particle.inverseLife) >= 1.0f)
                {
                one:
                    percent = 1.0f;
                }
                else
                    percent = static_cast<float>(elapsed);
                emitterBlueprint->EvaluateAgeMap(colour, &scaleX, &scaleY, &emitterBlueprint->ageMap, percent,
                                                 params.ageMapColorMultiplier, params.ageMapScaleXMultiplier,
                                                 params.ageMapScaleYMultiplier, particle.scale);
                colour.w = colour.w * opacity;
                if (emitterBlueprint->GetUseVariationTint())
                {
                    const Math::VectorUA4f &tint = owner->variationTint;
                    colour.x *= tint.x;
                    colour.y *= tint.y;
                    colour.z *= tint.z;
                    colour.w *= tint.w;
                }
                memcpy(&context->externalColor, &colour, sizeof(colour));
                if (emitterBlueprint->flip.type)
                    context->flipbookCoord = particle.flipbookPosition;
                model->SetPlaceXYZ(&particle.position.x);
                particle.GetOrientation(&orientation, &params.defaultNormal);
                model->SetOrientation(&orientation);
                model->SetUniformScale(scaleX);
                model->UpdateTransforms(0);
                queue.Render(context);
            }
        }
    }
}

// The same drawing as Render, written out again (the exe holds two copies of the code).
// FUNCTION: 0x00583960
template <class T>
void GraphicsStructures::ObjectNodeEmitterMesh<T>::RenderPasses(Renderer::RenderContext *context,
                                                                Graphics::MaterialPass *pass, unsigned int index)
{
    float zero = 0.0f;
    if (!(opacity <= zero))
    {
        unsigned int count = particles.size;
        if (count != 0)
        {
            Object *model = ParticleModel(this);
            float percent;
            float scaleX, scaleY;
            Quaternion orientation(0.0f, 0.0f, 0.0f, 1.0f);
            Math::PointUA4f colour(0.0f, 0.0f, 0.0f, 0.0f);
            T particle;
            for (unsigned int i = 0; i < particles.size; ++i)
            {
                particle = particles[i];
                double elapsed;
                if (particle.inverseLife == -1.0f)
                    percent = 0.0f;
                else if (particle.age < 0.0f)
                    goto one;
                else if ((elapsed = particle.age * particle.inverseLife) >= 1.0f)
                {
                one:
                    percent = 1.0f;
                }
                else
                    percent = static_cast<float>(elapsed);
                emitterBlueprint->EvaluateAgeMap(colour, &scaleX, &scaleY, &emitterBlueprint->ageMap, percent,
                                                 params.ageMapColorMultiplier, params.ageMapScaleXMultiplier,
                                                 params.ageMapScaleYMultiplier, particle.scale);
                colour.w = colour.w * opacity;
                if (emitterBlueprint->GetUseVariationTint())
                {
                    const Math::VectorUA4f &tint = owner->variationTint;
                    colour.x *= tint.x;
                    colour.y *= tint.y;
                    colour.z *= tint.z;
                    colour.w *= tint.w;
                }
                memcpy(&context->externalColor, &colour, sizeof(colour));
                if (emitterBlueprint->flip.type)
                    context->flipbookCoord = particle.flipbookPosition;
                model->SetPlaceXYZ(&particle.position.x);
                particle.GetOrientation(&orientation, &params.defaultNormal);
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
template <class T>
GraphicsStructures::ObjectNodeEmitterMesh<T>::ObjectNodeEmitterMesh(Object *owner, ObjectNodeBlueprint *blueprint)
    : ObjectNodeEmitter(owner, blueprint), particles(0x100), queue(), spawnedParticleCount(0)
{
}

namespace GraphicsStructures
{
static unsigned ParticleRandomSeedMesh; // 0x00C32230
} // namespace GraphicsStructures

static inline float UnitSample(unsigned seed)
{
    const int sample = (seed >> 16) & 0x7fff;
    return sample * (1.0f / 32767.0f);
}

static inline float SignedSample(unsigned seed)
{
    const int sample = (seed >> 16) & 0x7fff;
    return sample * (2.0f / 32767.0f) - 1.0f;
}

// FUNCTION: 0x00583DC0
template <class T>
void GraphicsStructures::ObjectNodeEmitterMesh<T>::SpawnParticle(float *position, float *direction,
                                                                 EmitterUpdateContext *updateContext,
                                                                 bool directionGiven)
{
    if (particles.size < 0x100)
    {
        particles.SetSize(particles.size + 1);
        T *p = &particles[particles.size - 1];
        unsigned seed = NextParticleSeed(ParticleRandomSeedMesh);
        const float lifeFactor = SignedSample(seed);
        float life = lifeFactor * params.lifeRange + params.life;
        if (life <= 0.0f)
            life = params.life;
        seed = NextParticleSeed(seed);
        p->inverseLife = 1.0f / life;
        p->age = 0.0f;
        const float spinFactor = SignedSample(seed);
        seed = NextParticleSeed(seed);
        ParticleRandomSeedMesh = seed;
        p->rotationSpeed = spinFactor * params.initialRotationSpeedRange + params.initialRotationSpeed;
        const float scaleFactor = SignedSample(seed);
        p->scale = scaleFactor * params.scaleRange + 1.0f;
        if (emitterBlueprint->flip.randomStartFrame != 0)
        {
            seed = NextParticleSeed(seed);
            ParticleRandomSeedMesh = seed;
            p->flipbookPosition = UnitSample(seed);
        }
        else
        {
            p->flipbookPosition = 0.0f;
        }
        Birth(&p->position.v, position, direction, directionGiven);
        p->InitRoll(updateContext, &params, emitterBlueprint->initialRollBase, emitterBlueprint->initialRollRange,
                    &worldRotation);
        ++spawnedParticleCount;
    }
}

extern Eclipse::IGraphicsInternal *g_graphics;
extern const double g_particleSubstepDivisor;
extern const float g_particleSubstepSeconds;

// FUNCTION: 0x00583F80
template <class T> void GraphicsStructures::ObjectNodeEmitterMesh<T>::Update(bool presimulate, float presimulateTime)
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
        {
            ObjectBlueprint *blueprint = owner->GetBlueprint()->Get();
            presimulateTime = blueprint->presimulateTime;
        }
        const double durationInSteps = presimulateTime / g_particleSubstepDivisor;
        steps = static_cast<unsigned int>(durationInSteps);
        dt = g_particleSubstepSeconds;
    }
    else
    {
        Object *emitterOwner = owner;
        dt = emitterOwner->GetFrameDelta();
        steps = 1;
    }
    Vector3f forward(*Vector3::UnitY());
    const Math::Vector4f &stepOrigin = previousWorldPosition;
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
        BuildUpdateContext(&context, position, forward, cameraUp, cameraRight);
        float flipRate = 0.0f;
        if (emitterBlueprint->flip.type)
        {
            const unsigned frameCount = emitterBlueprint->flip.columns * emitterBlueprint->flip.rows;
            flipRate = (emitterBlueprint->flip.framesPerSecond * g_graphics->frameSeconds) / frameCount;
        }
        Array<T> &activeParticles = particles;
        for (unsigned int i = 0; i < count; ++i)
        {
            T &particle = activeParticles[i];
            float &age = particle.age;
            if (age >= 0.0f)
            {
                age += dt;
            }
            const bool dead = age < 0.0f || 1.0 <= particle.inverseLife * age;
            if (dead)
            {
                const unsigned size = activeParticles.size;
                ReplaceParticleWithLast(activeParticles, i, size - 1);
                activeParticles.SetSize(size - 1);
                --i;
                --count;
            }
            else
            {
                particle.Update(&context, &params, dt);
                particle.UpdateSpinAndMovementSpread(&context, &params, dt);
                particle.flipbookPosition += flipRate;
            }
        }
        Vector3f movement(_mm_sub_ps(worldPosition.v, stepOrigin.v));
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
                    const ECBase::ECDynArray<Physics::ShapeRef> &actorShapes = actor->shapes;
                    const Physics::ShapeRef *shape = actorShapes.size() != 0 ? &actorShapes[0] : 0;
                    if (shape == 0)
                        continue;
                    float volume = Physics::GetShapeVolume(shape->Get());
                    it->spawnAccumulator += spawnCount * (volume / attachmentTotalVolume);
                    if (it->spawnAccumulator > 1.0f)
                    {
                        const unsigned int shapeSpawnCount = ConsumeSpawnCount(it->spawnAccumulator);
                        for (unsigned k = 0; k < shapeSpawnCount; ++k)
                        {
                            SampleAttachmentPoint(*actor, *shape, it->spawnOnSurface, spawnPosition, spawnDirection);
                            SpawnParticle(&spawnPosition.x, &spawnDirection.x, &context, it->useNormalForVelocity);
                        }
                    }
                }
            }
        }
        else
        {
            for (unsigned int i = 0; i < spawnCount; ++i)
            {
                ParticleRandomSeedMesh = NextParticleSeed(ParticleRandomSeedMesh);
                float fraction = UnitSample(ParticleRandomSeedMesh);
                Vector3f offset;
                Vector3::Scale3(&offset, &movement, fraction);
                Vector3f emitPosition = offset + Vector3f(previousWorldPosition.v);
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
        instance->SetVector4ArrayParameter(*name, array, false);
        return true;
    }
    return false;
}

unsigned char GraphicsStructures::ObjectNodeEmitter::SetFloatParameter(ECBase::ECString *name, float value)
{
    MaterialObjectInstance *instance = materialInstance;
    if (instance != 0)
    {
        instance->SetFloatParameter(*name, &value, false);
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
        const int semCount = semantics->size();
        for (int i = 0; i < semCount; ++i)
        {
            MaterialSemantic *semantic = (*semantics)[i];
            MaterialTechnique *tech = semantic->GetTechnique();
            ECBase::ECDynArray<MaterialPass *> *passes = tech->GetPasses();
            const int passCount = passes->size();
            for (int j = 0; j < passCount; ++j)
            {
                MaterialPass *pass = (*passes)[j];
                ECBase::ECDynArray<MaterialArtParameter *> *artParams = pass->GetArtParameters();
                const int paramCount = artParams->size();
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
template <class T> void ObjectNodeEmitterMesh<T>::UpdateBonePalette()
{
}

template <class T> void ObjectNodeEmitterMesh<T>::RegisterPhysics(Physics::IPhysicsScene *)
{
}

template <class T> void ObjectNodeEmitterMesh<T>::UnregisterPhysics(Physics::IPhysicsScene *)
{
}

} // namespace GraphicsStructures

template class GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>;
