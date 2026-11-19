namespace Physics {
class IPhysicsCloth {
public:
};

class PhysicsScene;

class PhysicsObject {
public:
    int unk0;
    PhysicsScene* scene;
};

class PhysicsCloth : public Physics::IPhysicsCloth {
public:
    PhysicsCloth(void* description, void* meshData, PhysicsObject* physicsObject, void* simulatableNode);
    virtual ~PhysicsCloth();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);

    void* description;
    void* meshData;
    PhysicsObject* physicsObject;
    PhysicsScene* scene;
    void* simulatableNode;
    void* nxCloth;
    void* nxClothMesh;
    int collisionGroup;
};
}

// FUNCTION: 0x00830360
Physics::PhysicsCloth::PhysicsCloth(void* description, void* meshData, Physics::PhysicsObject* physicsObject, void* simulatableNode)
{
    this->description = description;
    this->meshData = meshData;
    this->physicsObject = physicsObject;
    this->scene = physicsObject->scene;
    this->simulatableNode = simulatableNode;
    this->nxCloth = 0;
    this->nxClothMesh = 0;
    this->collisionGroup = 2;
}
