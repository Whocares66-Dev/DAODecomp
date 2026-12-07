#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
class NxCloth;
class NxClothMesh;
namespace Physics
{
class PhysicsScene;
}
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
class PhysicsObject;
class PhysicsCloth : public IPhysicsCloth
{
  public:
    PhysicsCloth(GraphicsStructures::ClothDescription *, Physics::MeshFootprint *, PhysicsObject *, void *);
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
        Physics::MeshFootprint *meshData;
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
