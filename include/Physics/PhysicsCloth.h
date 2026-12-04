#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
namespace Physics
{
class PhysicsScene;
}
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias(                                                                                                 \
    "NxMat34.h",                                                                                                       \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#pragma include_alias(<NxMat34.h>, <C : / toolchains / physx281 / PFiles / NVIDIA Corporation / NVIDIA PhysX SDK /     \
                                    v2.8.1 / SDKs / Foundation / include / NxMat34.h>)
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#include <cloth/NxCloth.h>
#include <cloth/NxClothMesh.h>
#include <NxStream.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include <xmmintrin.h>
#include <math.h>

namespace GraphicsStructures
{
class ClothDescription;
}

namespace Math
{
struct Sphere;
struct Matrix4x4;
} // namespace Math

namespace Physics
{
class IPhysicsCloth : public Graphics::IMemoryFootprint
{
};
struct MeshFootprint;
class SimulatableNode
{
  public:
    virtual void vf00();
    virtual void GetTransform(Math::Matrix4x4 *);
    virtual void vf08();
    virtual void vf0c();
    virtual void release();
};
struct ShapeRef
{
    NxShape *ptr;
    ShapeRef() : ptr(0)
    {
    }
    ECBase::ECString &GetShapeName(ECBase::ECString *out); // 0x0081CC30
    NxShape *Get() const
    {
        return ptr;
    }
};
class PhysicsObject;
class PhysicsCloth : public IPhysicsCloth
{
  public:
    PhysicsCloth(void *, void *, PhysicsObject *, void *);
    virtual ~PhysicsCloth();
    virtual void GetMemoryFootprint(int *, int *);
    void FreeMeshData();
    void PutToSleep();
    bool IsDynamic();
    void SetStatic();
    void ClearStatic();
    void WakeUp();
    bool CreateClothMesh();
    void AttachToShapes();
    void GetBoundingSphere(Math::Sphere *);
    bool CreateNxCloth();
    bool Create(int);
    GraphicsStructures::ClothDescription *description;
    union {
        void *meshData;
        MeshFootprint *footprint;
    };
    PhysicsObject *physicsObject;
    PhysicsScene *scene;
    SimulatableNode *simulatableNode;
    NxCloth *nxCloth;
    NxClothMesh *nxClothMesh;
    int collisionGroup;
};
} // namespace Physics
