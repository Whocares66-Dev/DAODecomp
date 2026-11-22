#pragma once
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
namespace std { template<class T> class vector { public: int unk0; T* first; T* last; unsigned size(); T& operator[](unsigned i) { unsigned n = first == 0 ? 0 : (unsigned)(last-first); if (!(i < n)) _invalid_parameter_noinfo(); return first[i]; } }; }
namespace Graphics { class IMemoryFootprint { public: virtual ~IMemoryFootprint() {} virtual void GetMemoryFootprint(unsigned int*, unsigned int*) = 0; }; }
namespace Physics {
class IPhysicsCloth : public Graphics::IMemoryFootprint {};
struct MeshFootprint;
struct ClothDescription;
class SimulatableNode { public: virtual void vf00(); virtual void GetTransform(Math::Matrix4x4*); virtual void vf08(); virtual void vf0c(); virtual void release(); };
class PhysicsScene { public: char pad0[0x24]; union { void* sceneObject; NxScene* nxScene; }; };
struct ShapeRef { NxShape* ptr; };
class PhysicsObject { public: virtual ~PhysicsObject(); PhysicsScene* scene; std::vector<unsigned int> actors; ShapeRef FindShapeByName(void*); };
class PhysicsCloth : public IPhysicsCloth {
public:
 PhysicsCloth(void*, void*, PhysicsObject*, void*);
 virtual ~PhysicsCloth();
 virtual void GetMemoryFootprint(unsigned int*, unsigned int*);
 void FreeMeshData(); void PutToSleep(); bool IsDynamic(); void SetStatic(); void ClearStatic(); void WakeUp(); bool CreateClothMesh(); void AttachToShapes(); void GetBoundingSphere(Math::Sphere*); bool CreateNxCloth(); bool Create(int);
 ClothDescription* description;
 union { void* meshData; MeshFootprint* footprint; };
 PhysicsObject* physicsObject; PhysicsScene* scene; SimulatableNode* simulatableNode; NxCloth* nxCloth; NxClothMesh* nxClothMesh; int collisionGroup;
};
}
