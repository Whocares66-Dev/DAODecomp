#pragma once

// GraphicsStructures::ObjectNodeEmitter: the particle-emitter node. ObjectNode
// (+0) and the renderable-node interface at +0x180 (vftables 0x00AF800C,
// 0x00AF7FEC/FD8/FCC, 0x00AF7F3C). The kinds derive from it: Sprite,
// SpriteLinked, Mesh (class templates over their particle type), each
// overriding slots 33-39. Members: constructor 0x00541E00, destructor
// 0x005414E0 and their users.
#include "GraphicsStructures/ObjectNode.h"
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/EmitterParameters.h"
#include "GraphicsStructures/EmitterUpdateTask.h"
#include "Math/AABB.h"
#include "Math/Sphere.h"
#include "Math/Vector3f.h"
#include "Quaternion.h"
#include <string>
namespace Physics
{
class IPhysicsScene;
}
namespace Physics
{
class PhysicsActor;
}
namespace Renderer
{
class EmitterManager;
}

namespace GraphicsStructures
{
class ObjectNodeEmitterBlueprint;
struct EmitterUpdateContext;
class SplatObject;
class Splat;
template <class T> class Array;
class Object;
class SpriteParticle;
// One physics shape the emitter spawns on (12 bytes): BindToPhysicsShapes
// 0x005420F0 grows shapes by one through ResizeZeroFilled 0x00541AA0 (pad
// value: dword 0 at +0, fldz at +4, bytes 0 at +8 and +9), then stores the
// actor at +0, 0 at +4 and its two bool arguments at +8 and +9. The pad value
// is built member by member (the bytes past +9 are left as they were), so the
// struct has a constructor; a value-initialized aggregate zeroes all 12 bytes.
struct EmitterAttachmentShape
{
    EmitterAttachmentShape() : actor(0), spawnAccumulator(0.0f), spawnOnSurface(false), useNormalForVelocity(false)
    {
    }
    Physics::PhysicsActor *actor; // +0x0
    float spawnAccumulator;       // +0x4
    bool spawnOnSurface;          // +0x8
    bool useNormalForVelocity;    // +0x9
};
} // namespace GraphicsStructures
namespace GraphicsStructures
{

class ObjectNodeEmitter : public ObjectNode, public Graphics::IRenderableNode
{
  public:
    ObjectNodeEmitter(Object *owner,
                      ObjectNodeBlueprint *blueprint); // 0x00541E00
    virtual ~ObjectNodeEmitter();                      // 0x005414E0 (deleting 0x005418B0)
    virtual ECBase::ECString *GetName();               // 0x005B0F00
    virtual Graphics::IRenderableNode *vf2C();         // folded get this plus 0x180 or null
    virtual int GetKind() = 0;
    virtual void *GetExportValue(int tag,
                                 unsigned char *isObjectLevel);                     // 0x0053DAD0
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *context); // 0x0053EB80
    virtual void GetMemoryFootprint(int *total,
                                    int *other) = 0; // +0xC vftable slot 1, pure virtual
    virtual bool InitializeDrawBatch() = 0;          // 33
    // 34: two arguments (the overrides 0x00552CF0, 0x005534C0, 0x00583F80 end ret
    // 8 and test the byte [ebp+8], read dt at [ebp+0xC];
    // Object::PresimulateEmitters 0x0054839A pushes 1 and the time)
    virtual void Update(bool presimulate, float presimulateTime) = 0;
    virtual void RegisterPhysics(Physics::IPhysicsScene *physicsWorld) = 0;   // 35
    virtual void UnregisterPhysics(Physics::IPhysicsScene *physicsWorld) = 0; // 36
    virtual void vf94();                                                      // 37, folded no op
    virtual void SpawnParticle(
        float *position, float *direction, EmitterUpdateContext *updateContext,
        bool directionGiven) = 0;            // 38 (bool:
                                             // ObjectNodeEmitterSprite<PhysicsSpriteParticle>::SpawnParticle
                                             // 0x005525B0 hands it to Birth's bool
                                             // unconverted)
    virtual unsigned GetParticleCount() = 0; // 39
    // the +0x180 table's overrides
    virtual void UpdateBonePalette() = 0; // slot 16
    virtual void RenderPasses(Renderer::RenderContext *context, Graphics::MaterialPass *pass,
                              unsigned int index) = 0;               // slot 17
    virtual int GetPrimitiveCount();                                 // 0x00559FA0
    virtual int GetVertexCount();                                    // 0x00563790
    virtual Math::Matrix4x4f *GetWorldMatrix();                      // 0x0055B430
    virtual Math::Matrix4x4f *GetModelWorldMatrix();                 // 0x005B0EE0
    virtual Graphics::MaterialObjectInstance *GetMaterialInstance(); // 0x0055B440
    virtual void SetUserParameters(UserParamMap *);                  // 0x005413E0
    virtual void GetUserParamName(ECBase::ECString *out);            // 0x0053EE90
    virtual Graphics::IBaseObject *GetOwnerObject();                 // 0x00541610
    virtual bool SetVector4ArrayParameter(ECBase::ECString *name,
                                          ECBase::ECDynArray<Math::VectorUA4f> *array);        // 0x00559F20
    virtual unsigned char SetVectorParameter(ECBase::ECString *name, Math::VectorUA4f *value); // 0x00559EF0
    virtual unsigned char SetFloatParameter(ECBase::ECString *name, float value);              // 0x00559F50
    virtual bool SetTextureParameter(ECBase::ECString *name, ECBase::ECString *texture);       // 0x00559F80
    virtual bool RemoveTextureParameter(ECBase::ECString *name);                               // 0x005B0CB0
    virtual bool GetTextureDefaultName(ECBase::ECString *name, ECBase::ECString *out);         // 0x0055AFA0
    virtual Graphics::IRenderable *GetOwnerRenderable();                                       // 0x0053D9A0

    // outPositionAndVelocity: the particle's position and velocity, two vectors in a row (+0x00, +0x10 of both
    // MeshParticle and SpriteParticle)
    void Birth(__m128 *outPositionAndVelocity, const float *position, const float *direction,
               bool directionGiven); // 0x0053F980
    void BuildUpdateContext(EmitterUpdateContext *outContext, const Vector3f &position, const Vector3f &forward,
                            const Vector3f &cameraUp, const Vector3f &cameraRight); // 0x0053EBC0
    int ComputeSpawnCount(const float *movement, float dt);                         // 0x0053EC80
    void FadeIn();                                                                  // 0x0053DCD0
    void FadeOut();                                                                 // 0x0053DCB0
    void LoadLiveParametersFromBlueprint();                                         // 0x0053EEB0
    void LockSplatBuffer();                                                         // 0x0053DC80
    bool UnlockSplatBuffer();                                                       // 0x0053DC90
    void ResolveAttachPose(Object *parentObject);                                   // 0x005422D0
    bool BindToPhysicsShapes(Physics::PhysicsActor *actor, bool spawnOnSurface,
                             bool useNormalForVelocity);     // 0x005420F0
    void SubmitSplats(Renderer::RenderContext *drawContext); // 0x0053EE60
    void UpdateDistanceFade(float dt);                       // 0x0053F070
    void UpdateMotionFrames(bool resetPrevious);             // 0x00542440
    void UpdateParentTransform();                            // 0x00540300
    void FillSplats();                                       // 0x00540090
    void UpdateSplats(float dt);                             // 0x005411B0
    void RemoveAt(unsigned int index, Array<Splat> *array);  // 0x005404E0
    void SpawnSplat(SpriteParticle *particle);               // 0x005405E0
                                               // (ObjectNodeEmitterSprite<PhysicsSpriteParticle>::UpdateParticles
                                               // 0x00552491 passes a touched particle)
    // the physics material name, text (+0x314): an out-of-line accessor, folded
    // with folded get address 0x314 0x0053DCA0
    // (PhysicsSpriteParticle::CreatePhysicsActor 0x00554159 copies it into its
    // sphere's material name; UnregisterPhysics 0x00550310 releases the scene
    // material of that name)
    const ECBase::ECString &GetPhysicsMaterial() const; // 0x0053DCA0

    Math::AABB collision;                              // +0x1B0
    Math::Vector4f boundsMin;                          // +0x2F0
    Math::Vector4f boundsMax;                          // +0x300
    ObjectNodeEmitterBlueprint *emitterBlueprint;      // +0x310
    ECBase::ECString text;                             // +0x314
    EmitterParameters params;                          // +0x330
    bool burstArmed;                                   // +0x410
    int emitType;                                      // +0x414
    ObjectNode *targetNode;                            // +0x418
    Math::Sphere sphere;                               // +0x420
    Pathfinding::Vector4f worldPosition;               // +0x450
    Pathfinding::Vector4f previousWorldPosition;       // +0x460
    Pathfinding::Vector4f inheritPosition;             // +0x470
    Pathfinding::Vector4f previousInheritPosition;     // +0x480
    Quaternion worldRotation;                          // +0x490
    Quaternion inheritRotation;                        // +0x4A0
    Quaternion previousInheritRotationConjugate;       // +0x4B0
    bool attachmentBound;                              // +0x4C0
    ECBase::ECDynArray<EmitterAttachmentShape> shapes; // +0x4C4
    float attachmentTotalVolume;                       // +0x4D4
    SplatObject *splatObject;                          // +0x4D8
    bool clearRequested;                               // +0x4DC
    float opacity;                                     // +0x4E0
    Renderer::EmitterManager *emitterManager;          // +0x4E4 (EmitterManager::AddObject sets it)
    EmitterUpdateTask *updateTask;                     // +0x4E8
    bool boundsComputed;                               // +0x4EC
    int index;                                         // +0x4F0
    float distanceFade;                                // +0x4F4
    float distanceFadeDirection;                       // +0x4F8
    static float s_infinity;
};
} // namespace GraphicsStructures

// Free functions defined in ObjectNodeEmitter.cpp, declared here once for all users.
unsigned int RandomBelow(unsigned int);
