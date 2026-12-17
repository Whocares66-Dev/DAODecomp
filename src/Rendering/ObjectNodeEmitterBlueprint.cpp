// The original translation unit of the object 0x0055FFE0..0x00562250 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Math/Vector3Normalized.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/ObjectNodeEmitterSpriteLinked.h"
#include "GraphicsStructures/ObjectNodeEmitterMesh.h"
#include "GraphicsStructures/SplatObject.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MemoryFootprintTally.h"
#include "GraphicsStructures/SpawnVolumeMesh.h"
#include "GraphicsStructures/TriangleIndices16.h"

extern template void std::vector<ECBase::ECDynArray<unsigned int> >::resize(size_type); // 0x0053B720

extern const int DAT_00AF7EA0;

// FUNCTION: 0x00ACF870 `dynamic initializer for 'ECBase::ECDynArray<GraphicsStructures::AgeMapKey>::s_default''
// FUNCTION: 0x00AD5E70 `dynamic atexit destructor for 'ECBase::ECDynArray<GraphicsStructures::AgeMapKey>::s_default''

// FUNCTION: 0x0055FFE0
unsigned GraphicsStructures::ObjectNodeEmitterBlueprint::GetNodeSize()
{
    if (!meshParticleModel)
    {
        unsigned int size;
        if (options.physicsEmitter)
        {
            if (options.linkParticles)
                size = sizeof(ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>);
            else
                size = sizeof(ObjectNodeEmitterSprite<PhysicsSpriteParticle>);
        }
        else
        {
            if (options.linkParticles)
                size = sizeof(ObjectNodeEmitterSpriteLinked<SpriteParticle>);
            else
                size = sizeof(ObjectNodeEmitterSprite<SpriteParticle>);
        }
        return size;
    }
    return options.physicsEmitter ? 0 : sizeof(ObjectNodeEmitterMesh<MeshParticle>);
}

// FUNCTION: 0x00560010
void GraphicsStructures::ObjectNodeEmitterBlueprint::SampleSpawnVolume(Math::Vector4f *outPosition,
                                                                       Math::Vector4f *outNormal)
{
    spawnVolume->Sample(outPosition, outNormal, options.spawnWithinVolume, options.invertSpawnNormals,
                        options.normalsAsDirection);
}

// FUNCTION: 0x00560060
ECBase::ECString *GraphicsStructures::ObjectNodeEmitterBlueprint::GetMaterialName()
{
    return &materialName;
}

// Folded with ECInput::RawInputWin32::GetWindowKeyEvents at 0x0087DE40.
ECBase::ECString *GraphicsStructures::ObjectNodeEmitterBlueprint::GetSemanticName()
{
    return &materialLibrary;
}

// Folded with CCObject::IsImmortal.
// FUNCTION: 0x00560070
Graphics::IBaseObject *GraphicsStructures::ObjectNodeEmitterBlueprint::GetMeshParticleModel()
{
    return meshParticleModel;
}

// FUNCTION: 0x00560080
GraphicsStructures::ObjectNodeEmitter *GraphicsStructures::ObjectNodeEmitterBlueprint::ConstructMeshNode(
    void *memory, Object *owner, ObjectNodeBlueprint *blueprint)
{
    return new (memory) ObjectNodeEmitterMesh<MeshParticle>(owner, blueprint);
}

// FUNCTION: 0x005600E0
GraphicsStructures::ObjectNodeEmitter *GraphicsStructures::ObjectNodeEmitterBlueprint::ConstructLinkedSpriteNode(
    void *memory, Object *owner, ObjectNodeBlueprint *blueprint)
{
    return new (memory) ObjectNodeEmitterSpriteLinked<SpriteParticle>(owner, blueprint);
}

// FUNCTION: 0x00560140
GraphicsStructures::ObjectNodeEmitter *GraphicsStructures::ObjectNodeEmitterBlueprint::ConstructSpriteNode(
    void *memory, Object *owner, ObjectNodeBlueprint *blueprint)
{
    return new (memory) ObjectNodeEmitterSprite<SpriteParticle>(owner, blueprint);
}

// FUNCTION: 0x005601A0
GraphicsStructures::ObjectNodeEmitter *GraphicsStructures::ObjectNodeEmitterBlueprint::ConstructLinkedPhysicsSpriteNode(
    void *memory, Object *owner, ObjectNodeBlueprint *blueprint)
{
    return new (memory) ObjectNodeEmitterSpriteLinked<PhysicsSpriteParticle>(owner, blueprint);
}

// FUNCTION: 0x00560200
GraphicsStructures::ObjectNodeEmitter *GraphicsStructures::ObjectNodeEmitterBlueprint::ConstructPhysicsSpriteNode(
    void *memory, Object *owner, ObjectNodeBlueprint *blueprint)
{
    return new (memory) ObjectNodeEmitterSprite<PhysicsSpriteParticle>(owner, blueprint);
}

// FUNCTION: 0x00560370
void GraphicsStructures::ObjectNodeEmitterBlueprint::AttachToObject(Object *model,
                                                                    GraphicsStructures::ObjectNode *emitter)
{
    if (options.hasTarget)
    {
        ObjectNode *target = model->FindRootNodeByName(&targetName);
        if (target != 0 && target->GetKind() == 0x12)
        {
            static_cast<ObjectNodeEmitter *>(emitter)->targetNode = target;
        }
    }
}

// FUNCTION: 0x005603B0
void GraphicsStructures::ObjectNodeEmitterBlueprint::CollectResourceFootprint(Graphics::MemoryFootprintTally *context)
{
    Graphics::MemoryFootprintTally *tally = context;
    unsigned int saved = tally->flags;
    tally->flags = 4;
    if (meshParticleModel)
    {
        meshParticleModel->CollectResourceFootprint(tally);
    }
    tally->flags = saved;
}

// FUNCTION: 0x00560490
GraphicsStructures::TriangleIndices16 *GraphicsStructures::SpawnVolumeMesh::GetTriangle(unsigned int index)
{
    return &tris[index];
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
    *own += materialLibrary.size() * sizeof(wchar_t);
    *own += targetName.size() * sizeof(wchar_t);
    int baseOwn;
    int baseOther;
    ObjectNodeBlueprint::GetMemoryFootprint(&baseOwn, &baseOther);
    *own += baseOwn;
    *other += baseOther;
}

// FUNCTION: 0x00560620
void GraphicsStructures::ObjectNodeEmitterBlueprint::PrepareAgeMap(ECBase::ECDynArray<AgeMapKey> *ageMap)
{
    (*ageMap)[0].inverseGapFromPrevious = 0.0f;
    (*ageMap)[0].scaleX *= 0.5;
    (*ageMap)[0].scaleY *= 0.5;
    for (unsigned int i = 1; i < ageMap->size(); ++i)
    {
        AgeMapKey *a = &(*ageMap)[i];
        AgeMapKey *b = &(*ageMap)[i - 1];
        AgeMapKey *c = &(*ageMap)[i];
        c->inverseGapFromPrevious = static_cast<float>(1.0 / (a->percentLifeElapsed - b->percentLifeElapsed));
        (*ageMap)[i].scaleX *= 0.5;
        (*ageMap)[i].scaleY *= 0.5;
    }
}

// FUNCTION: 0x005607C0
void GraphicsStructures::ObjectNodeEmitterBlueprint::EvaluateAgeMap(Math::PointUA4f &outRgba, float *outScaleX,
                                                                    float *outScaleY,
                                                                    ECBase::ECDynArray<AgeMapKey> *ageMap, float t,
                                                                    const Math::PointUA4f &colourMul, float mulX,
                                                                    float mulY, float size)
{
    unsigned upperIndex = ageMap->InlineSize();
    unsigned count = upperIndex;
    for (unsigned i = 0; i < upperIndex; ++i)
    {
        AgeMapKey *key = &(*ageMap)[i];
        if (t < key->percentLifeElapsed)
        {
            upperIndex = i;
            break;
        }
    }

    if (upperIndex != 0 && upperIndex != count)
    {
        AgeMapKey *upper = &(*ageMap)[upperIndex];
        AgeMapKey *lower = &(*ageMap)[upperIndex - 1];
        float upperWeight = (t - lower->percentLifeElapsed) * upper->inverseGapFromPrevious;
        float lowerWeight = 1.0f - upperWeight;
        float lowerAlpha = lower->color.w;
        float upperAlpha = upper->color.w;
        float lowerBlue = lower->color.z;
        volatile float upperBlue = upper->color.z;
        float lowerGreen = lower->color.y;
        float upperGreen = upper->color.y;
        outRgba.x = upper->color.x * upperWeight + lowerWeight * lower->color.x;
        outRgba.y = upperGreen * upperWeight + lowerGreen * lowerWeight;
        outRgba.z = lowerBlue * lowerWeight + upperBlue * upperWeight;
        outRgba.w = upperAlpha * upperWeight + lowerAlpha * lowerWeight;
        *outScaleX = upper->scaleX * upperWeight + lower->scaleX * lowerWeight;
        *outScaleY = lowerWeight * lower->scaleY + upper->scaleY * upperWeight;
    }
    else
    {
        if (upperIndex == count)
            --upperIndex;
        AgeMapKey *key = &(*ageMap)[upperIndex];
        outRgba = key->color;
        *outScaleX = key->scaleX;
        *outScaleY = key->scaleY;
    }

    outRgba.x = colourMul.x * outRgba.x;
    outRgba.y = colourMul.y * outRgba.y;
    outRgba.z = colourMul.z * outRgba.z;
    outRgba.w = colourMul.w * outRgba.w;
    float &scaleX = *outScaleX;
    *outScaleX = scaleX * mulX;
    *outScaleY = mulY * *outScaleY;
    *outScaleX = size * scaleX;
    *outScaleY = size * *outScaleY;
}

// FUNCTION: 0x005609E0
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeEmitterBlueprint::CreateStandardEmitter(
    char **cursor, unsigned int *context, Object *owner, Object *crustTarget, ObjectBlueprint *objectBlueprint,
    Graphics::GraphicsDriver *driver)
{
    ObjectNodeEmitter *node = meshParticleModel != 0  ? ConstructMeshNode(*cursor, owner, this)
                              : options.linkParticles ? ConstructLinkedSpriteNode(*cursor, owner, this)
                                                      : ConstructSpriteNode(*cursor, owner, this);
    int size = GetNodeSize();
    *cursor += size;
    node->emitterBlueprint = this;
    node->params.options = options;
    node->params.spawnAccumulator = 0.0;
    node->emitType = emitType;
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
    node->params.ageMapColorMultiplier = ageMapColorMultiplier;
    node->params.ageMapScaleXMultiplier = ageMapScaleXMultiplier;
    node->params.ageMapScaleYMultiplier = ageMapScaleYMultiplier;
    node->params.defaultTangent.v = defaultTangent.simd;
    node->params.defaultNormal.v = defaultNormal.simd;
    node->index = lod;
    if (ignoreDistortion == 1)
    {
        node->SetRenderFlag(0x40000, true);
    }
    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    delete node->materialInstance;
    Graphics::MaterialObjectInstance *inst = mgr->CreateInstance(materialName);
    node->materialInstance = inst;
    if (inst != 0 && flip.type != 0)
    {
        int width = flip.columns;
        int height = flip.rows;
        Math::VectorUA4f contactSheet(width, height, static_cast<float>(static_cast<double>(height) * width), 0.0f);
        node->materialInstance->SetParameter(L"mml_vContactSheetParams", contactSheet, false);
    }
    node->InitializeDrawBatch();
    InitNode(owner, context, node, driver);
    unsigned int count = children.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        ObjectNodeBlueprint *bp = children[i];
        GraphicsStructures::ObjectNode *child =
            bp->Instantiate(cursor, context, owner, crustTarget, objectBlueprint, driver);
        if (child != 0)
        {
            node->AddChild(child);
        }
    }
    owner->AddRenderableNode(node);
    owner->AddEmitterNode(node);
    EmitterPhysicsBindRule *first = physicsBindRules.RawFirst();
    if (first != 0)
    {
        const unsigned ruleCount = physicsBindRules.RawLast() - first;
        if (ruleCount != 0)
        {
            owner->hasEmitterBindRules = true;
        }
    }
    return node;
}

// FUNCTION: 0x00560E10
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeEmitterBlueprint::CreatePhysicsEmitter(
    char **cursor, unsigned int *context, Object *owner, Object *crustTarget, ObjectBlueprint *objectBlueprint,
    Graphics::GraphicsDriver *driver)
{
    unsigned int count;
    ObjectNodeEmitter *node;
    if (options.linkParticles)
    {
        node = ConstructLinkedPhysicsSpriteNode(*cursor, owner, this);
    }
    else
    {
        node = ConstructPhysicsSpriteNode(*cursor, owner, this);
    }
    int size = GetNodeSize();
    *cursor += size;
    node->emitterBlueprint = this;
    node->emitType = emitType;
    node->params.options = options;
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
    node->params.ageMapColorMultiplier = ageMapColorMultiplier;
    node->params.ageMapScaleXMultiplier = ageMapScaleXMultiplier;
    node->params.ageMapScaleYMultiplier = ageMapScaleYMultiplier;
    node->params.restitution = restitution;
    node->params.dynamicFriction = dynamicFriction;
    node->index = lod;
    if (ignoreDistortion == 1)
    {
        node->SetRenderFlag(0x40000, true);
    }
    node->InitializeDrawBatch();
    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    if (node->materialInstance != 0)
    {
        delete node->materialInstance;
    }
    node->materialInstance = mgr->CreateInstance(materialName);
    if (flip.type != 0)
    {
        int w = flip.columns;
        int h = flip.rows;
        Math::VectorUA4f vec(w, h, h * w, 0.0f);
        node->materialInstance->SetParameter(L"mml_vContactSheetParams", vec, false);
    }
    if (splat.width > 0.0f)
    {
        node->splatObject =
            new SplatObject(splat.name, splat.gridColumns, splat.gridRows, DAT_00AF7EA0, &splat.colourMultiplier);
        if (splat.flip.type != 0)
        {
            int w = splat.flip.columns;
            int h = splat.flip.rows;
            Math::VectorUA4f vec(w, h, h * w, 0.0f);
            node->splatObject->materialInstance->SetParameter(L"mml_vContactSheetParams", vec, false);
        }
    }
    InitNode(owner, context, node, driver);
    count = children.size();
    unsigned int i = 0;
    while (i < count)
    {
        ObjectNodeBlueprint *bp = children[i];
        ObjectNode *child = bp->Instantiate(cursor, context, owner, crustTarget, objectBlueprint, driver);
        if (child != 0)
        {
            node->AddChild(child);
        }
        ++i;
    }
    owner->AddRenderableNode(node);
    owner->AddEmitterNode(node);
    unsigned int rules = physicsBindRules.InlineSize();
    if (rules > 0)
    {
        owner->hasEmitterBindRules = true;
    }
    return node;
}

// FUNCTION: 0x005613D0
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeEmitterBlueprint::Instantiate(
    char **cursor, unsigned int *context, Object *owner, Object *crustTarget, ObjectBlueprint *objectBlueprint,
    Graphics::GraphicsDriver *driver)
{
    if (options.physicsEmitter)
    {
        return CreatePhysicsEmitter(cursor, context, owner, crustTarget, objectBlueprint, driver);
    }
    return CreateStandardEmitter(cursor, context, owner, crustTarget, objectBlueprint, driver);
}

// FUNCTION: 0x00561960 GraphicsStructures::EmitterSplatParameters::~EmitterSplatParameters

// FUNCTION: 0x00561980
GraphicsStructures::ObjectNodeEmitterBlueprint::~ObjectNodeEmitterBlueprint()
{
    if (spawnVolume)
        delete spawnVolume;
}

// FUNCTION: 0x00561A60
inline unsigned char GraphicsStructures::ObjectNodeEmitterBlueprint::GetUseVariationTint()
{
    return useVariationTint;
}

// FUNCTION: 0x00561A70 GraphicsStructures::ObjectNodeEmitterBlueprint::`scalar deleting destructor'
// FUNCTION: 0x00561A90 ECBase::ECDynArray<GraphicsStructures::EmitterPhysicsBindRule>::ECDynArray

// FUNCTION: 0x00561B10
GraphicsStructures::ObjectNodeEmitterBlueprint::ObjectNodeEmitterBlueprint()
    : orientationMode(0), alignmentMode(0), emitType(0xff), birthrate(0.0f), birthrateRange(0.0f), life(0.0f),
      lifeRange(0.0f), scaleRange(0.0f), initialSpeed(0.0f), initialSpeedRange(0.0f), acceleration(0.0f),
      gravityMultiplier(0.0f), initialRollBase(0.0f), initialRollRange(0.0f), initialRotationSpeed(0.0f),
      initialRotationSpeedRange(0.0f), rotationalAcceleration(0.0f), spawnSpreadX(0.0f), spawnSpreadY(0.0f),
      movementSpreadX(0.0f), movementSpreadY(0.0f), invMovementSpreadUpdateDelay(0.0f), ageMap(0),
      ageMapColorMultiplier(Math::PointUA4f::GetOne()), ageMapScaleXMultiplier(1.0f), ageMapScaleYMultiplier(1.0f),
      spawnVolume(0), physicsBindRules(0), targetAttraction(0.0f), targetRadius(-1.0f), restitution(0.0f),
      dynamicFriction(0.0f), ribbonCycleLength(0), ignoreDistortion(0), lod(0), useVariationTint(0),
      meshParticleModel(0), defaultNormal(Vector3f::UnitZ()), defaultTangent(Vector3f::UnitX())
{
    bindMatrix = *Math::Matrix4x4f::GetIdentity();
    bindInverseMatrix = *Math::Matrix4x4f::GetIdentity();
    memset(&options, 0, sizeof(options));
}

namespace GraphicsStructures
{
static inline void CrossEdges(Math::Vector4f &faceOrVertexNormal, const Math::VectorUA4f &edgeCB,
                              const Math::Vector4f &edgeAB)
{
    const float &qy = edgeCB.y, &pz = edgeAB.z;
    const float &qz = edgeCB.z, &py = edgeAB.y;
    const float &px = edgeAB.x, &qx = edgeCB.x;
    faceOrVertexNormal.x = qy * pz - qz * py;
    faceOrVertexNormal.y = qz * px - qx * pz;
    faceOrVertexNormal.z = qx * py - qy * px;
}

// FUNCTION: 0x00561E30
void ObjectNodeEmitterBlueprint::FinishLoading()
{
    Math::Vector4f unitNormal, zero(0.0f, 0.0f, 0.0f), edgeAB, faceOrVertexNormal;
    __declspec(align(16)) Math::VectorUA4f edgeCB(Math::VectorUA4f::Uninitialized);

    this->PrepareAgeMap(&ageMap);
    if (splat.width > 0.0f)
        this->PrepareAgeMap(&splat.list);
    if (!alignmentMode && options.inheritVelocity)
        options.inheritVelocity = false;
    if (options.spawnDirectionTracksTarget && !options.hasTarget)
        options.spawnDirectionTracksTarget = false;
    if (!spawnVolume || !spawnVolume->vf04())
        return;

    SpawnVolumeMesh *mesh = static_cast<SpawnVolumeMesh *>(spawnVolume);
    unsigned triangles = mesh->tris.InlineSize();
    unsigned vertices = mesh->verts.size;
    if (!(triangles > 0 && vertices > 0))
        return;

    mesh->normals.SetSize(vertices);
    Array<Vector3f> faceNormals(0);
    ECBase::ECDynArray<ECBase::ECDynArray<unsigned> > adjacency(0);
    faceNormals.SetSize(triangles);
    adjacency.resize(vertices);

    for (unsigned i = 0; i < triangles; ++i)
    {
        const TriangleIndices16 *t = mesh->GetTriangle(i);
        unsigned ia = t->i0;
        unsigned ib = t->i1;
        unsigned ic = t->i2;
        adjacency[ia].FindOrAppend(i);
        adjacency[ib].FindOrAppend(i);
        adjacency[ic].FindOrAppend(i);

        Array<Vector3f> &positions = mesh->verts;
        edgeAB.v = _mm_sub_ps(positions[ia].simd, positions[ib].simd);
        _mm_store_ps(&edgeCB.x, _mm_sub_ps(positions[ic].simd, positions[ib].simd));
        CrossEdges(faceOrVertexNormal, edgeCB, edgeAB);
        faceNormals[i].simd = Vector3::Normalized(&unitNormal, &faceOrVertexNormal)->v;
    }

    for (unsigned i = 0; i < mesh->verts.size; ++i)
    {
        faceOrVertexNormal.v = zero.v;
        for (unsigned j = 0; j < adjacency[i].size(); ++j)
            faceOrVertexNormal.v = _mm_add_ps(faceOrVertexNormal.v, faceNormals[adjacency[i][j]].simd);
        mesh->normals[i].FromVector4Homogeneous(
            edgeCB.SetFromVector3W(&Vector3::Normalized(&unitNormal, &faceOrVertexNormal)->x, 0.0f));
    }
}
} // namespace GraphicsStructures
