#pragma once

#include "Graphics/IMemoryFootprint.h"
#include "Physics/ISimulatableNode.h"

class NxCloth;
class NxClothMesh;

namespace GraphicsStructures
{
class ClothDescription;
}

namespace Math
{
class Sphere;
} // namespace Math

namespace Physics
{
class IPhysicsCloth : public Graphics::IMemoryFootprint
{
};
struct MeshFootprint;
class PhysicsObject;
class PhysicsScene;
class PhysicsCloth : public IPhysicsCloth
{
  public:
    PhysicsCloth(GraphicsStructures::ClothDescription *, Physics::MeshFootprint *, PhysicsObject *, ISimulatableNode *);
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
    ISimulatableNode *simulatableNode;
    NxCloth *nxCloth;
    NxClothMesh *nxClothMesh;
    int collisionGroup;
};
} // namespace Physics
