extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template <class T>
class ECDynArray {
public:
    T* first;
    T* last;
    T* end;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    T& at(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    T& operator[](unsigned i) {
        if (i < size())
            return at(i);
        return s_default;
    }
};
}

namespace Physics {

class PhysicsActor {
public:
    void CreateTriggerShapes(float radius);
};

class PhysicsCloth;

class IPhysicsObject {
public:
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
    ECBase::ECDynArray<PhysicsActor*> actors;
    int unk18;
    ECBase::ECDynArray<PhysicsCloth*> cloths;
    void* owner;

    void CreateTriggerShapes(float radius);
};

}

// FUNCTION: 0x00839140
void Physics::PhysicsObject::CreateTriggerShapes(float radius)
{
    unsigned count = actors.size();
    for (unsigned i = 0; i < count; ++i)
        actors[i]->CreateTriggerShapes(radius);
}
