#pragma once

// GraphicsStructures::ObjectNodeEmitterBlueprint: the emitter node's blueprint
// (vftable 0x00AF9A54), derived from ObjectNodeBlueprint (0x130 bytes). Members
// through +0x30C from the matched users; bytes nothing proves are padding.
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/EmitterFlags.h"
#include "GraphicsStructures/EmitterSplatParameters.h"
#include "GraphicsStructures/SpawnVolume.h"
#include "ECBase/ECString.h"
#include "GraphicsStructures/EmitterFlipbook.h"
#include "Math/PointUA4f.h"
#include "Math/Vector3f.h"
#include <string>
#include <xmmintrin.h>

namespace Graphics
{
class IBaseObject;
}

namespace GraphicsStructures
{
class ObjectNodeEmitter;

struct EmitterPhysicsBindRule
{
    int type;                  // +0x00 (Object::BindCrustEmittersToPhysics 0x0054B9F8)
    bool spawnOnSurface;       // +0x04 (0x0054BA01)
    bool useNormalForVelocity; // +0x05 (0x0054B9FD)
    ECBase::ECString name;     // +0x08

    // ReadEmitterAttachments 0x0058E8F0 stores type and both flags before
    // constructing name
    EmitterPhysicsBindRule() : type(0), spawnOnSurface(false), useNormalForVelocity(false)
    {
    }
};
class ObjectNodeEmitterBlueprint : public ObjectNodeBlueprint
{
  public:
    virtual bool IsEmitter() // folded return true 0x004137C0
    {
        return true;
    }
    virtual ObjectNodeEmitterBlueprint *GetEmitterBlueprint() // folded return this 0x0079AF30
    {
        return this;
    }
    ObjectNodeEmitterBlueprint();                    // 0x00561B10
    virtual ~ObjectNodeEmitterBlueprint();           // 0x00561980 (deleting destructor
                                                     // 0x00561A70)
    virtual void GetMemoryFootprint(int *a, int *b); // 0x005604D0
    virtual ObjectNode *Instantiate(char **cursor, unsigned int *context, Object *owner, Object *crustTarget,
                                    ObjectBlueprint *objectBlueprint,
                                    Graphics::GraphicsDriver *driver);                   // 0x005613D0
    virtual unsigned GetNodeSize();                                                      // 0x0055FFE0
    virtual void AttachToObject(Object *model, GraphicsStructures::ObjectNode *emitter); // slot 6, 0x00560370
    virtual unsigned char GetUseVariationTint();                                         // 0x00561A60
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *collector);    // 0x005603B0
    static ObjectNodeEmitter *ConstructLinkedPhysicsSpriteNode(void *memory, Object *owner,
                                                               ObjectNodeBlueprint *blueprint); // 0x005601A0
    static ObjectNodeEmitter *ConstructLinkedSpriteNode(void *memory, Object *owner,
                                                        ObjectNodeBlueprint *blueprint); // 0x005600E0
    static ObjectNodeEmitter *ConstructMeshNode(void *memory, Object *owner,
                                                ObjectNodeBlueprint *blueprint); // 0x00560080
    static ObjectNodeEmitter *ConstructPhysicsSpriteNode(void *memory, Object *owner,
                                                         ObjectNodeBlueprint *blueprint); // 0x00560200
    static ObjectNodeEmitter *ConstructSpriteNode(void *memory, Object *owner,
                                                  ObjectNodeBlueprint *blueprint); // 0x00560140
    void EvaluateAgeMap(Math::PointUA4f &outRgba, float *outScaleX, float *outScaleY,
                        ECBase::ECDynArray<AgeMapKey> *ageMap, float t, const Math::PointUA4f &colourMul, float mulX,
                        float mulY, float size);                                    // 0x005607C0
    void PrepareAgeMap(ECBase::ECDynArray<AgeMapKey> *ageMap);                      // 0x00560620
    void FinishLoading();                                                           // 0x00561E30
    void SampleSpawnVolume(Math::Vector4f *outPosition, Math::Vector4f *outNormal); // 0x00560010
    ECBase::ECString *GetSemanticName();                                            // 0x0087DE40
    Graphics::IBaseObject *GetMeshParticleModel();                                  // 0x00560070
    ECBase::ECString *GetMaterialName();                                            // 0x00560060
    ObjectNode *CreatePhysicsEmitter(char **cursor, unsigned int *context, Object *owner, Object *crustTarget,
                                     ObjectBlueprint *objectBlueprint,
                                     Graphics::GraphicsDriver *driver); // 0x00560E10
    ObjectNode *CreateStandardEmitter(char **cursor, unsigned int *context, Object *owner, Object *crustTarget,
                                      ObjectBlueprint *objectBlueprint,
                                      Graphics::GraphicsDriver *driver); // 0x005609E0
    EmitterFlags options;                                                // +0x130
    ECBase::ECString materialName;                                       // +0x134
    ECBase::ECString materialLibrary;                                    // +0x150
    int orientationMode;                                                 // +0x16C
    int alignmentMode;                                                   // +0x170
    int emitType;                                                        // +0x174
    float birthrate;                                                     // +0x178
    float birthrateRange;                                                // +0x17C
    float life;                                                          // +0x180
    float lifeRange;                                                     // +0x184
    float scaleRange;                                                    // +0x188
    float initialSpeed;                                                  // +0x18C
    float initialSpeedRange;                                             // +0x190
    float acceleration;                                                  // +0x194
    float gravityMultiplier;                                             // +0x198
    float initialRollBase;                                               // +0x19C, the particle roll base
                                                                         // (ObjectNodeEmitterSprite<T>::SpawnParticle
                                                                         // 0x005525B0/0x00552AF0 pass it to
                                                                         // SpriteParticle::InitOrientation)
    float initialRollRange;                                              // +0x1A0, the roll range (same calls)
    float initialRotationSpeed;                                          // +0x1A4
    float initialRotationSpeedRange;                                     // +0x1A8
    float rotationalAcceleration;                                        // +0x1AC
    Vector3f worldAxisAcceleration;                                      // +0x1B0 (the constructor zeroes x, y, z only)
    float spawnSpreadX;                                                  // +0x1C0
    float spawnSpreadY;                                                  // +0x1C4
    float movementSpreadX;                                               // +0x1C8
    float movementSpreadY;                                               // +0x1CC
    float invMovementSpreadUpdateDelay;                                  // +0x1D0
    ECBase::ECDynArray<AgeMapKey> ageMap;                                // +0x1D4
    Math::PointUA4f ageMapColorMultiplier; // +0x1E4 (copied dword-wise to EmitterParameters::ageMapColorMultiplier)
    float ageMapScaleXMultiplier;          // +0x1F4
    float ageMapScaleYMultiplier;          // +0x1F8
    SpawnVolume *spawnVolume;              // +0x1FC
    EmitterFlipbook flip;                  // +0x200 (constructor 0x0053DAB0)
    EmitterSplatParameters splat;          // +0x20C
    ECBase::ECDynArray<EmitterPhysicsBindRule> physicsBindRules; // +0x270
    float targetAttraction;                                      // +0x280
    float targetRadius;                                          // +0x284
    ECBase::ECString targetName;                                 // +0x288
    float restitution;                                           // +0x2A4
    float dynamicFriction;                                       // +0x2A8
    char pad2AC[0x4];
    unsigned int ribbonCycleLength; // +0x2B0, the ribbon's cycle length
                                    // (ObjectNodeEmitterSpriteLinked<T>::SpawnParticle
                                    // 0x00584A90/0x00584E10: unsigned modulus of +0x528,
                                    // skipped when 0)
    unsigned char ignoreDistortion; // +0x2B4
    char pad2B5[0x3];
    int lod;                        // +0x2B8
    unsigned char useVariationTint; // +0x2BC
    char pad2BD[0x3];
    Graphics::IBaseObject *meshParticleModel; // +0x2C0
    Vector3f defaultNormal;                   // +0x2D0 (built from Vector3f::UnitZ())
    Vector3f defaultTangent;                  // +0x2E0 (built from Vector3f::UnitX())
    ECBase::ECString userParamName;           // +0x2F0
};
} // namespace GraphicsStructures
