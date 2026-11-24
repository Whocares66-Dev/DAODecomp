# Cluster CO: the ObjectNode cluster (2026-11-24)

Worktree off master 3c374e431. Measured against a fresh check of master's own tree over the 177 units that reach
ObjectNode.h, the seven node headers, IFaceAnimatableNode.h, Object.h, IAnimatable.h, IBaseObject.h,
PhysicsObject.h or src/Rendering/ObjectInterfaces.h (base: 307 of 325 functions MATCH, every unit compiling).

## Done (each step measured over that reach: none worse)

1. BuildPrimitiveBlueprint 0x00557590 is stable. Its vertex loop writes `vertices[i].x/.y/.z/.w` (Vertex's
   members) instead of float indices. The old form matched or not with ECString.h's declaration count (one
   `mov edi,[esp+0x18]` / `mov edx,[esp+0x68]` pair swapped); the new one matches with ECString.h as on master and
   with ToIdentifier, ReadFrom or both removed.
2. FacialAnimation/IFaceAnimatableNode.h from the exe:
   - GetOrCreateVector4ArrayParameter(const ECString&) returns the material's ECDynArray<Math::Float4>* (0x0055F080,
     ret 4), through the interface's `Vector4Array` typedef (so units that rename `Math` around a node header still
     resolve it);
   - SetVector4ArrayParameter(void* name, void* values) (0x0055DCB0, ret 8; the name's type follows
     MaterialObjectInstance, whose parameters are not settled);
   - the destructor is inline: ObjectNode's destructor 0x0055EF20 matches only with the inline body (out of line it
     scores 94). 0x0055DD40 is its out-of-line copy, emitted where needed, so IFaceAnimatableNode.cpp no longer
     defines it (set aside, like Vector4f::operator= 0x00461FA0).
   - ObjectNode.h's private IFaceAnimatableNode copy is gone, ObjectNodeBone.h's too; the light/crust/bone headers'
     overrides take the real signatures; the renames that only kept the old copy apart are dropped (ObjectNodeCloth
     x2, PointLight and Bone Instantiate; LightProbe Instantiate imports the real interface into its layout
     namespace); ObjectNodeMesh's and LightState's private overrides are fixed. The ObjectNodeCloth constructor's two
     arrays are ECDynArray (its count constructor 0x00564E30 was renamed upstream during the run): 4 -> MATCH.
3. Object's tables in the headers:
   - Graphics/IAnimatable.h: slots 1-40 named and declared with the matched units' signatures (its own table
     0x00AF80C4 is all pure). Slots 26 and 31 (folded stubs) keep placeholders, and AddAnimationTree's parameter
     (a SynchSafePointer<AnimationTree> by value, ret 8) is `void*`: a forward-declared SynchSafePointer template
     collides with Object::Object's private non-template copy.
   - Graphics/IBaseObject.h: its unsettled placeholders take the units' signatures (engine arrays as ECDynArray).
     The folded twin slots 18-23 and the slot 65/66 overload pair stay placeholders (MSVC orders overloaded
     virtuals in reverse, so that pair needs a test before naming).
   - GraphicsStructures/Object.h: all of them, Object's own primary slots 41-63 (GetScene returns ISceneInstance*,
     slot 56 is GetScale, folded with Stub::GetFloat_0x5C), modelName at +0x14, and 34 non-virtual members by address.
   - src/Rendering/ObjectInterfaces.h's 80 `#define slotNN Name` macros are gone; ~Object 0x0054F230 and
     Object::Object 0x0054F990 take the header's IAnimatable overrides in their private copies (both still MATCH, 6/6);
     SetUniformScale drops 40 stale placeholder overrides.

## Not done: removing ObjectNode.h's private Object view

With the view replaced by `#include "GraphicsStructures/Object.h"`, 42 of ObjectNode.h's 109 including units stop
compiling. Each needs its own rewrite (class-phase work), not a header change. By cause (first error each):

## other (syntax/templates) (14)
- 0x005429E0_GraphicsStructures_Object_SetClothSimulationInTree.cpp
- 0x00543E30_GraphicsStructures_Object_CollectResourceFootprint.cpp
- 0x005469C0_GraphicsStructures_Object_FindMaterialInstanceByNodeName.cpp
- 0x00547E10_GraphicsStructures_Object_GetSnapToPointPosition.cpp
- 0x00548ED0_GraphicsStructures_Object_UpdateTransforms.cpp
- 0x0054BAC0_GraphicsStructures_Object_GetSnapToPointCount.cpp
- 0x0054BBC0_GraphicsStructures_Object_GetUsePointCount.cpp
- 0x0054D7F0_GraphicsStructures_Object_AddEmitterNode.cpp
- 0x0054DB60_GraphicsStructures_Object_GetPhysicsDescriptionNames.cpp
- 0x0054EE40_GraphicsStructures_Object_AddMorphTargets.cpp
- 0x00556250_GraphicsStructures_SetNodeTreeMaterial.cpp
- 0x005609E0_GraphicsStructures_ObjectNodeEmitterBlueprint_CreateStandardEmitter.cpp
- 0x00560E10_GraphicsStructures_ObjectNodeEmitterBlueprint_CreatePhysicsEmitter.cpp
- 0x005B36C0_GraphicsStructures_ObjectNodeClothBlueprint_Instantiate.cpp
## code written against the view or a private Object layout (12)
- 0x00542FE0_GraphicsStructures_Object_SetRootNodeScale.cpp
- 0x00543410_GraphicsStructures_Object_ResetHeadBaseNodeToRest.cpp
- 0x00545540_GraphicsStructures_Object_GetWorldBoundingSphere.cpp
- 0x00545830_GraphicsStructures_Object_ShowBoundsBox.cpp
- 0x00545E30_GraphicsStructures_Object_BakeStatic.cpp
- 0x005476A0_GraphicsStructures_Object_UpdateBoundsBoxAndExports.cpp
- 0x00552260_GraphicsStructures_ObjectNodeEmitterSprite_BakeWorldPlacement.cpp
- 0x005637B0_GraphicsStructures_ObjectNodeCloth_UpdateWorldTransform.cpp
- 0x00568270_GraphicsStructures_Object_ReleaseContents.cpp
- 0x005B2720_GraphicsStructures_ObjectNodeTerrain_ObjectNodeTerrain.cpp
- 0x005B34B0_GraphicsStructures_ObjectNodeEmitterGroupBlueprint_Instantiate.cpp
- ObjectNode.cpp
## private SynchSafePointer/SafePointer/ResourceHandle copy (6)
- 0x0054EB20_GraphicsStructures_Object_SetMorph.cpp
- 0x0054ECA0_GraphicsStructures_Object_ClearMorph.cpp
- 0x0054F230_GraphicsStructures_Object_Object.cpp
- 0x0055B280_GraphicsStructures_ObjectNodeMesh_ObjectNodeMesh.cpp
- 0x00564810_GraphicsStructures_ObjectNodeCloth_ObjectNodeCloth.cpp
- 0x00564EB0_GraphicsStructures_ObjectNodeCloth_ObjectNodeCloth.cpp
## private or renamed IBaseObject copy (4)
- 0x00A676F0_AnimBaseWield_SetWeaponTrailsEnabled.cpp
- 0x005427B0_GraphicsStructures_Object_AttachToObjectNodeByHandle.cpp
- 0x0054A1A0_GraphicsStructures_Object_DetachFromNode.cpp
- 0x00466F40_Renderer_EclipseUmbraScene_ApplyCutoffToNode.cpp
## private Quaternion copy collides with Quaternion.h (3)
- 0x00542720_GraphicsStructures_Object_SetPhysicsObject.cpp
- 0x00542770_GraphicsStructures_Object_DetachPhysicsObject.cpp
- 0x0054D730_GraphicsStructures_Object_CreateNodePhysicsActors.cpp
## private Vec4 (SpriteParticle) layout (3)
- 0x00551370_GraphicsStructures_ObjectNodeEmitterSprite_ObjectNodeEmitterSprite.cpp
- 0x00552340_GraphicsStructures_ObjectNodeEmitterSprite_ObjectNodeEmitterSprite.cpp
- 0x00584FC0_GraphicsStructures_ObjectNodeEmitterSpriteLinked_UpdateParticles.cpp

The seven node-copy headers (ObjectNodeLight/PointLight/AmbientLight/LightProbe/Crust/Bone, NodeAttachDependency)
can only include ObjectNode.h once its Object is the real one: their units read the owner through private layouts
(e.g. ObjectNodeLight.h's `NodeOwner` with the variation tint at +0x2D4, the real Object's `variationTint`), and
ObjectNodeLight.h's fake one-parameter std::vector is its `children`, the real ObjectNode's ECDynArray at +0x10.
So they go with the view removal. GraphicsStructures::Object's original source file (step 5) waits on the same.

### First error per unit

0x00A676F0_AnimBaseWield_SetWeaponTrailsEnabled.cpp | error C2027: use of undefined type 'Graphics::IBaseObject'
0x00542720_GraphicsStructures_Object_SetPhysicsObject.cpp | error C2011: 'Quaternion' : 'class' type redefinition
0x00542770_GraphicsStructures_Object_DetachPhysicsObject.cpp | error C2011: 'Quaternion' : 'class' type redefinition
0x005427B0_GraphicsStructures_Object_AttachToObjectNodeByHandle.cpp | error C2027: use of undefined type 'Graphics::IBaseObject'
0x005429E0_GraphicsStructures_Object_SetClothSimulationInTree.cpp | error C2535: 'void GraphicsStructures::Object::SetClothSimulationInTree(bool,void *)' : member function already defined or 
0x00542FE0_GraphicsStructures_Object_SetRootNodeScale.cpp | error C2039: 'unkED' : is not a member of 'GraphicsStructures::Object'
0x00543410_GraphicsStructures_Object_ResetHeadBaseNodeToRest.cpp | error C2065: 'node' : undeclared identifier
0x00543E30_GraphicsStructures_Object_CollectResourceFootprint.cpp | error C2535: 'void GraphicsStructures::Object::CollectResourceFootprint(void *)' : member function already defined or decla
0x00545540_GraphicsStructures_Object_GetWorldBoundingSphere.cpp | error C2228: left of '.y' must have class/struct/union
0x00545830_GraphicsStructures_Object_ShowBoundsBox.cpp | error C2227: left of '->SetFlagBits' must point to class/struct/union/generic type
0x00545E30_GraphicsStructures_Object_BakeStatic.cpp | error C2065: 'boundingSphereCenter' : undeclared identifier
0x005469C0_GraphicsStructures_Object_FindMaterialInstanceByNodeName.cpp | error C2535: 'Graphics::MaterialObjectInstance *GraphicsStructures::Object::FindMaterialInstanceByNodeName(GraphicsStructur
0x005476A0_GraphicsStructures_Object_UpdateBoundsBoxAndExports.cpp | error C2228: left of '.destination' must have class/struct/union
0x00547E10_GraphicsStructures_Object_GetSnapToPointPosition.cpp | error C2039: 'GetSnapToPointPosition' : is not a member of 'GraphicsStructures'
0x00548ED0_GraphicsStructures_Object_UpdateTransforms.cpp | error C3861: 'GetWorldBoundingSphere': identifier not found
0x0054A1A0_GraphicsStructures_Object_DetachFromNode.cpp | error C2504: 'Graphics::IBaseObject' : base class undefined
0x0054BAC0_GraphicsStructures_Object_GetSnapToPointCount.cpp | error C2535: 'unsigned int GraphicsStructures::Object::GetSnapToPointCount(void)' : member function already defined or decl
0x0054BBC0_GraphicsStructures_Object_GetUsePointCount.cpp | error C2535: 'unsigned int GraphicsStructures::Object::GetUsePointCount(void)' : member function already defined or declare
0x0054D730_GraphicsStructures_Object_CreateNodePhysicsActors.cpp | error C2011: 'Quaternion' : 'class' type redefinition
0x0054D7F0_GraphicsStructures_Object_AddEmitterNode.cpp | error C2535: 'void GraphicsStructures::Object::AddEmitterNode(GraphicsStructures::ObjectNode *)' : member function already 
0x0054DB60_GraphicsStructures_Object_GetPhysicsDescriptionNames.cpp | error C2535: 'bool GraphicsStructures::Object::HasPhysicsNodes(void)' : member function already defined or declared
0x0054EB20_GraphicsStructures_Object_SetMorph.cpp | error C2662: 'ResourceHandle::operator =' : cannot convert 'this' pointer from 'Multithreading::SynchSafePointer' to 'Resou
0x0054ECA0_GraphicsStructures_Object_ClearMorph.cpp | error C2039: 'Get' : is not a member of 'Multithreading::SynchSafePointer'
0x0054EE40_GraphicsStructures_Object_AddMorphTargets.cpp | error C2783: 'T *GraphicsStructures::End(ECBase::ECDynArray &)' : could not deduce template argument for 'T'
0x0054F230_GraphicsStructures_Object_Object.cpp | error C2027: use of undefined type 'General::SafePointer'
0x00551370_GraphicsStructures_ObjectNodeEmitterSprite_ObjectNodeEmitterSprite.cpp | error C2079: 'GraphicsStructures::SpriteParticle::A' uses undefined struct 'Vec4'
0x00552260_GraphicsStructures_ObjectNodeEmitterSprite_BakeWorldPlacement.cpp | error C2228: left of '.x' must have class/struct/union
0x00552340_GraphicsStructures_ObjectNodeEmitterSprite_ObjectNodeEmitterSprite.cpp | error C2079: 'GraphicsStructures::SpriteParticle::A' uses undefined struct 'Vec4'
0x00556250_GraphicsStructures_SetNodeTreeMaterial.cpp | error C2678: binary '[' : no operator found which takes a left-hand operand of type 'ECBase::ECDynArray' (or there is no ac
0x0055B280_GraphicsStructures_ObjectNodeMesh_ObjectNodeMesh.cpp | error C2953: 'Multithreading::SynchSafePointer' : class template has already been defined
0x005609E0_GraphicsStructures_ObjectNodeEmitterBlueprint_CreateStandardEmitter.cpp | error C2678: binary '[' : no operator found which takes a left-hand operand of type 'ECBase::ECDynArray' (or there is no ac
0x00560E10_GraphicsStructures_ObjectNodeEmitterBlueprint_CreatePhysicsEmitter.cpp | error C2678: binary '[' : no operator found which takes a left-hand operand of type 'ECBase::ECDynArray' (or there is no ac
0x005637B0_GraphicsStructures_ObjectNodeCloth_UpdateWorldTransform.cpp | error C2227: left of '->GetPhysicsScene' must point to class/struct/union/generic type
0x00564810_GraphicsStructures_ObjectNodeCloth_ObjectNodeCloth.cpp | error C2953: 'Multithreading::SynchSafePointer' : class template has already been defined
0x00564EB0_GraphicsStructures_ObjectNodeCloth_ObjectNodeCloth.cpp | error C2953: 'Multithreading::SynchSafePointer' : class template has already been defined
0x00568270_GraphicsStructures_Object_ReleaseContents.cpp | error C2227: left of '->vf29' must point to class/struct/union/generic type
0x00584FC0_GraphicsStructures_ObjectNodeEmitterSpriteLinked_UpdateParticles.cpp | error C2079: 'GraphicsStructures::SpriteParticle::A' uses undefined struct 'Vec4'
0x005B2720_GraphicsStructures_ObjectNodeTerrain_ObjectNodeTerrain.cpp | error C2065: 'unk1b8' : undeclared identifier
0x005B34B0_GraphicsStructures_ObjectNodeEmitterGroupBlueprint_Instantiate.cpp | error C2227: left of '->Instantiate' must point to class/struct/union/generic type
0x005B36C0_GraphicsStructures_ObjectNodeClothBlueprint_Instantiate.cpp | error C2535: 'void GraphicsStructures::Object::AddRenderableNode(unsigned int)' : member function already defined or declar
ObjectNode.cpp | error C2228: left of '.Update' must have class/struct/union
0x00466F40_Renderer_EclipseUmbraScene_ApplyCutoffToNode.cpp | error C2027: use of undefined type 'Graphics::IBaseObject'
