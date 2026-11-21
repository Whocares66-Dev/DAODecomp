#include <vector>
namespace Physics { class PhysicsActor; class PhysicsCloth; }
template<> void std::vector<Physics::PhysicsActor*>::_Tidy() throw();
template<> void std::vector<Physics::PhysicsCloth*>::_Tidy() throw();
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    T* GetData() { return size() ? &front() : 0; }
    T* GetEnd() { return size() ? &back() + 1 : 0; }
    void Clear(bool freeMemory);
};
}
namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* bytes, int* other) = 0;
};
}
namespace Physics {
class PhysicsActor;
class PhysicsCloth;
class PhysicsScene {
public:
    void QueueObjectRelease(PhysicsActor* object);
    void QueueClothRelease(PhysicsCloth* cloth);
};
class IPhysicsObject : public Graphics::IMemoryFootprint {
public:
    PhysicsScene* scene;
};
class PhysicsObject : public IPhysicsObject {
public:
    virtual ~PhysicsObject();
    virtual void GetMemoryFootprint(int* bytes, int* other);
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
    ECBase::ECDynArray<PhysicsActor*> actors;
    ECBase::ECDynArray<PhysicsCloth*> cloths;
    void* owner;
    int unk2C;
};
}
// FUNCTION: 0x00839C50
Physics::PhysicsObject::~PhysicsObject()
{
    while (actors.size()) scene->QueueObjectRelease(actors.front());
    for (PhysicsCloth** it = cloths.GetData(); it != cloths.GetEnd(); ++it)
        scene->QueueClothRelease(*it);
    cloths.Clear(false);
}
