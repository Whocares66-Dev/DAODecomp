#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "Math/Vector3f.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterSpriteLinked.h"
#include "GraphicsStructures/ObjectNodeEmitterMesh.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/SplatObject.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MemoryFootprintTally.h"
#include "Math/VectorUA4f.h"
#include <new>
#include <string.h>
#include "dao_vc8_intrin.h"
extern const int DAT_00AF7EA0;

#pragma intrinsic(_ReadWriteBarrier)

// FUNCTION: 0x0055FFE0
unsigned GraphicsStructures::ObjectNodeEmitterBlueprint::GetNodeSize()
{
    if (!meshParticleModel)
    {
        unsigned int size;
        if (flags130 & 1)
        {
            if (flags130 & 32)
                size = 0xa60;
            else
                size = 0xa40;
        }
        else
        {
            if (flags130 & 32)
                size = 0xa60;
            else
                size = 0xa40;
        }
        return size / 2;
    }
    return (flags130 & 1) ? 0 : 0x570;
}

// FUNCTION: 0x00560010
void GraphicsStructures::ObjectNodeEmitterBlueprint::SampleSpawnVolume(Vector3 *outPosition, Vector3 *outNormal)
{
    unsigned char flags = flags131;
    spawnVolume->Sample(outPosition, outNormal, (flags130 >> 7) != 0, (flags & 1) != 0, ((flags >> 4) & 1) != 0);
}

// FUNCTION: 0x00560060
ECBase::ECString *GraphicsStructures::ObjectNodeEmitterBlueprint::GetMaterialName()
{
    return &materialName;
}

// FUNCTION: 0x005600E0
void *GraphicsStructures::ObjectNodeEmitterBlueprint::ConstructLinkedSpriteNode(void *memory, void *owner,
                                                                                void *blueprint)
{
    return new (memory) ObjectNodeEmitterSpriteLinked<SpriteParticle>(static_cast<Object *>(owner),
                                                                      static_cast<ObjectNodeBlueprint *>(blueprint));
}

// FUNCTION: 0x00560140
void *GraphicsStructures::ObjectNodeEmitterBlueprint::ConstructSpriteNode(void *memory, void *owner, void *blueprint)
{
    return new (memory) ObjectNodeEmitterSprite<SpriteParticle>(static_cast<Object *>(owner),
                                                                static_cast<ObjectNodeBlueprint *>(blueprint));
}

// FUNCTION: 0x005601A0
void *GraphicsStructures::ObjectNodeEmitterBlueprint::ConstructLinkedPhysicsSpriteNode(void *memory, void *owner,
                                                                                       void *blueprint)
{
    return new (memory) ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>(
        static_cast<Object *>(owner), static_cast<ObjectNodeBlueprint *>(blueprint));
}

// FUNCTION: 0x00560200
void *__cdecl GraphicsStructures::ObjectNodeEmitterBlueprint::ConstructPhysicsSpriteNode(void *memory, void *owner,
                                                                                         void *blueprint)
{
    return new (memory) ObjectNodeEmitterSprite<PhysicsSpriteParticle>(static_cast<Object *>(owner),
                                                                       static_cast<ObjectNodeBlueprint *>(blueprint));
}

// FUNCTION: 0x00560370
void GraphicsStructures::ObjectNodeEmitterBlueprint::AttachToObject(void *model, void *emitter)
{
    if ((flags131 & 0x40) != 0)
    {
        ObjectNode *target = static_cast<Object *>(model)->FindRootNodeByName(&wsC);
        if (target != 0 && target->GetKind() == 0x12)
        {
            static_cast<ObjectNodeEmitter *>(emitter)->targetNode = target;
        }
    }
}

// FUNCTION: 0x005603B0
void GraphicsStructures::ObjectNodeEmitterBlueprint::CollectResourceFootprint(void *context)
{
    Graphics::MemoryFootprintTally *tally = static_cast<Graphics::MemoryFootprintTally *>(context);
    unsigned int saved = tally->flags;
    tally->flags = 4;
    if (meshParticleModel)
    {
        meshParticleModel->CollectResourceFootprint(tally);
    }
    tally->flags = saved;
}

// FUNCTION: 0x005604D0
void GraphicsStructures::ObjectNodeEmitterBlueprint::GetMemoryFootprint(int *sizeA, int *sizeB)
{
    int *own = sizeA;
    *own = 0;
    int *other = sizeB;
    *other = 0;
    *own += sizeof(ObjectNodeEmitterBlueprint);
    *own += materialName.size() * sizeof(wchar_t);
    *own += wsB.size() * sizeof(wchar_t);
    *own += wsC.size() * sizeof(wchar_t);
    int baseOwn;
    int baseOther;
    ObjectNodeBlueprint::GetMemoryFootprint(&baseOwn, &baseOther);
    *own += baseOwn;
    *other += baseOther;
}

// FUNCTION: 0x005609E0
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeEmitterBlueprint::CreateStandardEmitter(
    char **cursor, void *a2, Object *owner, void *a4, void *a5, void *a6)
{
    ObjectNodeEmitter *node =
        (ObjectNodeEmitter *)(meshParticleModel != 0
                                  ? ConstructMeshNode(**(char **volatile *)&cursor, *(Object *volatile *)&owner, this)
                              : (flags130 & 0x20) != 0 ? ConstructLinkedSpriteNode(**(char **volatile *)&cursor,
                                                                                   *(Object *volatile *)&owner, this)
                                                       : ConstructSpriteNode(**(char **volatile *)&cursor,
                                                                             *(Object *volatile *)&owner, this));
    int size = GetNodeSize();
    **(char **volatile *)&cursor += size;
    node->emitterBlueprint = this;
    memcpy(&node->params.flags0, &flags130, 3);
    node->params.spawnAccumulator = 0.0;
    node->emitType = i174;
    node->params.birthrate = birthrate;
    node->params.birthrateRange = birthrateRange;
    node->params.life = life;
    node->params.lifeRange = lifeRange;
    node->params.initialSpeed = initialSpeed;
    node->params.initialSpeedRange = initialSpeedRange;
    node->params.acceleration = acceleration;
    node->params.gravityMultiplier = gravityMultiplier;
    node->params.worldAxisAcceleration.v = worldAxisAcceleration.simd;
    node->params.initialRotationSpeed = initialRotationSpeed;
    node->params.initialRotationSpeedRange = initialRotationSpeedRange;
    node->params.rotationalAcceleration = rotationalAcceleration;
    node->params.spawnSpreadX = spawnSpreadX;
    node->params.spawnSpreadY = spawnSpreadY;
    node->params.movementSpreadX = movementSpreadX;
    node->params.movementSpreadY = movementSpreadY;
    node->params.invMovementSpreadUpdateDelay = invMovementSpreadUpdateDelay;
    node->params.scaleRange = scaleRange;
    node->params.orientationMode = orientationMode;
    node->params.alignmentMode = alignmentMode;
    node->params.targetAttraction = targetAttraction;
    node->params.targetRadius = targetRadius;
    int *colour = (int *)&node->params.ageMapColorMultiplier[0];
    const int *c1E4 = (const int *)&ageMapColorMultiplier;
    colour[0] = c1E4[0];
    colour[1] = c1E4[1];
    colour[2] = c1E4[2];
    colour[3] = c1E4[3];
    node->params.ageMapScaleXMultiplier = ageMapScaleXMultiplier;
    node->params.ageMapScaleYMultiplier = ageMapScaleYMultiplier;
    node->params.vC0.v = defaultTangent.simd;
    node->params.vD0.v = defaultNormal.simd;
    node->index = i2B8;
    if (f2B4 == 1)
    {
        Graphics::IRenderableNode *r = node;
        unsigned int v = r->flags;
        r->flags = v | 0x40000;
        if ((v | 0x40000) != v)
        {
            r->SyncUmbraProperties(v);
        }
    }
    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    delete node->materialInstance;
    Graphics::MaterialObjectInstance *inst = (Graphics::MaterialObjectInstance *)mgr->CreateInstance(&materialName);
    node->materialInstance = inst;
    if (inst != 0 && flip.flag0 != 0)
    {
        int b202 = flip.flag2;
        int b201 = flip.flag1;
        Math::VectorUA4f vStack((float)b202, (float)b201, (float)((double)b201 * (double)b202), 0.0);
        node->materialInstance->SetParameter(L"mml_vContactSheetParams", vStack, false);
    }
    node->InitializeDrawBatch();
    InitNode(*(Object *volatile *)&owner, a2, node, a6);
    unsigned int count = children.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        ObjectNodeBlueprint *bp = *children.GetOrDefault(i);
        _ReadWriteBarrier();
        GraphicsStructures::ObjectNode *child =
            bp->Instantiate(cursor, a2, owner, (Object *)a4, (ObjectBlueprint *)a5, (int *)a6);
        if (child != 0)
        {
            node->AddChild(child);
        }
    }
    Object *obj = *(Object *volatile *)&owner;
    obj->AddRenderableNode(static_cast<Graphics::IRenderableNode *>(node));
    obj->AddEmitterNode(node);
    EmitterPhysicsBindRule *first = physicsBindRules.RawFirst();
    if (first != 0)
    {
        int bytes = (int)physicsBindRules.RawLast() - (int)first;
        if (bytes / 36 != 0)
        {
            obj->hasEmitterBindRules = true;
        }
    }
    return node;
}

// FUNCTION: 0x00560E10
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeEmitterBlueprint::CreatePhysicsEmitter(
    char **cursor, void *a2, Object *owner, void *a4, void *a5, void *a6)
{
    unsigned int count;
    ObjectNodeEmitter *node;
    if ((flags130 & 0x20) != 0)
    {
        node = static_cast<ObjectNodeEmitter *>(ConstructLinkedPhysicsSpriteNode(*cursor, owner, this));
    }
    else
    {
        node = static_cast<ObjectNodeEmitter *>(ConstructPhysicsSpriteNode(*cursor, owner, this));
    }
    int size = GetNodeSize();
    *cursor += size;
    node->emitterBlueprint = this;
    node->emitType = i174;
    memcpy(&node->params.flags0, &flags130, 3);
    node->params.spawnAccumulator = 0.0f;
    node->params.birthrate = birthrate;
    node->params.birthrateRange = birthrateRange;
    node->params.life = life;
    node->params.lifeRange = lifeRange;
    node->params.initialSpeed = initialSpeed;
    node->params.initialSpeedRange = initialSpeedRange;
    node->params.gravityMultiplier = gravityMultiplier;
    node->params.initialRotationSpeed = initialRotationSpeed;
    node->params.initialRotationSpeedRange = initialRotationSpeedRange;
    node->params.spawnSpreadX = spawnSpreadX;
    node->params.spawnSpreadY = spawnSpreadY;
    node->params.movementSpreadX = 0.0f;
    node->params.movementSpreadY = 0.0f;
    node->params.invMovementSpreadUpdateDelay = invMovementSpreadUpdateDelay;
    node->params.scaleRange = scaleRange;
    Math::Vector4f direction;
    direction.v = worldAxisAcceleration.simd;
    node->params.worldAxisAcceleration.v = direction.v;
    node->params.orientationMode = orientationMode;
    node->params.alignmentMode = alignmentMode;
    node->params.targetAttraction = targetAttraction;
    node->params.targetRadius = targetRadius;
    int *colour = reinterpret_cast<int *>(&node->params.ageMapColorMultiplier[0]);
    const int *c1E4 = (const int *)&ageMapColorMultiplier;
    colour[0] = c1E4[0];
    colour[1] = c1E4[1];
    colour[2] = c1E4[2];
    colour[3] = c1E4[3];
    node->params.ageMapScaleXMultiplier = ageMapScaleXMultiplier;
    node->params.ageMapScaleYMultiplier = ageMapScaleYMultiplier;
    node->params.restitution = f2A4;
    node->params.dynamicFriction = f2A8;
    node->index = i2B8;
    if (f2B4 == 1)
    {
        Graphics::IRenderableNode &renderable = *node;
        unsigned int old = renderable.flags;
        renderable.flags |= 0x40000;
        if (renderable.flags != old)
            renderable.SyncUmbraProperties(old);
    }
    node->InitializeDrawBatch();
    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    if (node->materialInstance != 0)
    {
        delete node->materialInstance;
    }
    node->materialInstance = (Graphics::MaterialObjectInstance *)mgr->CreateInstance(&materialName);
    if (flip.flag0 != 0)
    {
        int w = flip.flag2;
        int h = flip.flag1;
        Math::VectorUA4f vec(w, h, h * w, 0.0f);
        node->materialInstance->SetParameter(L"mml_vContactSheetParams", vec, false);
    }
    if (splat.width > 0.0f)
    {
        node->splatObject = new SplatObject(reinterpret_cast<int>(&splat.name), splat.gridColumns, splat.gridRows,
                                            DAT_00AF7EA0, &splat.colourMultiplier);
        if (splat.flip.flag0 != 0)
        {
            int w = splat.flip.flag2;
            int h = splat.flip.flag1;
            Math::VectorUA4f vec(w, h, h * w, 0.0f);
            static_cast<Graphics::MaterialObjectInstance *>(node->splatObject->materialInstance)
                ->SetParameter(L"mml_vContactSheetParams", vec, false);
        }
    }
    InitNode(owner, a2, node, a6);
    count = children.size();
    unsigned int i = 0;
    _ReadWriteBarrier();
    while (i < count)
    {
        ObjectNodeBlueprint *bp = children[i];
        ObjectNode *child = bp->Instantiate(cursor, a2, owner, static_cast<Object *>(a4),
                                            static_cast<ObjectBlueprint *>(a5), static_cast<int *>(a6));
        if (child != 0)
        {
            node->AddChild(child);
        }
        ++i;
    }
    owner->AddRenderableNode(static_cast<Graphics::IRenderableNode *>(node));
    owner->AddEmitterNode(node);
    unsigned int rules = physicsBindRules.InlineSize();
    if (rules > 0)
    {
        owner->hasEmitterBindRules = true;
    }
    return node;
}

// FUNCTION: 0x005613D0
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeEmitterBlueprint::Instantiate(char **cursor, void *a2,
                                                                                            Object *owner, Object *a4,
                                                                                            ObjectBlueprint *a5,
                                                                                            int *a6)
{
    if ((flags130 & 1) != 0)
    {
        return CreatePhysicsEmitter(cursor, a2, owner, a4, a5, a6);
    }
    return CreateStandardEmitter(cursor, a2, owner, a4, a5, a6);
}

// FUNCTION: 0x00561980
GraphicsStructures::ObjectNodeEmitterBlueprint::~ObjectNodeEmitterBlueprint()
{
    if (spawnVolume)
        delete spawnVolume;
}

// FUNCTION: 0x00561A60
unsigned char GraphicsStructures::ObjectNodeEmitterBlueprint::GetUseVariationTint()
{
    return b2BC;
}

// FUNCTION: 0x00561B10
GraphicsStructures::ObjectNodeEmitterBlueprint::ObjectNodeEmitterBlueprint()
    : orientationMode(0), alignmentMode(0), i174(0xff), birthrate(0.0f), birthrateRange(0.0f), life(0.0f),
      lifeRange(0.0f), scaleRange(0.0f), initialSpeed(0.0f), initialSpeedRange(0.0f), acceleration(0.0f),
      gravityMultiplier(0.0f), initialRollBase(0.0f), initialRollRange(0.0f), initialRotationSpeed(0.0f),
      initialRotationSpeedRange(0.0f), rotationalAcceleration(0.0f), spawnSpreadX(0.0f), spawnSpreadY(0.0f),
      movementSpreadX(0.0f), movementSpreadY(0.0f), invMovementSpreadUpdateDelay(0.0f), ageMap(0),
      ageMapColorMultiplier(Math::PointUA4f::GetOne()), ageMapScaleXMultiplier(1.0f), ageMapScaleYMultiplier(1.0f),
      spawnVolume(0), physicsBindRules(0), targetAttraction(0.0f), targetRadius(-1.0f), f2A4(0.0f), f2A8(0.0f),
      ribbonCycleLength(0), f2B4(0), i2B8(0), b2BC(0), meshParticleModel(0), defaultNormal(Vector3f::UnitZ()),
      defaultTangent(Vector3f::UnitX())
{
    *(Math::Matrix4x4f *)bindMatrix = *(const Math::Matrix4x4f *)Math::Matrix4x4f::GetIdentity();
    *(Math::Matrix4x4f *)bindInverseMatrix = *(const Math::Matrix4x4f *)Math::Matrix4x4f::GetIdentity();
    memset(&flags130, 0, 3);
}

// FUNCTION: 0x0087DE40
ECBase::ECString *GraphicsStructures::ObjectNodeEmitterBlueprint::GetSemanticName()
{
    return &wsB;
}

// folded in the exe with Stub::GetDword_0x2C0 (0x00560070)
Graphics::IBaseObject *GraphicsStructures::ObjectNodeEmitterBlueprint::GetMeshParticleModel()
{
    return meshParticleModel;
}

// From
// src/Rendering/0x00560080_GraphicsStructures_ObjectNodeEmitterBlueprint_ConstructMeshNode.cpp
// FUNCTION: 0x00560080
void *GraphicsStructures::ObjectNodeEmitterBlueprint::ConstructMeshNode(void *memory, void *owner, void *blueprint)
{
    return new (memory) ObjectNodeEmitterMesh<MeshParticle>(static_cast<Object *>(owner),
                                                            static_cast<ObjectNodeBlueprint *>(blueprint));
}
