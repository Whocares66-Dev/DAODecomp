#pragma once
// GraphicsStructures::Object, from the exe.
// - Size 0x310 (0x00568678 push 0x310 before operator new and the constructor 0x0054F990).
// - Bases, from its RTTI (vftable 0x00AF85DC): Graphics::IAnimatable +0, Graphics::IRenderable +4,
//   Graphics::IBaseObject +8 (with IMemoryFootprint), Physics::ISimulatable +0xC, FacialAnimation::IFaceAnimatable +0x10:
//   five vftables (0x00AF85DC, 0x00AF85B4, 0x00AF8434, 0x00AF83FC, 0x00AF83E4).
// - A virtual introduced by a later base runs with `this` at that base: IRenderable's (GetBounds 0x00549B80 ...) see
//   the object at +4, so their [esi+0x13c] is the member at +0x140. In Object terms every Vector4f member sits on a
//   16-byte offset, as its movaps require.
// - Members and offsets: DAOAddressLibrary data/structs.csv (instruction evidence per member). Bytes no evidence
//   names stay padding.
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "Quaternion.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointer.h"
#include "General/SafePointer.h"
#include "Graphics/IAnimatable.h"
#include "Graphics/IRenderable.h"
#include "Graphics/IBaseObject.h"
#include "Physics/ISimulatable.h"
#include "FacialAnimation/IFaceAnimatable.h"

namespace Graphics { class IRenderableNode; class ISceneInstance; }
namespace Physics { class PhysicsObject; }
namespace FacialAnimation { class FacialAnimationPlayer; }
namespace Animation { class ModelAnimationTree; class AnimationTask; struct BlendNode; struct ClipContribution; }

namespace GraphicsStructures {
class ObjectNode;
class ObjectBlueprint;
class ObjectNodeEmitter;
class ILight;
class Dependency;
class TriggerSubObject;
class CrustHookMap;
class RemoteMaterial;
struct ExportValue;

class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject,
               public Physics::ISimulatable, public FacialAnimation::IFaceAnimatable {
public:
    // IRenderable (this at +4)
    virtual bool UpdateTransforms(ECBase::ECDynArray<Graphics::IRenderableNode*>** renderableNodesOut);  // slot 0, 0x00548ED0
    virtual void GetBounds(float* minOut, float* maxOut, bool toWorld);             // slot 5, 0x00549B80
    virtual bool GetWorldBoundingSphere(Math::Vector4f* center, float* radius);     // slot 7, 0x00545540
    void ComputeBoundsFromMeshNodes(float* minOut, float* maxOut);                 // 0x00549140

    // IBaseObject (this at +8)
    virtual void SetPlace(const Math::Vector4f* place);                             // slot 4, 0x00543470
    virtual void SetOrientation(const Quaternion* orientation);                     // slot 7, 0x005435D0
    virtual void SetFlagBits(unsigned int bits);                                     // slot 39, 0x00549640
    virtual void ClearFlagBits(unsigned int bits);                                   // slot 40, 0x00549660
    virtual unsigned int GetFlags();                                                 // slot 41, 0x0054F850
    virtual void BakeStatic();                                                       // slot 63, 0x00545E30
    virtual void GetSnapToPointPosition(float* out, unsigned int index);            // slot 72, 0x00547E10
    virtual void ResetRemoteMaterial();                                              // slot 87, 0x00543EB0

    char pad14[0x38 - 0x14];
    unsigned int groupsMask;                                                         // +0x38
    bool groupsMaskPending;                                                          // +0x3C
    char pad3D[0x40 - 0x3D];
    General::SafePointer<ObjectBlueprint> blueprint;                                 // +0x40 (~Object 0x0054F230 assigns it through 0x00458420)
    ECBase::ECDynArray<Multithreading::SynchSafePointer<ObjectBlueprint> > parts;  // +0x48
    ObjectNode* rootNode;                                                            // +0x58
    float scale;                                                                     // +0x5C
    ECBase::ECDynArray<Graphics::IRenderableNode*> renderableNodes;                  // +0x60
    ECBase::ECDynArray<ILight*> lightNodes;                                          // +0x70
    ECBase::ECDynArray<ObjectNode*> boneNodes;                                       // +0x80
    ECBase::ECDynArray<Object*> attachedObjects;                                     // +0x90
    ECBase::ECDynArray<ObjectNodeEmitter*> emitters;                                 // +0xA0
    ECBase::ECDynArray<ObjectNode*> physicsNodes;                                    // +0xB0
    ECBase::ECDynArray<ObjectNode*> snapToPointNodes;                                // +0xC0
    ECBase::ECDynArray<ObjectNode*> usePointNodes;                                   // +0xD0
    bool physicsNodesBuilt;                                                          // +0xE0
    bool snapToPointsBuilt;                                                          // +0xE1
    bool usePointsBuilt;                                                             // +0xE2
    char padE3;
    int headBaseNodeIndex;                                                           // +0xE4
    void* trackedNode;                                                               // +0xE8
    bool placeChanged;                                                               // +0xEC
    bool transformsPending;                                                          // +0xED
    bool forceUpdate;                                                                // +0xEE
    unsigned char flagEF;                                                            // +0xEF
    bool hasEmitterBindRules;                                                        // +0xF0
    char padF1[0x100 - 0xF1];
    Math::Vector4f place;                                                            // +0x100
    Math::Vector4f lastPlace;                                                        // +0x110
    Quaternion orientation;                                                          // +0x120
    Math::Vector4f lastOrientation;                                                  // +0x130
    Math::Vector4f boundsMin;                                                        // +0x140
    Math::Vector4f boundsMax;                                                        // +0x150
    ECBase::ECString textureVariant;                                                 // +0x160
    ECBase::ECDynArray<Animation::ModelAnimationTree*> animationTrees;               // +0x17C
    char pad18C[0x1AC - 0x18C];
    ECBase::ECDynArray<Physics::PhysicsObject*> physicsObjects;                      // +0x1AC (BakeStatic 0x00545E30 bakes only when it is empty)
    Physics::PhysicsObject* physicsObject;                                           // +0x1BC
    FacialAnimation::FacialAnimationPlayer* facialAnimationPlayer;                   // +0x1C0
    char pad1C4[0x1D4 - 0x1C4];
    ECBase::ECDynArray<ExportValue> exportValues;                                    // +0x1D4
    char exportCopies[0x10];                                                         // +0x1E4 (ECDynArray of 12-byte records)
    char pad1F4[0x1F8 - 0x1F4];
    ECBase::ECDynArray<Dependency*> dependencies;                                    // +0x1F8
    ECBase::ECDynArray<Animation::BlendNode> blendNodes;                             // +0x208
    ECBase::ECDynArray<Animation::ClipContribution> overrideClips;                   // +0x218
    ECBase::ECDynArray<Animation::ClipContribution> additiveClips;                   // +0x228
    ECBase::ECDynArray<Object*> boundingShapeObjects;                                // +0x238
    TriggerSubObject* triggerSubObject;                                              // +0x248
    void* simulatableUserData;                                                       // +0x24C
    Object* boundsBox;                                                               // +0x250
    char pad254[0x258 - 0x254];
    void* room;                                                                      // +0x258
    Graphics::ISceneInstance* scene;                                                 // +0x25C
    char pad260[0x264 - 0x260];
    ECBase::ECDynArray<Dependency*> dependents;                                      // +0x264
    CrustHookMap* crustMap;                                                          // +0x274
    bool isCrustEffect;                                                              // +0x278
    unsigned char flag279;                                                           // +0x279
    char pad27A[0x27C - 0x27A];
    char morphRef[8];                                                                // +0x27C (a SynchSafePointer)
    char pad284[0x290 - 0x284];
    Math::Vector4f animationScale;                                                   // +0x290
    bool applyAnimationTrees;                                                        // +0x2A0
    char pad2A1[0x2A4 - 0x2A1];
    Animation::AnimationTask* animationTask;                                         // +0x2A4
    char pad2A8[0x2B0 - 0x2A8];
    Math::Vector4f boundingSphereCenter;                                             // +0x2B0
    float boundingSphereRadius;                                                      // +0x2C0
    Math::VectorUA4f tintColor;                                                      // +0x2C4
    float variationTint[4];                                                          // +0x2D4
    char pad2E4[0x2E8 - 0x2E4];
    double animationSpeed;                                                           // +0x2E8
    int soundMaterial;                                                               // +0x2F0
    RemoteMaterial* remoteMaterial;                                                  // +0x2F4
    void* appliedRemoteMaterial;                                                     // +0x2F8
    bool hasAppliedRemoteMaterial;                                                   // +0x2FC
    char pad2FD[0x300 - 0x2FD];
    void* umbraProxy;                                                                // +0x300
    int roomId1;                                                                     // +0x304
    int roomId2;                                                                     // +0x308
    void* lightState;                                                                // +0x30C
};
}
