#pragma once
// Graphics::IBaseObject: GraphicsStructures::Object's third base (RTTI: at +8, derived from IMemoryFootprint, which
// shares its vftable pointer). Slots 2-94 from Object's table for this base (0x00AF8434), named by the address
// library. A slot marked "signature not settled" has a placeholder signature until its function is decompiled.
#include "Graphics/IMemoryFootprint.h"

namespace Math { class Vector4f; }
class Quaternion;

namespace Graphics {
class IBaseObject : public IMemoryFootprint {
public:
    virtual void slot02();                                                 // slot  2, 0x00403C70 (signature not settled)
    virtual void GetModelName();                                           // slot  3, 0x00542FC0 (signature not settled)
    virtual void SetPlace(const Math::Vector4f* place);                    // slot  4, 0x00543470
    virtual void SetPlaceXYZ();                                            // slot  5, 0x00543590 (signature not settled)
    virtual void SetPlaceTeleport();                                       // slot  6, 0x00547940 (signature not settled)
    virtual void SetOrientation(const Quaternion* orientation);            // slot  7, 0x005435D0
    virtual void SetTextureVariant();                                      // slot  8, 0x005459E0 (signature not settled)
    virtual void GetTexturedMeshNames();                                   // slot  9, 0x00547AE0 (signature not settled)
    virtual void SetLightmapOnMeshNodes();                                 // slot 10, 0x00545A90 (signature not settled)
    virtual void ApplyLightmapRecords();                                   // slot 11, 0x00548860 (signature not settled)
    virtual void vfunction12();                                            // slot 12, 0x00545C20 (signature not settled)
    virtual void GetPlace();                                               // slot 13, 0x0054F8C0 (adjustor{4} to the IRenderable slot; signature not settled)
    virtual void GetOrientation();                                         // slot 14, 0x0054F8D0 (adjustor{4} to the IRenderable slot; signature not settled)
    virtual void slot15();                                                 // slot 15, 0x0055CBD0 (signature not settled)
    virtual void slot16();                                                 // slot 16, 0x0054F750 (signature not settled)
    virtual void IsInScene();                                              // slot 17, 0x0054F630 (signature not settled)
    virtual void AsAnimatable();                                           // slot 18, 0x0054F790 (signature not settled)
    virtual void slot19();                                                 // slot 19, 0x0054F790 (signature not settled)
    virtual void AsSimulatable();                                          // slot 20, 0x0054F770 (signature not settled)
    virtual void slot21();                                                 // slot 21, 0x0054F770 (signature not settled)
    virtual void AsRenderable();                                           // slot 22, 0x0054F780 (signature not settled)
    virtual void slot23();                                                 // slot 23, 0x0054F780 (signature not settled)
    virtual void AsFaceAnimatable();                                       // slot 24, 0x0054F7A0 (signature not settled)
    virtual void GetSingleMeshInterface();                                 // slot 25, 0x00545C90 (signature not settled)
    virtual void GetNodesOfKind();                                         // slot 26, 0x0054B6C0 (signature not settled)
    virtual void GetCrustMap();                                            // slot 27, 0x0054F800 (signature not settled)
    virtual void FindRenderableNodeByName();                               // slot 28, 0x00545D90 (signature not settled)
    virtual void HasNodeOfKind();                                          // slot 29, 0x00545D20 (signature not settled)
    virtual void FindCrustHookNodeByName();                                // slot 30, 0x00547D60 (signature not settled)
    virtual void FindCrustHookNode();                                      // slot 31, 0x00547D20 (signature not settled)
    virtual void slot32();                                                 // slot 32, 0x0054F810 (signature not settled)
    virtual void slot33();                                                 // slot 33, 0x0054F820 (signature not settled)
    virtual void HasTriggerSubObject();                                    // slot 34, 0x00542950 (signature not settled)
    virtual void SetKinematic();                                           // slot 35, 0x005428B0 (signature not settled)
    virtual void SetDynamic();                                             // slot 36, 0x005428D0 (signature not settled)
    virtual void SetRoom();                                                // slot 37, 0x00548D50 (signature not settled)
    virtual void SetRoomId();                                              // slot 38, 0x00548DD0 (signature not settled)
    virtual void SetFlagBits(unsigned int bits);                           // slot 39, 0x00549640
    virtual void ClearFlagBits(unsigned int bits);                         // slot 40, 0x00549660
    virtual unsigned int GetFlags();                                       // slot 41, 0x0054F850
    virtual void SetRootNodeScale();                                       // slot 42, 0x00542FE0 (signature not settled)
    virtual void SetUniformScale();                                        // slot 43, 0x00545330 (signature not settled)
    virtual void GetWorldBoundingBoxCorners();                             // slot 44, 0x0054F930 (adjustor{4} to the IRenderable slot; signature not settled)
    virtual void slot45();                                                 // slot 45, 0x00439320 (signature not settled)
    virtual void GetBoundsBoxInterface();                                  // slot 46, 0x0054F860 (signature not settled)
    virtual bool GetWorldBoundingSphere(Math::Vector4f* center, float* radius); // slot 47, 0x0054F960 (adjustor{4} to the IRenderable slot)
    virtual void CreateCopy();                                             // slot 48, 0x0054FE20 (signature not settled)
    virtual void SetMorph();                                               // slot 49, 0x0054EB20 (signature not settled)
    virtual void ApplyMorphByName();                                       // slot 50, 0x0054A2E0 (signature not settled)
    virtual void ClearMorph();                                             // slot 51, 0x0054ECA0 (signature not settled)
    virtual void AddMorphTargets();                                        // slot 52, 0x0054EE40 (signature not settled)
    virtual void BindEmittersToPhysics();                                  // slot 53, 0x0054DD80 (signature not settled)
    virtual void UnbindEmittersFromPhysics();                              // slot 54, 0x0054E0C0 (signature not settled)
    virtual void AttachEffectObject();                                     // slot 55, 0x00543BD0 (signature not settled)
    virtual void DetachEffectObject();                                     // slot 56, 0x00543CC0 (signature not settled)
    virtual void ReleaseDependents();                                      // slot 57, 0x00549690 (signature not settled)
    virtual void RebindDependents();                                       // slot 58, 0x00549740 (signature not settled)
    virtual void AttachToObjectNodeByHandle();                             // slot 59, 0x005427B0 (signature not settled)
    virtual void AttachToObjectNode();                                     // slot 60, 0x0054D860 (signature not settled)
    virtual void DetachFromObjectNodeByHandle();                           // slot 61, 0x00542810 (signature not settled)
    virtual void DetachFromNode();                                         // slot 62, 0x0054A1A0 (signature not settled)
    virtual void BakeStatic();                                             // slot 63, 0x00545E30
    virtual void TriggerEmitterBurst();                                    // slot 64, 0x00549800 (signature not settled)
    virtual void AttachEmitterTargetToObjectNode();                        // slot 65, 0x00543660 (signature not settled)
    virtual void slot66();                                                 // slot 66, 0x00542860 (signature not settled)
    virtual void SetTintColor();                                           // slot 67, 0x00546920 (signature not settled)
    virtual void SetTintAlpha();                                           // slot 68, 0x00546970 (signature not settled)
    virtual void SetVariationTint();                                       // slot 69, 0x00546700 (signature not settled)
    virtual void slot70();                                                 // slot 70, 0x00455850 (signature not settled)
    virtual void GetSnapToPointCount();                                    // slot 71, 0x0054BAC0 (signature not settled)
    virtual void GetSnapToPointPosition(float* out, unsigned int index);   // slot 72, 0x00547E10
    virtual void GetSnapToPointRotation();                                 // slot 73, 0x00547EF0 (signature not settled)
    virtual void GetUsePointCount();                                       // slot 74, 0x0054BBC0 (signature not settled)
    virtual void GetUsePointNode();                                        // slot 75, 0x00547FA0 (signature not settled)
    virtual void SetTransformsDirty();                                     // slot 76, 0x0054F8A0 (signature not settled)
    virtual void SetClothSimulationEnabled();                              // slot 77, 0x00543E10 (signature not settled)
    virtual void SetUserParametersOnNodes();                               // slot 78, 0x005462F0 (signature not settled)
    virtual void OnObjectAttached();                                       // slot 79, 0x00549970 (signature not settled)
    virtual void RemoveRemoteMaterial();                                   // slot 80, 0x00546490 (signature not settled)
    virtual void HasRemoteMaterial();                                      // slot 81, 0x0054F880 (signature not settled)
    virtual void SetEnvModelCutAwayOverride();                             // slot 82, 0x00546650 (signature not settled)
    virtual void CollectUserParamNames();                                  // slot 83, 0x0054C170 (signature not settled)
    virtual void ClearEmittersOnNextUpdate();                              // slot 84, 0x005482C0 (signature not settled)
    virtual void PresimulateEmitters();                                    // slot 85, 0x00548320 (signature not settled)
    virtual void ReloadEmitterParameters();                                // slot 86, 0x005483B0 (signature not settled)
    virtual void ResetRemoteMaterial();                                    // slot 87, 0x00543EB0
    virtual void SetVfxMeshColorOnNodes();                                 // slot 88, 0x005465F0 (signature not settled)
    virtual void CollectResourceFootprint();                               // slot 89, 0x00543E30 (signature not settled)
    virtual void GetRenderableNodeCount();                                 // slot 90, 0x0054F940 (signature not settled)
    virtual void SumNodeBatchPrimitiveCounts();                            // slot 91, 0x00546210 (signature not settled)
    virtual void SumNodeBatchVertexCounts();                               // slot 92, 0x00546280 (signature not settled)
    virtual void SetRoomIds();                                             // slot 93, 0x0054F670 (signature not settled)
    virtual void GetRoomIds();                                             // slot 94, 0x0054F690 (signature not settled)
};
}
