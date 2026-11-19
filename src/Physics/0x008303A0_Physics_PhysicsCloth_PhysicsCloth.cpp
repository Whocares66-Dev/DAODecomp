namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other) = 0;
};
}

class SimulatableNode {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void release();
};

namespace Physics {
class IPhysicsCloth {
public:
};

class PhysicsCloth : public Physics::IPhysicsCloth, public Graphics::IMemoryFootprint {
public:
    virtual ~PhysicsCloth();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    void FreeMeshData();

    void* description;
    void* meshData;
    void* physicsObject;
    void* scene;
    SimulatableNode* simulatableNode;
    void* nxCloth;
    void* nxClothMesh;
    int collisionGroup;
};
}

// FUNCTION: 0x008303A0
Physics::PhysicsCloth::~PhysicsCloth()
{
    if (simulatableNode != 0) {
        simulatableNode->release();
    }
    FreeMeshData();
}
