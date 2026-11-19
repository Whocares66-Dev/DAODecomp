namespace Physics {

class PhysicsActor;
class PhysicsCloth;

class IPhysicsObject {
public:
};

template <class T>
struct PtrVec {
    T* first;
    T* last;
    T* end;
};

class PhysicsObject : public IPhysicsObject {
public:
    virtual ~PhysicsObject();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual int HasActorsOrCloths();

    int scene;
    int unk8;
    PtrVec<PhysicsActor*> actors;
    int unk18;
    PtrVec<PhysicsCloth*> cloths;
    void* owner;
};

}

// FUNCTION: 0x00838FF0
int Physics::PhysicsObject::HasActorsOrCloths()
{
    int n = actors.first == 0 ? 0 : actors.last - actors.first;
    if (n != 0 || (cloths.first == 0 ? 0 : cloths.last - cloths.first) != 0)
        return 1;
    return 0;
}
