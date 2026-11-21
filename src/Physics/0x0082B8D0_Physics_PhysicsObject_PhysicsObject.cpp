namespace std {
template <class T>
struct vector {
    vector(unsigned int n);
    ~vector();
    int pad[4];
};
}

namespace Physics {
class PhysicsScene;

class IPhysicsObject {
public:
    IPhysicsObject() {}
    ~IPhysicsObject();
    PhysicsScene* scene;
};

class PhysicsObject : public IPhysicsObject {
public:
    PhysicsObject(PhysicsScene* scene, void* owner);
    virtual ~PhysicsObject();
    virtual void GetMemoryFootprint();
    virtual void vf08();
    virtual void CreateActor();
    virtual void* FindActorByLooseName(void* name);
    virtual void ReleaseActor(void* actor);
    virtual void RemoveActor(void* actor);
    virtual void CreateCloth();
    virtual void ReleaseCloth();
    virtual bool HasActorsOrCloths();
    virtual void CreateJoints();
    virtual void CreateLinkedObjects();
    virtual void AttachCloths();
    virtual unsigned int GetColumnCount();
    virtual void vf38();
    virtual void SetPosition();
    virtual void SetOrientation();
    virtual void SetKinematic();
    virtual void SetDynamic();
    virtual void AddGroupsMaskBits();
    virtual void GetGroupsMask();
    virtual void GetCombinedGroupsMask();
    virtual void SetGroupsMask(unsigned int mask);
    virtual void CreateTriggerShapes();
    virtual unsigned int GetActorNames(void* names);
    virtual void FindActorByName();
    virtual void DisableCollisionsBetweenActors();
    virtual void SetRoomId(int roomId);
    virtual void* FindActorBySimulatableNodeName(void* arg);

    std::vector<unsigned int> actors;
    std::vector<unsigned int> cloths;
    void* owner;
    int unk2C;
};

}

// FUNCTION: 0x0082B8D0
Physics::PhysicsObject::PhysicsObject(PhysicsScene* scene, void* owner)
    : IPhysicsObject(), actors((this->scene = scene, 0)), cloths(0), owner(owner)
{
    unk2C = 0;
}


