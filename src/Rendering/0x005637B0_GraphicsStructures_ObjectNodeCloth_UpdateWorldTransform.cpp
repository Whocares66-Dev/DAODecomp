// These reconstructed headers carry distinct private dependency layouts.
// Scope those layouts to their originating header in this translation unit.
#include <xmmintrin.h>
#define NOMINMAX
#define _interlockedbittestandset _vc8_interlockedbittestandset
#define _interlockedbittestandreset _vc8_interlockedbittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#define std NodeContainers
#define ECBase NodeECBase
#define Quaternion NodeQuaternion
#define Vector3 NodeVector3
#define Vector4f NodeVector4f
#define Matrix4x4f NodeMatrix4x4f
#define Sphere NodeSphere
#define IAnimatableNode NodeAnimatable
#define IMemoryFootprint NodeFootprint
#define ISimulatableNode NodeSimulatable
#define IFaceAnimatableNode NodeFaceAnimatable
#define PhysicsObject NodePhysicsObject
#define Token NodeToken
#define Batch NodeBatch
#define Core NodeCore
#include "GraphicsStructures/ObjectNode.h"
#undef Core
#undef Batch
#undef Token
#undef PhysicsObject
#undef IFaceAnimatableNode
#undef ISimulatableNode
#undef IMemoryFootprint
#undef IAnimatableNode
#undef Sphere
#undef Matrix4x4f
#undef Vector4f
#undef Vector3
#undef Quaternion
#undef ECBase
#undef std
#define __PLACEMENT_NEW_INLINE
#include "ECBase/ECString.h"
#include "Graphics/IMemoryFootprint.h"
#include "General/Token.h"
#include "FacialAnimation/IFaceAnimatableNode.h"
#include "Physics/ISimulatableNode.h"
#include "Graphics/IAnimatableNode.h"
#include "Quaternion.h"
#define Vector4f SphereVector4f
#include "Math/Sphere.h"
#undef Vector4f
#define Vector4f MatrixVector4f
#include "Math/Matrix4x4f.h"
#undef Vector4f
#define Token BatchToken
#define IMemoryFootprint BatchFootprint
#include "Graphics/Batch.h"
#undef IMemoryFootprint
#undef Token
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#pragma include_alias(<NxMat34.h>, <C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h>)
#include <NxPhysics.h>
#include <NxStream.h>
#define std ClothContainers
#define IMemoryFootprint ClothFootprint
#define PhysicsScene ClothScene
#define PhysicsObject ClothPhysicsObject
#define ShapeRef ClothShapeRef
#include "Physics/PhysicsCloth.h"
#undef ShapeRef
#undef PhysicsObject
#undef PhysicsScene
#undef IMemoryFootprint
#undef std
#define IMemoryFootprint PhysicsObjectFootprint
#define PhysicsCloth ObjectPhysicsCloth
#define Quaternion PhysicsObjectQuaternion
#define ECString PhysicsObjectString
#include "Physics/PhysicsObject.h"
#undef ECString
#undef Quaternion
#undef PhysicsCloth
#undef IMemoryFootprint
#define std SceneContainers
#define Core SceneCore
#define ECDynArray SceneDynArray
#define Object SceneObject
#define Quaternion SceneQuaternion
#define Vector3 SceneVector3
#define Vector4f SceneVector4f
#define Vec4 SceneVec4
#define PhysicsScene ScenePhysicsScene
#include "Graphics/ISceneInstance.h"
#undef PhysicsScene
#undef Vec4
#undef Vector4f
#undef Vector3
#undef Quaternion
#undef Object
#undef ECDynArray
#undef Core
#undef std
#include "Physics/IPhysicsScene.h"

namespace GraphicsStructures {
class ObjectNodeCloth : public ObjectNode {
public:
 void UpdateWorldTransform(void* a, void* matrix, void* c);
 int pad180[(0x3d4-0x180)/4];
 Physics::PhysicsCloth* physicsCloth;
 int pad3d8[(0x400-0x3d8)/4];
 Math::NodeMatrix4x4f matrixA;
 unsigned vertexStride;
 bool unk444,unk445,simulateGate,simulationEnabled,unk448;
};
}
static __forceinline int Compare(const void* a,const void* b) { return memcmp(a,b,64); }
// FUNCTION: 0x005637B0
void GraphicsStructures::ObjectNodeCloth::UpdateWorldTransform(void* a, void* matrix, void* c)
{
 ObjectNode::UpdateWorldTransform(a,matrix,c);
 if (!physicsCloth) return;
 if (physicsCloth->IsDynamic() || simulationEnabled) {
  if (static_cast<Physics::IPhysicsScene*>(
       reinterpret_cast<Graphics::ISceneInstance*>(
        reinterpret_cast<GraphicsStructures::SceneObject*>(owner)->vfA4())->GetPhysicsScene(0))->vfunction28()) return;
 }
 Math::NodeMatrix4x4f* wm = (Math::NodeMatrix4x4f*)matrix;
 if (Compare(wm,&matrixA)) {
  Math::NodeMatrix4x4f copy;
  Math::NodeMatrix4x4f inv;
  Math::NodeMatrix4x4f res;
  reinterpret_cast<Math::Matrix4x4f*>(&matrixA)->InverseRigid(&inv.m00);
  copy = *wm;
  Math::Matrix4x4f::Multiply(reinterpret_cast<Math::Matrix4x4f*>(&res),
                             reinterpret_cast<Math::Matrix4x4f*>(&copy),
                             reinterpret_cast<Math::Matrix4x4f*>(&inv));
  matrixA = copy;
  physicsCloth->ClearStatic();
  physicsCloth->WakeUp();
  unk448=true;
 }
}
