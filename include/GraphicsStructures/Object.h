#pragma once
#include "Animation/ModelAnimationTree.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "Quaternion.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointer.h"
#include "Graphics/IAnimatable.h"
#include "Graphics/IRenderable.h"
#include "Graphics/IBaseObject.h"
#include "Physics/ISimulatable.h"
#include "FacialAnimation/IFaceAnimatable.h"

namespace Graphics
{
class MemoryFootprintTally;
}
// GraphicsStructures::Object, from the exe.
// - Size 0x310 (0x0056867D push 0x310 before operator new and the constructor
// 0x0054F990).
// - Bases, from its RTTI (vftable 0x00AF85DC): Graphics::IAnimatable +0,
// Graphics::IRenderable +4,
//   Graphics::IBaseObject +8 (with IMemoryFootprint), Physics::ISimulatable
//   +0xC, FacialAnimation::IFaceAnimatable +0x10: five vftables (0x00AF85DC,
//   0x00AF85B4, 0x00AF8434, 0x00AF83FC, 0x00AF83E4).
// - A virtual introduced by a later base runs with `this` at that base:
// IRenderable's (GetBounds 0x00549B80 ...) see
//   the object at +4, so their [esi+0x13c] is the member at +0x140. In Object
//   terms every Vector4f member sits on a 16-byte offset, as its movaps
//   require.
// - Members and offsets: each with its instruction
// evidence. Bytes no evidence
//   names stay padding.
namespace GraphicsStructures
{
class Object;
}
class IRoomLayout;
namespace Physics
{
class IPhysicsScene;
}
namespace GUI
{
class HeadPreset;
}
namespace Renderer
{
class LightStateOwner;
struct UmbraBinding;
} // namespace Renderer

namespace Animation
{
class AnimationTree;
}
namespace Graphics
{
class MaterialObjectInstance;
}

namespace Graphics
{
class IAnimatableNode;
class IRenderableNode;
class ISceneInstance;
} // namespace Graphics
namespace Physics
{
class PhysicsObject;
class PhysicsActor;
} // namespace Physics
namespace FacialAnimation
{
class FacialAnimationPlayer;
}
namespace Animation
{
class ModelAnimationTree;
class AnimationTask;
struct BlendNode;
struct ClipContribution;
class ProceduralController;
} // namespace Animation

namespace GraphicsStructures
{
class Morph;
class ObjectNode;
class IObjectNodeFunctor;
class ObjectBlueprint;
class ObjectNodeEmitter;
class ILight;
class Dependency;
struct TriggerSubObject;
class CrustHookMap;
class RemoteMaterial;
class ExportValue;

class Object : public Graphics::IAnimatable,
               public Graphics::IRenderable,
               public Graphics::IBaseObject,
               public Physics::ISimulatable,
               public FacialAnimation::IFaceAnimatable
{
  public:
    // 0x0054F990 (ret 0x14): the name is copied to modelName, a/b/groupsMask
    // stored at +0x30/+0x34/+0x38; a set flag marks flags bit 4, else the object
    // registers with GraphicsStructuresManager (slot 8, its IBaseObject)
    Object(const ECBase::ECString &name, unsigned int objectId, unsigned int actorObjectId, unsigned int groupsMask,
           bool flag);
    virtual ~Object(); // slot  0, 0x0054F230
    // IAnimatable (this at +0): slots 1-40, then Object's own slots 41-63 of the
    // primary table 0x00AF85DC
    virtual void vfunction1(void *array);                 // slot  1, 0x005494F0
    virtual Animation::AnimationTask *GetAnimationTask(); // slot  2, 0x0054F660 (returns animationTask +0x2A4;
                                                          // UpdateAnimationNow 0x00549600 calls its Execute)
    virtual void UpdateAnimationNow();                    // slot  3, 0x00549600
    virtual ObjectNode *FindNodeByName(const ECBase::ECString *name); // slot  4, 0x005426A0
    virtual Animation::ModelAnimationTree *FindAnimationTree(
        const ECBase::ECString &treeName); // slot  5, 0x005485E0 (by reference: AddAnimationTree
                                           // 0x0054D230 passes a temporary built from a wchar_t*)
    virtual bool AddAnimationTree(Multithreading::SynchSafePointer<Animation::AnimationTree>
                                      animationTree);                   // slot  6, 0x0054D230 (by value, ret 8:
                                                                        // tests its target, Get, CreateInstance)
    virtual bool RemoveAnimationTree(const ECBase::ECString *treeName); // slot  7, 0x0054D320
    virtual bool PlayAnimationNode(ECBase::ECString *treeName, ECBase::ECString *nodeName, float speed,
                                   float startTime); // slot  8, 0x005486C0
    virtual bool StopAnimationNode(const ECBase::ECString *treeName,
                                   const ECBase::ECString &nodeName); // slot  9, 0x00546EB0
    virtual bool SetAnimationNodeSpeed(const ECBase::ECString *treeName, const ECBase::ECString *nodeName,
                                       float speed);                   // slot 10, 0x00546F00
    virtual void SetAnimationScale(float scale);                       // slot 11, 0x00542680
    virtual void SetAnimationScaleVector(const Math::Vector4f *scale); // slot 12, 0x0054F7C0
    virtual int *GetAnimationScaleVector();                            // slot 13, 0x0054F7E0
    virtual bool SeekAnimationNode(const ECBase::ECString *treeName, const ECBase::ECString *nodeName, float time,
                                   bool flag); // slot 14, 0x00546F40
    virtual float GetAnimationNodeTime(const ECBase::ECString *treeName,
                                       const ECBase::ECString *nodeName); // slot 15, 0x00546F90
    virtual bool PlayAnimationNodes(ECBase::ECString *treeName, ECBase::ECDynArray<ECBase::ECString> *nodeNames,
                                    float speed,
                                    float startTime); // slot 16, 0x00548730 (ret 0x10)
    virtual bool StopAnimationNodes(const ECBase::ECString *treeName,
                                    const ECBase::ECDynArray<ECBase::ECString> *nodeNames); // slot 17, 0x00546FD0
    virtual bool SetAnimationNodeWeight(const ECBase::ECString *treeName, const ECBase::ECString &nodeName,
                                        float weight,
                                        float second); // slot 18, 0x00547090
    virtual bool SetAnimationNodeWeightEased(const ECBase::ECString *treeName, const ECBase::ECString *nodeName,
                                             float weight,
                                             float second); // slot 19, 0x005470E0
    virtual bool SetAnimationNodeWeightCurve(const ECBase::ECString *treeName, const ECBase::ECString *nodeName,
                                             float *a,
                                             bool b); // slot 20, 0x00547130
    virtual float GetAnimationNodeWeight(const ECBase::ECString *treeName,
                                         const ECBase::ECString &nodeName); // slot 21, 0x005471C0
    virtual bool SetAnimationNodeNotifyTime(const ECBase::ECString *treeName, const ECBase::ECString *nodeName,
                                            float time); // slot 22, 0x00547170
    virtual const wchar_t *GetAnimationNodeClipName(const ECBase::ECString *treeName,
                                                    const ECBase::ECString *nodeName); // slot 23, 0x00549D80
    virtual void RemoveAllAnimationTrees();                                            // slot 24, 0x0054D4A0
    virtual void UpdatePhase(double t, unsigned int phase);                            // slot 25, 0x00546B90
    virtual GraphicsStructures::ObjectNode *GetRootNode();                             // slot 26, 0x0052AE60 (rootNode)
    virtual float GetClipLength(const ECBase::ECString *name,
                                const ECBase::ECString *param); // slot 27, 0x00547210
    virtual bool IsAnimationNodeAdditive(const ECBase::ECString *clipName,
                                         const ECBase::ECString *treeName); // slot 28, 0x005472E0
    virtual bool IsAnimationNodeOverride(const ECBase::ECString *clipName,
                                         const ECBase::ECString *treeName); // slot 29, 0x005473C0
    virtual unsigned char IsAnimationNodeLooping(const ECBase::ECString *clipName,
                                                 const ECBase::ECString *treeName); // slot 30, 0x005474A0
    virtual unsigned int slot31();                                                  // slot 31, 0x004431A0 (objectId)
    virtual bool HasAnimationNode(const ECBase::ECString &treeName,
                                  const ECBase::ECString &nodeName); // slot 32, 0x00546C50
    virtual void AddDependent(Dependency *dependency);      // slot 33, 0x0054DCA0 (push_back on dependents +0x264;
                                                            // Dependency::Initialize 0x00568BB0 passes itself)
    virtual void RemoveDependent(Dependency *dependency);   // slot 34, 0x0054A2B0
    virtual void SetApplyAnimationTrees(bool value);        // slot 35, 0x0054F6D0
    virtual void SetAnimationSpeed(double speed);           // slot 36, 0x0054F830
    virtual bool IsVisible();                               // slot 37, 0x0054F6B0
    virtual bool TakeNewOrSwappedFlag();                    // slot 38, 0x00542A70
    virtual void ResetHeadBaseNodeToRest();                 // slot 39, 0x00543410 (signature not settled)
    virtual int CountPlayingAnimationEntries();             // slot 40, 0x00546A70
    virtual Graphics::ISceneInstance *GetScene();           // slot 41, 0x0054F610
    virtual void SetScene(Graphics::ISceneInstance *scene); // slot 42, 0x0054F620
    virtual Multithreading::SynchSafePointer<ObjectBlueprint> *GetBlueprint(); // slot 43, 0x00571500 (folded get
                                                                               // address 0x40, folded: lea
                                                                               // eax,[ecx+0x40], &blueprint)
    virtual void FindMaterialInstanceFromRoot(ECBase::ECString *argument); // slot 44, 0x00542660
    virtual ECBase::ECDynArray<Graphics::MaterialObjectInstance *> FindMaterialInstancesByName(
        ECBase::ECString *name); // slot 45, 0x0054CCA0
    virtual void ShowBoundsBox(bool show,
                               Graphics::ISceneInstance *scene);                    // slot 46, 0x00545830
    virtual ECBase::ECDynArray<Graphics::IBaseObject *> *GetBoundingShapeObjects(); // slot 47, 0x0054CE30 (returns
                                                                                    // &boundingShapeObjects)
    virtual void UpdateControllers(double dt);                                      // slot 48, 0x00547580
    virtual void BuildClipLists(double);                                            // slot 49, 0x0054D4B0
    virtual void UpdateTreeWeights();                                               // slot 50, 0x00547640
    virtual void UpdateAnimationControllers(double dt);    // slot 51, 0x00549E30 (ret 8; UpdatePhase 0x00546B90 passes
                                                           // its time)
    virtual void UpdateBoundsBoxAndExports(double unused); // slot 52, 0x005476A0
    virtual void SetByte_0xEF(const unsigned char *value); // slot 53, 0x0054F6E0
    virtual ECBase::ECString GetModelNameCopy();           // slot 54, 0x00543440 (returned by value)
    virtual unsigned char GetByte_0xEF(); // slot 55, 0x0054F760 (mov al,[ecx+0xEF]: flagEF; the library
                                          // reads unsigned char)
    virtual float GetScale();             // slot 56, 0x0054F7B0 (folded get float 0x5C, folded)
    virtual Multithreading::SynchSafePointer<Morph> *GetMorphSafePointer(); // slot 57, 0x0054F7F0 (&morphRef)
    virtual void CacheSoundMaterial();                                      // slot 58, 0x00543E70
    virtual const ECBase::ECString *GetHeadBaseNodeName();                  // slot 59, 0x00543DE0
    virtual const ECBase::ECString *GetNeckNodeName();                      // slot 60, 0x00543E00
    virtual const ECBase::ECString *GetMouthBaseNodeName();                 // slot 61, 0x00543DF0
    virtual bool IntersectTriggerSegment(const Math::Vector4f *start, Math::Vector4f *end, int *index,
                                         Math::Vector4f *hit, Math::Vector4f *outNormal); // slot 62, 0x00546070
    virtual Graphics::MaterialObjectInstance *FindMaterialInstanceByNodeName(
        ObjectNode *node,
        const ECBase::ECString &nodeName); // slot 63, 0x005469C0

    // IBaseObject (this at +8): the slots not declared above
    virtual ECBase::ECString *slot02();             // slot  2, 0x00403C70 (folded get address 0xC: lea eax,[ecx+0xC])
    virtual const ECBase::ECString *GetModelName(); // slot  3, 0x00542FC0
    virtual void SetPlaceXYZ(const float *xyz);     // slot  5, 0x00543590
    virtual void SetPlaceTeleport(const Math::Vector4f *place);    // slot  6, 0x00547940
    virtual void SetTextureVariant(ECBase::ECString *variantName); // slot  8, 0x005459E0
    virtual bool GetTexturedMeshNames(wchar_t *out,
                                      unsigned int capacity); // slot  9, 0x00547AE0
    virtual void SetLightmapOnMeshNodes(wchar_t *textures, const Math::VectorUA4f *offsetScale,
                                        const wchar_t *meshName);                       // slot 10, 0x00545A90
    virtual void ApplyLightmapRecords(ECBase::ECDynArray<MeshLightmapRecord> *records); // slot 11, 0x00548860
    virtual void vfunction12(int value);                                                // slot 12, 0x00545C20
    virtual Math::Vector4f GetPlace();                          // slot 13, 0x0054F8C0 (adjustor{4};
                                                                // IRenderable slot 3 0x0054F6F0, by value)
    virtual Quaternion GetOrientation();                        // slot 14, 0x0054F8D0 (adjustor{4}; IRenderable slot 4
                                                                // 0x0054F720, by value)
    virtual int GetObjectId();                                  // slot 15, 0x0055CBD0 (objectId: mov eax,[ecx+0x28])
    virtual void SetObjectId(int);                              // slot 16, 0x0054F750 (objectId: mov [ecx+0x28])
    virtual bool IsInScene(Graphics::ISceneInstance *scene);    // slot 17, 0x0054F630
    virtual Graphics::IAnimatable *AsAnimatable();              // slot 19, 0x0054F790 (const/non-const pair: see
                                                                // IBaseObject.h)
    virtual const Graphics::IAnimatable *AsAnimatable() const;  // slot 18, 0x0054F790
    virtual Physics::ISimulatable *AsSimulatable();             // slot 21, 0x0054F770
    virtual const Physics::ISimulatable *AsSimulatable() const; // slot 20, 0x0054F770
    virtual Graphics::IRenderable *AsRenderable();              // slot 23, 0x0054F780
    virtual const Graphics::IRenderable *AsRenderable() const;  // slot 22, 0x0054F780
    virtual FacialAnimation::IFaceAnimatable *AsFaceAnimatable(); // slot 24, 0x0054F7A0
    virtual IObjectNodeMesh *GetSingleMeshInterface();            // slot 25, 0x00545C90
    virtual unsigned int GetNodesOfKind(
        int kind,
        ECBase::ECDynArray<Graphics::IRenderableNode *> *outNodes); // slot 26, 0x0054B6C0
    virtual CrustHookMap *GetCrustMap();                            // slot 27, 0x0054F800 (crustMap)
    virtual Graphics::IRenderableNode *FindRenderableNodeByName(const ECBase::ECString *name); // slot 28, 0x00545D90
    virtual bool HasNodeOfKind(int kind);                                                      // slot 29, 0x00545D20
    virtual ObjectNodeCrust *FindCrustHookNodeByName(int hookId,
                                                     const ECBase::ECString &name); // slot 30, 0x00547D60
    virtual Graphics::IAnimatableNode *FindCrustHookNode(int hookId);               // slot 31, 0x00547D20
    virtual bool IsCrustEffect();                      // slot 32, 0x0054F810 (isCrustEffect: mov al,[ecx+0x270])
    virtual unsigned char HasInstantiatedCrustHooks(); // slot 33, 0x0054F820 (hasInstantiatedCrustHooks +0x279)
    virtual bool HasTriggerSubObject();                // slot 34, 0x00542950
    virtual void SetKinematic();                       // slot 35, 0x005428B0
    virtual void SetDynamic();                         // slot 36, 0x005428D0
    virtual void SetRoom(IRoomLayout *newRoom);        // slot 37, 0x00548D50
    virtual void SetRoomId(int roomId);                // slot 38, 0x00548DD0
    virtual void SetRootNodeScale(const Math::Vector4f *scale); // slot 42, 0x00542FE0
    virtual void SetUniformScale(float scale);                  // slot 43, 0x00545330
    virtual void GetWorldBoundingBoxCorners(Math::Vector4f *c0, Math::Vector4f *c1, Math::Vector4f *c2,
                                            Math::Vector4f *c3, Math::Vector4f *c4, Math::Vector4f *c5,
                                            Math::Vector4f *c6,
                                            Math::Vector4f *c7); // slot 44, 0x0054F930 (adjustor{4} to IRenderable
                                                                 // slot 6, 0x00543010, ret 0x20)
    virtual ECBase::ECDynArray<ILight *> *GetLightNodes();       // slot 45, 0x00439320 (&lightNodes)
    virtual Graphics::IBaseObject *GetBoundsBoxInterface();      // slot 46, 0x0054F860
    virtual Graphics::IBaseObject *CreateCopy(ECBase::ECString *name); // slot 48, 0x0054FE20
    virtual bool SetMorph(const Multithreading::SynchSafePointer<Morph> *morphPointer,
                          bool highLod); // slot 49, 0x0054EB20
    virtual bool ApplyMorphByName(const ECBase::ECString *morphName,
                                  bool highLod); // slot 50, 0x0054A2E0
    virtual bool ClearMorph();                   // slot 51, 0x0054ECA0
    virtual bool AddMorphTargets(const ECBase::ECString *name,
                                 GUI::HeadPreset *preset);            // slot 52, 0x0054EE40
    virtual int BindEmittersToPhysics(Graphics::IBaseObject *object); // slot 53, 0x0054DD80 (ret 4; AttachToObjectNode
                                                                      // passes the attached object as IBaseObject)
    virtual void UnbindEmittersFromPhysics(Graphics::IBaseObject *effectInterface); // slot 54, 0x0054E0C0
    virtual bool AttachEffectObject(Graphics::IBaseObject *effectObject);           // slot 55, 0x00543BD0
    virtual void DetachEffectObject(Graphics::IBaseObject *effectObject);           // slot 56, 0x00543CC0
    virtual void ReleaseDependents();                                               // slot 57, 0x00549690
    virtual void RebindDependents();                                                // slot 58, 0x00549740
    virtual bool AttachToObjectNodeByHandle(ECBase::ECString *handle,
                                            const ECBase::ECString *nodeName); // slot 59, 0x005427B0
    virtual bool AttachToObjectNode(Object *targetObject, ObjectNode *targetNode, const ECBase::ECString *nodeName,
                                    const Math::VectorUA4f *offsetTranslation,
                                    const Quaternion *offsetRotation); // slot 60, 0x0054D860 (ret 0x14)
    virtual bool DetachFromObjectNodeByHandle(ECBase::ECString *handle,
                                              const ECBase::ECString *nodeName); // slot 61, 0x00542810
    virtual bool DetachFromNode(ObjectNode *node);                               // slot 62, 0x0054A1A0
    virtual void TriggerEmitterBurst(const wchar_t *name);                       // slot 64, 0x00549800
    // MSVC places overloaded virtuals in reverse declaration order: the handle
    // form (slot 66) is declared first.
    virtual bool AttachEmitterTargetToObjectNode(
        const ECBase::ECString *emitterNodeName, ECBase::ECString *targetHandle,
        const ECBase::ECString *targetNodeName); // slot 66, 0x00542860 (ret 0xC)
    virtual bool AttachEmitterTargetToObjectNode(const ECBase::ECString *emitterNodeName, Object *targetObject,
                                                 ObjectNode *targetNode); // slot 65, 0x00543660 (ret 0xC)
    virtual void SetTintColor(const Vector3 *src);                        // slot 67, 0x00546920
    virtual void SetTintAlpha(const float *alpha);                        // slot 68, 0x00546970
    virtual void SetVariationTint(const Math::VectorUA4f *tint);          // slot 69, 0x00546700
    virtual void slot70(float *);                                         // slot 70, 0x00455850 (signature not settled)
    virtual unsigned GetSnapToPointCount();                               // slot 71, 0x0054BAC0
    virtual void GetSnapToPointRotation(float *out, unsigned int index);  // slot 73, 0x00547EF0
    virtual unsigned int GetUsePointCount();                              // slot 74, 0x0054BBC0
    virtual ObjectNode *GetUsePointNode(unsigned int index);              // slot 75, 0x00547FA0
    virtual void SetTransformsDirty(bool dirty);                          // slot 76, 0x0054F8A0
    virtual void SetClothSimulationEnabled(bool enabled);                 // slot 77, 0x00543E10
    virtual void SetUserParametersOnNodes(
        ECBase::ECHashMap<ECBase::ECString, Math::VectorUA4f, ECBase::ECHashParams<ECBase::ECString> >
            *parameters);                                                               // slot 78, 0x005462F0
    virtual void OnObjectAttached(Graphics::IBaseObject *childInterface);               // slot 79, 0x00549970
    virtual void RemoveRemoteMaterial(Graphics::IBaseObject *material);                 // slot 80, 0x00546490
    virtual bool HasRemoteMaterial();                                                   // slot 81, 0x0054F880
    virtual void SetEnvModelCutAwayOverride(bool override);                             // slot 82, 0x00546650
    virtual void CollectUserParamNames(ECBase::ECDynArray<ECBase::ECString> *outNames); // slot 83, 0x0054C170
    virtual void ClearEmittersOnNextUpdate();                                           // slot 84, 0x005482C0
    virtual void PresimulateEmitters();                                                 // slot 85, 0x00548320
    virtual void ReloadEmitterParameters();                                             // slot 86, 0x005483B0
    virtual void SetVfxMeshColorOnNodes(const void *color);                             // slot 88, 0x005465F0
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *visitor);     // slot 89, 0x00543E30
    virtual unsigned int GetRenderableNodeCount();                                      // slot 90, 0x0054F940
    virtual int SumNodeBatchPrimitiveCounts();                                          // slot 91, 0x00546210
    virtual int SumNodeBatchVertexCounts();                                             // slot 92, 0x00546280
    virtual void SetRoomIds(int roomId1, int roomId2);                                  // slot 93, 0x0054F670
    virtual void GetRoomIds(int *roomId1, int *roomId2);                                // slot 94, 0x0054F690

    // IRenderable (this at +4)
    virtual bool UpdateTransforms(
        ECBase::ECDynArray<Graphics::IRenderableNode *> **renderableNodesOut);     // slot 0, 0x00548ED0
    virtual ECBase::ECDynArray<Graphics::IRenderableNode *> *GetRenderableNodes(); // slot 1, 0x0054F890
    virtual void GetBounds(float *minOut, float *maxOut,
                           bool toWorld); // slot 5, 0x00549B80
    virtual bool GetWorldBoundingSphere(Math::Vector4f *center,
                                        float *radius);            // slot 7, 0x00545540
    void ComputeBoundsFromMeshNodes(float *minOut, float *maxOut); // 0x00549140

    // IBaseObject (this at +8)
    virtual void SetPlace(const Math::Vector4f *place);                  // slot 4, 0x00543470
    virtual void SetOrientation(const Quaternion *orientation);          // slot 7, 0x005435D0
    virtual void SetFlagBits(unsigned int bits);                         // slot 39, 0x00549640
    virtual void ClearFlagBits(unsigned int bits);                       // slot 40, 0x00549660
    virtual unsigned int GetFlags();                                     // slot 41, 0x0054F850
    virtual void BakeStatic();                                           // slot 63, 0x00545E30
    virtual void GetSnapToPointPosition(float *out, unsigned int index); // slot 72, 0x00547E10
    virtual void ResetRemoteMaterial();                                  // slot 87, 0x00543EB0

    // IMemoryFootprint, through IBaseObject (this at +8)
    virtual void GetMemoryFootprint(int *total, int *other); // slot 1, 0x00548000

    // FacialAnimation::IFaceAnimatable (this at +0x10): Object's table 0x00AF83E4
    virtual FacialAnimation::FacialAnimationBlueprint *GetFaceFXActor();                   // slot 1, 0x00543DC0
    virtual FacialAnimation::FacialAnimationPlayer *GetFacialAnimationPlayer();            // slot 2, 0x0054F840
    virtual bool SetFacialAnimationPlayer(FacialAnimation::FacialAnimationPlayer *player); // slot 3, 0x0054BCC0
    virtual bool MarkDirtyIfShown();                                                       // slot 4, 0x00542980

    // Physics::ISimulatable (this at +0xC): Object's table 0x00AF83FC
    virtual Graphics::IAnimatable *GetAnimatable();                     // slot 1, 0x0054F900 (adjustor{8})
    virtual void SetSimulatableUserData(void *value);                   // slot 2, 0x0054F5F0
    virtual void *GetSimulatableUserData();                             // slot 3, 0x0054F600
    virtual bool AttachToPhysicsScene(Physics::IPhysicsScene *scene);   // slot 4, 0x0054E880
    virtual bool DetachFromPhysicsScene(Physics::IPhysicsScene *scene); // slot 5, 0x00547780
    virtual Physics::ISimulatableNode *FindSimulatableNodeByName(const ECBase::ECString *name); // slot 6, 0x005426C0
    virtual void SetActorObjectId(unsigned int value); // slot 7, 0x0054F750 (actorObjectId: mov [ecx+0x28])
    virtual unsigned int GetActorObjectId();           // slot 8, 0x0055CBD0 (actorObjectId: mov eax,[ecx+0x28])
    virtual void AddGroupsMaskBits(unsigned int bits); // slot 9, 0x005428F0
    virtual unsigned int GetGroupsMask();          // slot 10, 0x004ECF70 (groupsMask; folded with G2DA::GetColumnCount)
    virtual void SetGroupsMask(unsigned int mask); // slot 11, 0x00542920
    virtual unsigned int GetPhysicsDescriptionNames(
        ECBase::ECDynArray<ECBase::ECString> *outNames); // slot 12, 0x0054DB60

    // An export copy record (12 bytes): UpdateBoundsBoxAndExports 0x005476A0
    // copies `size` bytes from source to destination for each one in exportCopies
    // (+0x1E4). ECDynArray<ExportCopy>(count) 0x0054C960 pads with a value built
    // member by member (byte 0 at +0, dword 0 at +4 and +8; +1..+3 not written):
    // a constructor.
    struct ExportCopy
    {
        ExportCopy() : size(0), source(0), destination(0)
        {
        }
        unsigned char size;
        void *source;
        void *destination;
    };

    // Non-virtual members, at their addresses, with the signatures their matched
    // units compile to
    ObjectNode *FindRootNodeByName(const ECBase::ECString *name);   // 0x005426E0
    void AppendEntryNames(std::vector<ECBase::ECString> *outNames); // 0x0054B600
    bool CollectNodes(IObjectNodeFunctor *filter,
                      ECBase::ECDynArray<ObjectNode *> *outNodes); // 0x0054B4A0 (HasPhysicsNodes 0x0054CD90 passes
                                                                   // &physicsNodes)
    void AddCrustNode(ObjectNodeCrust *crustNode);                 // 0x0054EA50
    void AddEmitterNode(ObjectNodeEmitter *node);                  // 0x0054D7F0
    void AddLightNode(ILight *light);                              // 0x0054D7C0
    void AddRenderableNode(Graphics::IRenderableNode *node);       // 0x0054D790 (ret 4: IndexOf, then push_back, on
                                                             // renderableNodes +0x60; CreateStandardEmitter 0x005609E0
                                                             // passes static_cast<IRenderableNode*>(node))
    void ApplyRemoteMaterial(RemoteMaterial *param); // 0x00546350
    void ApplyTintColor(Math::VectorUA4f *tint);     // 0x005452C0
    void ClearAnimationArrays();                     // 0x0054CC40
    void CreateTriggerSubObject(const Vector3f *points, const Vector3f *triangleCorners, unsigned int pointCount,
                                unsigned int cornerCount);        // 0x00545FD0 (ret 0x10; stores a new
                                                                  // TriggerSubObject at +0x248)
    void CreateNodePhysicsActors();                               // 0x0054D730
    Physics::PhysicsObject *DetachPhysicsObject();                // 0x00542770
    void EnsureTransformsUpdated();                               // 0x00542700
    int FindAnimationTreeIndex(const ECBase::ECString *treeName); // 0x00548650
    ExportValue *FindExportValueByTarget(const void *target);     // 0x00547C10
    double GetFrameDelta();                                       // 0x005502D0
    void *GetRemoteMaterialField(int channel, bool *unused);      // 0x00542A50
    bool GetSoundMaterial(int *outMaterial);                      // 0x005429C0
    unsigned char FindTriggerVertexNearSegment(
        const Math::Vector4f *start, const Math::Vector4f *end, int *outVertexIndex,
        Math::Vector4f *outHit); // 0x00543910 (ret 0x10; IntersectTriggerSegment 0x005461AD)
    bool HasAnimationTrees();    // 0x00547910
    bool HasPhysicsNodes();      // 0x0054CD90
    int IntersectTriggerPolygonSegment(
        const Math::Vector4f *start, Math::Vector4f *endInOut, Math::Vector4f *outHit, float unused,
        Math::Vector4f *outNormal);                     // 0x00543AD0 (ret 0x14; reads triggerSubObject +0x248;
                                                        // IntersectTriggerSegment passes fld1/fstp as the fourth)
    void InvalidateDependencies();                      // 0x00548E50
    void RegisterBoneNode(int index, ObjectNode *node); // 0x00546D10
    static void ReleaseContents(Object *object);        // 0x00568270
    void ReleaseDependencies();                         // 0x0054DAC0
    bool PlayNodeOnTree(Animation::ModelAnimationTree *tree, const ECBase::ECString *nodeName, float speed,
                        float startTime);                       // 0x00546DE0 (ret 0x10; PlayAnimationNode 0x005486C0
                                                                // sets ecx = the Object; calls tree slot 12 PlayNode)
    void OnFlagsChanged(unsigned int oldFlags);                 // 0x005489A0 (ret 4; SetFlagBits 0x00549640 jumps
                                                                // to it with ecx = the Object)
    void ClearDependents();                                     // 0x0054DCC0 (non-virtual cleanup called by ~Object)
    void ReleaseNodePhysicsActor(Physics::PhysicsActor *actor); // 0x00547880
    void ReleaseTrackRow(unsigned slot);                        // 0x00546E20
    void AcquireTrackRow(
        Animation::ModelAnimationTree *tree,
        Animation::ModelAnimationTree::Entry *entry); // 0x0054D380 (ret 8; tree slot 26 BindClip(entry,
                                                      // &exportValues, the entry's rows in clipKeyCursors); stores the
                                                      // row index in the ModelAnimationTree::Entry's clipId +0x2C)
    void RemoveDependency(Dependency *dependency);    // 0x0054A280
    void ResetClipKeyCursors(Animation::ModelAnimationTree::Entry *clipEntry);        // 0x00549580
    void SetClothSimulationInTree(bool enable, GraphicsStructures::ObjectNode *node); // 0x005429E0
    void SetCrustFollowedObject(Object *target);                                      // 0x00543D70
    void SetForceUpdate(bool force);                                                  // 0x00542960
    void SetLightState(Renderer::LightStateOwner *lightState);                        // 0x00542AA0
    void SetPhysicsObject(Physics::PhysicsObject *physicsObject);                     // 0x00542720
    void SyncUmbraProxyVisibility();                                                  // 0x00543B40
    void TakeOverFrom(Object *source, bool takePhysics,
                      bool copyMaterials);                  // 0x0054E180
    bool BindCrustEmittersToPhysics(Object *effectObject);  // 0x0054B760
    bool BindEmittersToFollowedActorShapes(Object *object); // 0x00548A70

    // 0x00BF7D78 (the address library's name): the export value taken past the
    // end of exportValues (FindExportValueByTarget 0x00547C10, GetMemoryFootprint
    // 0x00548000, BuildExportValues 0x00549E30)
    static ExportValue s_nullExportValue;
    static ECBase::ECString s_rootBoneName;       // 0x00C31A50 (L"Root"; RegisterBoneNode 0x00546D74)
    static const float s_triggerSegmentTolerance; // 0x00AF80AC (0.5;
                                                  // IntersectTriggerSegment 0x00546108)

    ECBase::ECString modelName; // +0x14 (Object::Object 0x0054F990 copies its
                                // name argument here)
    unsigned int objectId;      // +0x30 (Object::Object 0x0054FA1E stores its second argument, the game
                                // object's id: ModelAnimationTree 0x00814260 fires its events for it,
                                // AnimModelLods::ReleaseModelLod 0x00A67CF0 recycles under it;
                                // CreateCopy 0x0054FE63 passes it to ObjectBlueprint::Instantiate)
    unsigned int actorObjectId; // +0x34 (Object::Object 0x0054FA2A stores its third argument; read
                                // through GetActorObjectId for the physics actors' object id, PhysicsActor
                                // 0x00820470 SetActorObjectId, PhysicsObject 0x00839DA0)
    unsigned int groupsMask;    // +0x38
    bool groupsMaskPending;     // +0x3C
    Multithreading::SynchSafePointer<ObjectBlueprint> blueprint; // +0x40, weak byte +0x44 (~Object 0x0054F230 clears it
                                                                 // through 0x00458420, then Release)
    ECBase::ECDynArray<Multithreading::SynchSafePointer<ObjectBlueprint> > parts; // +0x48
    ObjectNode *rootNode;                                                         // +0x58
    float scale;                                                                  // +0x5C
    ECBase::ECDynArray<Graphics::IRenderableNode *> renderableNodes;              // +0x60
    ECBase::ECDynArray<ILight *> lightNodes;                                      // +0x70
    ECBase::ECDynArray<Graphics::IAnimatableNode *> boneNodes;                    // +0x80 (s_default 0x00C30994)
    ECBase::ECDynArray<Object *> attachedObjects;                                 // +0x90
    ECBase::ECDynArray<ObjectNodeEmitter *> emitters;                             // +0xA0
    ECBase::ECDynArray<ObjectNode *> physicsNodes;                                // +0xB0
    ECBase::ECDynArray<ObjectNode *> snapToPointNodes;                            // +0xC0
    ECBase::ECDynArray<ObjectNode *> usePointNodes;                               // +0xD0
    bool physicsNodesBuilt;                                                       // +0xE0
    bool snapToPointsBuilt;                                                       // +0xE1
    bool usePointsBuilt;                                                          // +0xE2
    int headBaseNodeIndex;                                                        // +0xE4
    ObjectNode *trackedNode;                                                      // +0xE8
    bool placeChanged;                                                            // +0xEC
    bool transformsPending;                                                       // +0xED
    bool forceUpdate;                                                             // +0xEE
    unsigned char flagEF;                                                         // +0xEF
    bool hasEmitterBindRules;                                                     // +0xF0
    Math::Vector4f place;                                                         // +0x100
    Math::Vector4f lastPlace;                                                     // +0x110
    Quaternion orientation;                                                       // +0x120
    Quaternion lastOrientation;                                                   // +0x130
    Math::Vector4f boundsMin;                                                     // +0x140
    Math::Vector4f boundsMax;                                                     // +0x150
    ECBase::ECString textureVariant;                                              // +0x160
    ECBase::ECDynArray<Animation::ModelAnimationTree *> animationTrees;           // +0x17C
    ECBase::ECDynArray<Animation::TrackCursor> clipKeyCursors; // +0x18C (8-byte elements: resize 0x0054C880 in
                                                               // ClearAnimationArrays/TakeOverFrom)
    ECBase::ECDynArray<int> trackRowsInUse;                    // +0x19C (resize 0x005AE960, s_default 0x00C2A8D4)
    ECBase::ECDynArray<Animation::ProceduralController *>
        controllers;                       // +0x1AC (UpdateControllers 0x00547580 calls each one's slot
                                           // 1 Update(double);
                                           // ObjectNodePointLightBlueprint::Instantiate 0x0055FAC0 adds
                                           // a RandomWaveController<float>; BakeStatic 0x00545E30 bakes
                                           // only when it is empty)
    Physics::PhysicsObject *physicsObject; // +0x1BC
    FacialAnimation::FacialAnimationPlayer *facialAnimationPlayer; // +0x1C0
    ECBase::ECDynArray<void *> unk1C4;             // +0x1C4 (~Object tears it down with the 4-byte _Tidy 0x0046C760)
    ECBase::ECDynArray<ExportValue> exportValues;  // +0x1D4
    ECBase::ECDynArray<ExportCopy> exportCopies;   // +0x1E4
    unsigned int completedPhases;                  // +0x1F4 (UpdatePhase 0x00546B90: the phase bits already
                                                   // run; phase 0 clears it)
    ECBase::ECDynArray<Dependency *> dependencies; // +0x1F8
    ECBase::ECDynArray<Animation::BlendNode> blendNodes;              // +0x208
    ECBase::ECDynArray<Animation::ClipContribution> overrideClips;    // +0x218
    ECBase::ECDynArray<Animation::ClipContribution> additiveClips;    // +0x228
    ECBase::ECDynArray<Graphics::IBaseObject *> boundingShapeObjects; // +0x238
    TriggerSubObject *triggerSubObject;                               // +0x248
    void *simulatableUserData;                                        // +0x24C
    Object *boundsBox;                                                // +0x250
    void *unk254;                                     // +0x254 (an object with a virtual destructor; ~Object deletes
                                                      // it; class unknown)
    IRoomLayout *room;                                // +0x258
    Graphics::ISceneInstance *scene;                  // +0x25C
    unsigned int flags;                               // +0x260 (bits read by
                                                      // SyncUmbraProxyVisibility 0x00543B4E ...)
    ECBase::ECDynArray<Dependency *> dependents;      // +0x264
    CrustHookMap *crustMap;                           // +0x274
    bool isCrustEffect;                               // +0x278
    unsigned char hasInstantiatedCrustHooks;          // +0x279
    Multithreading::SynchSafePointer<Morph> morphRef; // +0x27C (SetMorph 0x0054EB20 assigns it through 0x004F4710)
    Math::Vector4f animationScale;                    // +0x290
    bool applyAnimationTrees;                         // +0x2A0
    Animation::AnimationTask *animationTask;          // +0x2A4
    Math::Vector4f boundingSphereCenter;              // +0x2B0
    float boundingSphereRadius;                       // +0x2C0
    Math::VectorUA4f tintColor;                       // +0x2C4
    Math::VectorUA4f variationTint;                   // +0x2D4 (Object::Object 0x0054FD57 builds it
                                                      // with VectorUA4f(1,1,1,1) 0x004D4DD0)
    double animationSpeed;                            // +0x2E8
    int soundMaterial;                                // +0x2F0
    RemoteMaterial *remoteMaterial;                   // +0x2F4
    RemoteMaterial *appliedRemoteMaterial;            // +0x2F8
    bool hasAppliedRemoteMaterial;                    // +0x2FC
    Renderer::UmbraBinding *umbraProxy;               // +0x300
    int roomId1;                                      // +0x304
    int roomId2;                                      // +0x308
    Renderer::LightStateOwner *lightState;            // +0x30C
};

void SetAnimationEnabled(bool enabled); // 0x00542970
} // namespace GraphicsStructures
