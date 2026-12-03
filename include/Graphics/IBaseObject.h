#pragma once
// Graphics::IBaseObject: GraphicsStructures::Object's third base (RTTI: at +8,
// derived from IMemoryFootprint, which shares its vftable pointer). Slots 2-94
// from Object's table for this base (0x00AF8434), named by the address library.
// A slot marked "signature not settled" has a placeholder signature until its
// function is decompiled.
#include "Graphics/IMemoryFootprint.h"

namespace Math
{
class Vector4f;
class VectorUA4f;
} // namespace Math
class Quaternion;
namespace ECBase
{
class ECString;
template <class T> class ECDynArray;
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
class Morph;
class Object;
class ObjectNode;
class ObjectNodeCrust;
struct LightmapRecord;
} // namespace GraphicsStructures

namespace Graphics
{
class IAnimatable;
class IRenderable;
class IRenderableNode;
class IBaseObject : public IMemoryFootprint
{
  public:
    virtual void *slot02();                             // slot  2, 0x00403C70 (folded get address 0xC: lea eax,[ecx+0xC])
    virtual const void *GetModelName();                 // slot  3, 0x00542FC0
    virtual void SetPlace(const Math::Vector4f *place); // slot  4, 0x00543470
    virtual void SetPlaceXYZ(const float *xyz);         // slot  5, 0x00543590
    virtual void SetPlaceTeleport(const Math::Vector4f *place);    // slot  6, 0x00547940
    virtual void SetOrientation(const Quaternion *orientation);    // slot  7, 0x005435D0
    virtual void SetTextureVariant(ECBase::ECString *variantName); // slot  8, 0x005459E0
    virtual bool GetTexturedMeshNames(wchar_t *out,
                                      unsigned int capacity); // slot  9, 0x00547AE0
    virtual void SetLightmapOnMeshNodes(void *textures, const Math::VectorUA4f *offsetScale,
                                        const wchar_t *meshName); // slot 10, 0x00545A90
    virtual void ApplyLightmapRecords(
        ECBase::ECDynArray<GraphicsStructures::LightmapRecord> *records); // slot 11, 0x00548860
    virtual void vfunction12(int value);                                  // slot 12, 0x00545C20
    virtual Math::Vector4f GetPlace();   // slot 13, 0x0054F8C0 (adjustor{4} to IRenderable slot 3, Object
                                         // 0x0054F6F0; by value)
    virtual Quaternion GetOrientation(); // slot 14, 0x0054F8D0 (adjustor{4} to IRenderable slot 4,
                                         // Object 0x0054F720; by value)
    virtual int slot15();                // slot 15, 0x0055CBD0 (folded get dword 0x28: mov eax,[ecx+0x28])
    virtual void slot16(int);               // slot 16, 0x0054F750 (signature not settled)
    virtual bool IsInScene(void *scene); // slot 17, 0x0054F630
    // Slots 18-23: three const/non-const overload pairs, one folded body a pair
    // (the address library names both slots of a pair alike). The bodies return
    // the Object's other bases, null-checked: 0x0054F790 lea eax,[ecx-8]
    // (IAnimatable at +0), 0x0054F770 lea eax,[ecx+4] (ISimulatable at +0xC),
    // 0x0054F780 lea eax,[ecx-4] (IRenderable at +4). Calls through a non-const
    // interface use the odd slot (AnimBase::HasAnimationByName 0x00A5CB50 +0x4C,
    // CCCreature::CreateCoarseSelectionActor 0x006A1730 +0x54); overloads are
    // laid out in reverse declaration order.
    virtual IAnimatable *AsAnimatable();                          // slot 19, 0x0054F790
    virtual const IAnimatable *AsAnimatable() const;              // slot 18, 0x0054F790
    virtual Physics::ISimulatable *AsSimulatable();               // slot 21, 0x0054F770
    virtual const Physics::ISimulatable *AsSimulatable() const;   // slot 20, 0x0054F770
    virtual IRenderable *AsRenderable();                          // slot 23, 0x0054F780
    virtual const IRenderable *AsRenderable() const;              // slot 22, 0x0054F780
    virtual FacialAnimation::IFaceAnimatable *AsFaceAnimatable(); // slot 24, 0x0054F7A0
    virtual void *GetSingleMeshInterface();                       // slot 25, 0x00545C90
    virtual unsigned int GetNodesOfKind(int kind,
                                        ECBase::ECDynArray<IRenderableNode *> *outNodes); // slot 26, 0x0054B6C0
    virtual GraphicsStructures::CrustHookMap *GetCrustMap(); // slot 27, 0x0054F800 (crustMap, Object +0x274)
    virtual IRenderableNode *FindRenderableNodeByName(
        const ECBase::ECString *name);    // slot 28, 0x00545D90 (ret 4: each renderable node's name
                                          // against ECString::EqualsNoCase 0x004C0A50; the node or 0)
    virtual bool HasNodeOfKind(int kind); // slot 29, 0x00545D20
    virtual GraphicsStructures::ObjectNodeCrust *FindCrustHookNodeByName(
        int hookId,
        const ECBase::ECString &name);                // slot 30, 0x00547D60
    virtual void *FindCrustHookNode(int hookId);      // slot 31, 0x00547D20
    virtual bool slot32();                            // slot 32, 0x0054F810 (mov al,[ecx+0x270])
    virtual unsigned char slot33();                   // slot 33, 0x0054F820 (flag279 of Object)
    virtual bool HasTriggerSubObject();               // slot 34, 0x00542950
    virtual void SetKinematic();                      // slot 35, 0x005428B0
    virtual void SetDynamic();                        // slot 36, 0x005428D0
    virtual void SetRoom(void *newRoom);              // slot 37, 0x00548D50
    virtual void SetRoomId(int roomId);               // slot 38, 0x00548DD0
    virtual void SetFlagBits(unsigned int bits);      // slot 39, 0x00549640
    virtual void ClearFlagBits(unsigned int bits);    // slot 40, 0x00549660
    virtual unsigned int GetFlags();                  // slot 41, 0x0054F850
    virtual void SetRootNodeScale(const void *scale); // slot 42, 0x00542FE0
    virtual void SetUniformScale(float scale);        // slot 43, 0x00545330
    // slot 44, 0x0054F930 (adjustor{4} to the IRenderable slot 0x00543010, ret
    // 0x20; CCPlaceable::OnAnimationEvent 0x0074C360 passes eight corners)
    virtual void GetWorldBoundingBoxCorners(Math::Vector4f *c0, Math::Vector4f *c1, Math::Vector4f *c2,
                                            Math::Vector4f *c3, Math::Vector4f *c4, Math::Vector4f *c5,
                                            Math::Vector4f *c6, Math::Vector4f *c7);
    virtual void slot45();                 // slot 45, 0x00439320 (signature not settled)
    virtual void *GetBoundsBoxInterface(); // slot 46, 0x0054F860
    virtual bool GetWorldBoundingSphere(Math::Vector4f *center,
                                        float *radius); // slot 47, 0x0054F960 (adjustor{4} to the IRenderable slot)
    virtual void *CreateCopy(void *arg);                // slot 48, 0x0054FE20
    virtual bool SetMorph(const Multithreading::SynchSafePointer<GraphicsStructures::Morph> *morphPointer,
                          bool highLod); // slot 49, 0x0054EB20
    virtual bool ApplyMorphByName(const void *morphName,
                                  bool highLod); // slot 50, 0x0054A2E0
    virtual bool ClearMorph();                   // slot 51, 0x0054ECA0
    virtual bool AddMorphTargets(const ECBase::ECString *name,
                                 void *preset);                    // slot 52, 0x0054EE40
    virtual int BindEmittersToPhysics(IBaseObject *object);        // slot 53, 0x0054DD80 (ret 4; AttachToObjectNode
                                                                   // passes the attached object as IBaseObject, with
                                                                   // the null-checked conversion)
    virtual void UnbindEmittersFromPhysics(void *effectInterface); // slot 54, 0x0054E0C0
    virtual bool AttachEffectObject(void *effectObject);           // slot 55, 0x00543BD0
    virtual void DetachEffectObject(void *effectObject);           // slot 56, 0x00543CC0
    virtual void ReleaseDependents();                              // slot 57, 0x00549690
    virtual void RebindDependents();                               // slot 58, 0x00549740
    virtual bool AttachToObjectNodeByHandle(unsigned int handle,
                                            const ECBase::ECString *nodeName); // slot 59, 0x005427B0
    virtual bool AttachToObjectNode(GraphicsStructures::Object *targetObject,
                                    GraphicsStructures::ObjectNode *targetNode, const ECBase::ECString *nodeName,
                                    const Math::VectorUA4f *offsetTranslation,
                                    const Math::VectorUA4f *offsetRotation); // slot 60, 0x0054D860 (ret 0x14)
    virtual bool DetachFromObjectNodeByHandle(unsigned int handle,
                                              const void *nodeName);   // slot 61, 0x00542810
    virtual bool DetachFromNode(GraphicsStructures::ObjectNode *node); // slot 62, 0x0054A1A0
    virtual void BakeStatic();                                         // slot 63, 0x00545E30
    virtual void TriggerEmitterBurst(const wchar_t *name);             // slot 64, 0x00549800
    // MSVC places overloaded virtuals in reverse declaration order: the handle
    // form (slot 66) is declared first.
    virtual bool AttachEmitterTargetToObjectNode(
        const ECBase::ECString *emitterNodeName, unsigned int targetHandle,
        const ECBase::ECString *targetNodeName); // slot 66, 0x00542860 (ret 0xC; the object by
                                                 // handle through GraphicsStructuresManager slot 20;
                                                 // parameter 3 INFERRED)
    virtual bool AttachEmitterTargetToObjectNode(
        const ECBase::ECString *emitterNodeName, GraphicsStructures::Object *targetObject,
        GraphicsStructures::ObjectNode *targetNode);                     // slot 65, 0x00543660 (ret 0xC)
    virtual void SetTintColor(void *src);                                // slot 67, 0x00546920
    virtual void SetTintAlpha(const float *alpha);                       // slot 68, 0x00546970
    virtual void SetVariationTint(const void *tint);                     // slot 69, 0x00546700
    virtual void slot70(int);                                               // slot 70, 0x00455850 (signature not settled)
    virtual unsigned GetSnapToPointCount();                              // slot 71, 0x0054BAC0
    virtual void GetSnapToPointPosition(float *out, unsigned int index); // slot 72, 0x00547E10
    virtual void GetSnapToPointRotation(float *out, unsigned int index); // slot 73, 0x00547EF0
    virtual unsigned int GetUsePointCount();                             // slot 74, 0x0054BBC0
    virtual GraphicsStructures::ObjectNode *GetUsePointNode(unsigned int index);        // slot 75, 0x00547FA0
    virtual void SetTransformsDirty(bool dirty);                                        // slot 76, 0x0054F8A0
    virtual void SetClothSimulationEnabled(bool enabled);                               // slot 77, 0x00543E10
    virtual void SetUserParametersOnNodes(void *parameters);                            // slot 78, 0x005462F0
    virtual void OnObjectAttached(Graphics::IBaseObject *childInterface);               // slot 79, 0x00549970
    virtual void RemoveRemoteMaterial(void *material);                                  // slot 80, 0x00546490
    virtual bool HasRemoteMaterial();                                                   // slot 81, 0x0054F880
    virtual void SetEnvModelCutAwayOverride(bool override);                             // slot 82, 0x00546650
    virtual void CollectUserParamNames(ECBase::ECDynArray<ECBase::ECString> *outNames); // slot 83, 0x0054C170
    virtual void ClearEmittersOnNextUpdate();                                           // slot 84, 0x005482C0
    virtual void PresimulateEmitters();                                                 // slot 85, 0x00548320
    virtual void ReloadEmitterParameters();                                             // slot 86, 0x005483B0
    virtual void ResetRemoteMaterial();                                                 // slot 87, 0x00543EB0
    virtual void SetVfxMeshColorOnNodes(void *color);                                   // slot 88, 0x005465F0
    virtual void CollectResourceFootprint(void *visitor);                               // slot 89, 0x00543E30
    virtual unsigned int GetRenderableNodeCount();                                      // slot 90, 0x0054F940
    virtual int SumNodeBatchPrimitiveCounts();                                          // slot 91, 0x00546210
    virtual int SumNodeBatchVertexCounts();                                             // slot 92, 0x00546280
    virtual void SetRoomIds(int roomId1, int roomId2);                                  // slot 93, 0x0054F670
    virtual void GetRoomIds(int *roomId1, int *roomId2);                                // slot 94, 0x0054F690
};
} // namespace Graphics
