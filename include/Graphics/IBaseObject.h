#pragma once

// Graphics::IBaseObject: GraphicsStructures::Object's third base (RTTI: at +8,
// derived from IMemoryFootprint, which shares its vftable pointer). Slots 2-94
// from Object's table for this base (0x00AF8434), named by the address library.
// A slot marked "signature not settled" has a placeholder signature until its
// function is decompiled.
#include "Graphics/IMemoryFootprint.h"

class IRoomLayout;
struct MeshLightmapRecord;
class Quaternion;
struct Vector3;

namespace GUI
{
class HeadPreset;
}
namespace Math
{
class Vector4f;
class VectorUA4f;
} // namespace Math
namespace ECBase
{
class ECString;
template <class T> class ECDynArray;
template <class K> class ECHashParams;
template <class K, class V, class P> class ECHashMap;
} // namespace ECBase
namespace Multithreading
{
template <class T> class SynchSafePointer;
}
namespace FacialAnimation
{
class IFaceAnimatable;
}
namespace Physics
{
class ISimulatable;
}
namespace GraphicsStructures
{
class CrustHookMap;
class ILight;
class IObjectNodeMesh;
class Morph;
class Object;
class ObjectNode;
class ObjectNodeCrust;
} // namespace GraphicsStructures

namespace Graphics
{
class IAnimatable;
class IAnimatableNode;
class IRenderable;
class IRenderableNode;
class ISceneInstance;
class MemoryFootprintTally;

class IBaseObject : public IMemoryFootprint
{
  public:
    virtual ECBase::ECString *slot02() = 0; // slot  2, 0x00403C70 (folded get address 0xC: lea eax,[ecx+0xC])
    virtual const ECBase::ECString *GetModelName() = 0;                // slot  3, 0x00542FC0
    virtual void SetPlace(const Math::Vector4f *place) = 0;            // slot  4, 0x00543470
    virtual void SetPlaceXYZ(const float *xyz) = 0;                    // slot  5, 0x00543590
    virtual void SetPlaceTeleport(const Math::Vector4f *place) = 0;    // slot  6, 0x00547940
    virtual void SetOrientation(const Quaternion *orientation) = 0;    // slot  7, 0x005435D0
    virtual void SetTextureVariant(ECBase::ECString *variantName) = 0; // slot  8, 0x005459E0
    virtual bool GetTexturedMeshNames(wchar_t *out,
                                      unsigned int capacity) = 0; // slot  9, 0x00547AE0
    virtual void SetLightmapOnMeshNodes(wchar_t *textures, const Math::VectorUA4f *offsetScale,
                                        const wchar_t *meshName) = 0;                       // slot 10, 0x00545A90
    virtual void ApplyLightmapRecords(ECBase::ECDynArray<MeshLightmapRecord> *records) = 0; // slot 11, 0x00548860
    virtual void vfunction12(int value) = 0;                                                // slot 12, 0x00545C20
    virtual Math::Vector4f GetPlace() = 0;   // slot 13, 0x0054F8C0 (adjustor{4} to IRenderable slot 3, Object
                                             // 0x0054F6F0; by value)
    virtual Quaternion GetOrientation() = 0; // slot 14, 0x0054F8D0 (adjustor{4} to IRenderable slot 4,
                                             // Object 0x0054F720; by value)
    virtual int slot15() = 0;                // slot 15, 0x0055CBD0 (folded get dword 0x28: mov eax,[ecx+0x28])
    virtual void slot16(int) = 0;            // slot 16, 0x0054F750 (signature not settled)
    virtual bool IsInScene(Graphics::ISceneInstance *scene) = 0; // slot 17, 0x0054F630
    // Slots 18-23: three const/non-const overload pairs, one folded body a pair
    // (the address library names both slots of a pair alike). The bodies return
    // the Object's other bases, null-checked: 0x0054F790 lea eax,[ecx-8]
    // (IAnimatable at +0), 0x0054F770 lea eax,[ecx+4] (ISimulatable at +0xC),
    // 0x0054F780 lea eax,[ecx-4] (IRenderable at +4). Calls through a non-const
    // interface use the odd slot (AnimBase::HasAnimationByName 0x00A5CB50 +0x4C,
    // CCCreature::CreateCoarseSelectionActor 0x006A1730 +0x54); overloads are
    // laid out in reverse declaration order.
    virtual IAnimatable *AsAnimatable() = 0;                                   // slot 19, 0x0054F790
    virtual const IAnimatable *AsAnimatable() const = 0;                       // slot 18, 0x0054F790
    virtual Physics::ISimulatable *AsSimulatable() = 0;                        // slot 21, 0x0054F770
    virtual const Physics::ISimulatable *AsSimulatable() const = 0;            // slot 20, 0x0054F770
    virtual IRenderable *AsRenderable() = 0;                                   // slot 23, 0x0054F780
    virtual const IRenderable *AsRenderable() const = 0;                       // slot 22, 0x0054F780
    virtual FacialAnimation::IFaceAnimatable *AsFaceAnimatable() = 0;          // slot 24, 0x0054F7A0
    virtual GraphicsStructures::IObjectNodeMesh *GetSingleMeshInterface() = 0; // slot 25, 0x00545C90
    virtual unsigned int GetNodesOfKind(int kind,
                                        ECBase::ECDynArray<IRenderableNode *> *outNodes) = 0; // slot 26, 0x0054B6C0
    virtual GraphicsStructures::CrustHookMap *GetCrustMap() = 0; // slot 27, 0x0054F800 (crustMap, Object +0x274)
    virtual IRenderableNode *FindRenderableNodeByName(
        const ECBase::ECString *name) = 0;    // slot 28, 0x00545D90 (ret 4: each renderable node's name
                                              // against ECString::EqualsNoCase 0x004C0A50; the node or 0)
    virtual bool HasNodeOfKind(int kind) = 0; // slot 29, 0x00545D20
    virtual GraphicsStructures::ObjectNodeCrust *FindCrustHookNodeByName(
        int hookId,
        const ECBase::ECString &name) = 0;                                // slot 30, 0x00547D60
    virtual Graphics::IAnimatableNode *FindCrustHookNode(int hookId) = 0; // slot 31, 0x00547D20
    virtual bool slot32() = 0;                                            // slot 32, 0x0054F810 (mov al,[ecx+0x270])
    virtual unsigned char slot33() = 0;                                   // slot 33, 0x0054F820 (Object +0x279)
    virtual bool HasTriggerSubObject() = 0;                               // slot 34, 0x00542950
    virtual void SetKinematic() = 0;                                      // slot 35, 0x005428B0
    virtual void SetDynamic() = 0;                                        // slot 36, 0x005428D0
    virtual void SetRoom(IRoomLayout *newRoom) = 0;                       // slot 37, 0x00548D50
    virtual void SetRoomId(int roomId) = 0;                               // slot 38, 0x00548DD0
    virtual void SetFlagBits(unsigned int bits) = 0;                      // slot 39, 0x00549640
    virtual void ClearFlagBits(unsigned int bits) = 0;                    // slot 40, 0x00549660
    virtual unsigned int GetFlags() = 0;                                  // slot 41, 0x0054F850
    virtual void SetRootNodeScale(const Math::Vector4f *scale) = 0;       // slot 42, 0x00542FE0
    virtual void SetUniformScale(float scale) = 0;                        // slot 43, 0x00545330
    // slot 44, 0x0054F930 (adjustor{4} to the IRenderable slot 0x00543010, ret
    // 0x20; CCPlaceable::OnAnimationEvent 0x0074C360 passes eight corners)
    virtual void GetWorldBoundingBoxCorners(Math::Vector4f *c0, Math::Vector4f *c1, Math::Vector4f *c2,
                                            Math::Vector4f *c3, Math::Vector4f *c4, Math::Vector4f *c5,
                                            Math::Vector4f *c6, Math::Vector4f *c7) = 0;
    virtual ECBase::ECDynArray<GraphicsStructures::ILight *> *slot45() = 0; // slot 45, 0x00439320 (&lightNodes)
    virtual Graphics::IBaseObject *GetBoundsBoxInterface() = 0;             // slot 46, 0x0054F860
    virtual bool GetWorldBoundingSphere(Math::Vector4f *center,
                                        float *radius) = 0; // slot 47, 0x0054F960 (adjustor{4} to the IRenderable slot)
    virtual Graphics::IBaseObject *CreateCopy(ECBase::ECString *name) = 0; // slot 48, 0x0054FE20
    virtual bool SetMorph(const Multithreading::SynchSafePointer<GraphicsStructures::Morph> *morphPointer,
                          bool highLod) = 0; // slot 49, 0x0054EB20
    virtual bool ApplyMorphByName(const ECBase::ECString *morphName,
                                  bool highLod) = 0; // slot 50, 0x0054A2E0
    virtual bool ClearMorph() = 0;                   // slot 51, 0x0054ECA0
    virtual bool AddMorphTargets(const ECBase::ECString *name,
                                 GUI::HeadPreset *preset) = 0;  // slot 52, 0x0054EE40
    virtual int BindEmittersToPhysics(IBaseObject *object) = 0; // slot 53, 0x0054DD80 (ret 4; AttachToObjectNode
                                                                // passes the attached object as IBaseObject, with
                                                                // the null-checked conversion)
    virtual void UnbindEmittersFromPhysics(Graphics::IBaseObject *effectInterface) = 0; // slot 54, 0x0054E0C0
    virtual bool AttachEffectObject(Graphics::IBaseObject *effectObject) = 0;           // slot 55, 0x00543BD0
    virtual void DetachEffectObject(Graphics::IBaseObject *effectObject) = 0;           // slot 56, 0x00543CC0
    virtual void ReleaseDependents() = 0;                                               // slot 57, 0x00549690
    virtual void RebindDependents() = 0;                                                // slot 58, 0x00549740
    virtual bool AttachToObjectNodeByHandle(ECBase::ECString *handle,
                                            const ECBase::ECString *nodeName) = 0; // slot 59, 0x005427B0
    virtual bool AttachToObjectNode(GraphicsStructures::Object *targetObject,
                                    GraphicsStructures::ObjectNode *targetNode, const ECBase::ECString *nodeName,
                                    const Math::VectorUA4f *offsetTranslation,
                                    const Quaternion *offsetRotation) = 0; // slot 60, 0x0054D860 (ret 0x14)
    virtual bool DetachFromObjectNodeByHandle(ECBase::ECString *handle,
                                              const ECBase::ECString *nodeName) = 0; // slot 61, 0x00542810
    virtual bool DetachFromNode(GraphicsStructures::ObjectNode *node) = 0;           // slot 62, 0x0054A1A0
    virtual void BakeStatic() = 0;                                                   // slot 63, 0x00545E30
    virtual void TriggerEmitterBurst(const wchar_t *name) = 0;                       // slot 64, 0x00549800
    // MSVC places overloaded virtuals in reverse declaration order: the handle
    // form (slot 66) is declared first.
    virtual bool AttachEmitterTargetToObjectNode(
        const ECBase::ECString *emitterNodeName, ECBase::ECString *targetHandle,
        const ECBase::ECString *targetNodeName) = 0; // slot 66, 0x00542860 (ret 0xC; the object by
                                                     // handle through GraphicsStructuresManager slot 20;
                                                     // parameter 3 INFERRED)
    virtual bool AttachEmitterTargetToObjectNode(
        const ECBase::ECString *emitterNodeName, GraphicsStructures::Object *targetObject,
        GraphicsStructures::ObjectNode *targetNode) = 0;             // slot 65, 0x00543660 (ret 0xC)
    virtual void SetTintColor(const Vector3 *src) = 0;               // slot 67, 0x00546920
    virtual void SetTintAlpha(const float *alpha) = 0;               // slot 68, 0x00546970
    virtual void SetVariationTint(const Math::VectorUA4f *tint) = 0; // slot 69, 0x00546700
    virtual void slot70(float *) = 0;                                // slot 70, 0x00455850 (signature not settled)
    virtual unsigned GetSnapToPointCount() = 0;                      // slot 71, 0x0054BAC0
    virtual void GetSnapToPointPosition(float *out, unsigned int index) = 0;         // slot 72, 0x00547E10
    virtual void GetSnapToPointRotation(float *out, unsigned int index) = 0;         // slot 73, 0x00547EF0
    virtual unsigned int GetUsePointCount() = 0;                                     // slot 74, 0x0054BBC0
    virtual GraphicsStructures::ObjectNode *GetUsePointNode(unsigned int index) = 0; // slot 75, 0x00547FA0
    virtual void SetTransformsDirty(bool dirty) = 0;                                 // slot 76, 0x0054F8A0
    virtual void SetClothSimulationEnabled(bool enabled) = 0;                        // slot 77, 0x00543E10
    virtual void SetUserParametersOnNodes(
        ECBase::ECHashMap<ECBase::ECString, Math::VectorUA4f, ECBase::ECHashParams<ECBase::ECString> >
            *parameters) = 0;                                                               // slot 78, 0x005462F0
    virtual void OnObjectAttached(Graphics::IBaseObject *childInterface) = 0;               // slot 79, 0x00549970
    virtual void RemoveRemoteMaterial(Graphics::IBaseObject *material) = 0;                 // slot 80, 0x00546490
    virtual bool HasRemoteMaterial() = 0;                                                   // slot 81, 0x0054F880
    virtual void SetEnvModelCutAwayOverride(bool override) = 0;                             // slot 82, 0x00546650
    virtual void CollectUserParamNames(ECBase::ECDynArray<ECBase::ECString> *outNames) = 0; // slot 83, 0x0054C170
    virtual void ClearEmittersOnNextUpdate() = 0;                                           // slot 84, 0x005482C0
    virtual void PresimulateEmitters() = 0;                                                 // slot 85, 0x00548320
    virtual void ReloadEmitterParameters() = 0;                                             // slot 86, 0x005483B0
    virtual void ResetRemoteMaterial() = 0;                                                 // slot 87, 0x00543EB0
    virtual void SetVfxMeshColorOnNodes(const void *color) = 0;                             // slot 88, 0x005465F0
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *visitor) = 0;     // slot 89, 0x00543E30
    virtual unsigned int GetRenderableNodeCount() = 0;                                      // slot 90, 0x0054F940
    virtual int SumNodeBatchPrimitiveCounts() = 0;                                          // slot 91, 0x00546210
    virtual int SumNodeBatchVertexCounts() = 0;                                             // slot 92, 0x00546280
    virtual void SetRoomIds(int roomId1, int roomId2) = 0;                                  // slot 93, 0x0054F670
    virtual void GetRoomIds(int *roomId1, int *roomId2) = 0;                                // slot 94, 0x0054F690
};
} // namespace Graphics
