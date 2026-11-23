#pragma once
#include "Graphics/IMemoryFootprint.h"
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#pragma include_alias(<NxMat34.h>, <C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h>)
#include <NxPhysics.h>
#include <NxStream.h>
#include <xmmintrin.h>
#include <math.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Math { struct Sphere; struct Matrix4x4; }

namespace Physics {
class IPhysicsCloth : public Graphics::IMemoryFootprint {};
struct MeshFootprint;
struct ClothDescription;
class SimulatableNode { public: virtual void vf00(); virtual void GetTransform(Math::Matrix4x4*); virtual void vf08(); virtual void vf0c(); virtual void release(); };
#ifndef DAO_PHYSICS_OBJECT_SCENE_DECLARED
class PhysicsScene { public: char pad0[0x24]; union { void* sceneObject; NxScene* nxScene; }; };
#endif
struct ShapeRef { NxShape* ptr; ShapeRef():ptr(0) {} NxShape* Get() const { return ptr; } };
class PhysicsObject;
class PhysicsCloth : public IPhysicsCloth {
public:
 PhysicsCloth(void*, void*, PhysicsObject*, void*);
 virtual ~PhysicsCloth();
 virtual void GetMemoryFootprint(int*, int*);
 void FreeMeshData(); void PutToSleep(); bool IsDynamic(); void SetStatic(); void ClearStatic(); void WakeUp(); bool CreateClothMesh(); void AttachToShapes(); void GetBoundingSphere(Math::Sphere*); bool CreateNxCloth(); bool Create(int);
 ClothDescription* description;
 union { void* meshData; MeshFootprint* footprint; };
 PhysicsObject* physicsObject; PhysicsScene* scene; SimulatableNode* simulatableNode; NxCloth* nxCloth; NxClothMesh* nxClothMesh; int collisionGroup;
};
}
