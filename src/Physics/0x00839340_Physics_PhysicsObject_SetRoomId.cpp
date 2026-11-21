extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template <class T>
class ECDynArray {
public:
    static T s_default;
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    __forceinline T* GetAt(unsigned i) {
        return i < size() ? &(*this)[i] : &s_default;
    }
};
}

namespace Physics {
class PhysicsScene;

class PhysicsActor {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void SetRoomId(int roomId);
};

class IPhysicsObject {
public:
};

class PhysicsObject : public IPhysicsObject {
public:
    virtual ~PhysicsObject();
    virtual void GetMemoryFootprint();
    virtual void vf08();
    virtual void CreateActor();
    virtual void* FindActorByLooseName(void* name);
    virtual void ReleaseActor(void* actor);
    virtual void RemoveActor(void* actor);
    virtual void CreateCloth();
    virtual void ReleaseCloth();
    virtual int HasActorsOrCloths();
    virtual void CreateJoints();
    virtual void CreateLinkedObjects();
    virtual void AttachCloths();
    virtual int GetColumnCount();
    virtual void vf38();
    virtual void SetPosition(float* pos);
    virtual void SetOrientation();
    virtual void SetKinematic();
    virtual void SetDynamic();
    virtual void AddGroupsMaskBits(unsigned int bits);
    virtual int GetGroupsMask();
    virtual unsigned int GetCombinedGroupsMask();
    virtual void SetGroupsMask(unsigned int mask);
    virtual void CreateTriggerShapes(float radius);
    virtual unsigned int GetActorNames(void* names);
    virtual void* FindActorByName(void* name);
    virtual void DisableCollisionsBetweenActors();
    virtual void SetRoomId(int roomId);

    PhysicsScene* scene;
    ::ECBase::ECDynArray<PhysicsActor*> actors;
    int unk18;
};

}

// FUNCTION: 0x00839340
void Physics::PhysicsObject::SetRoomId(int roomId)
{
    unsigned i = 0;
    while (i < actors.size()) {
        (*actors.GetAt(i))->SetRoomId(roomId);
        ++i;
    }
}
