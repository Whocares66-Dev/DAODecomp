namespace Physics {
class IPhysicsCloth {
public:
};
}

namespace Physics {
class PhysicsCloth : public Physics::IPhysicsCloth {
public:
    virtual ~PhysicsCloth() {}
    bool Create(int arg);
    bool CreateClothMesh();
    bool CreateNxCloth();

    void* description;
    void* meshData;
    void* physicsObject;
    void* scene;
    void* simulatableNode;
    void* nxCloth;
    void* nxClothMesh;
    int collisionGroup;
};
}

// FUNCTION: 0x00830CB0
bool Physics::PhysicsCloth::Create(int arg)
{
    if (description == 0) return false;
    if (physicsObject == 0) return false;
    if (simulatableNode == 0) return false;
    if (!CreateClothMesh()) return false;
    collisionGroup = arg;
    return CreateNxCloth() ? true : false;
}
