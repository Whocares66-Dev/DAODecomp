extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> struct ECDynArray { static T s_default; };
}
namespace Physics {

class PhysicsActor {
public:
    void CreateJoints();
};

class PhysicsCloth;

class IPhysicsObject {
public:
};

template <class T>
struct PtrVec {
    T* first;
    T* last;
    T* end;
    __forceinline unsigned Size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& at(unsigned i) {
        if (!(i < Size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    __forceinline T& operator[](unsigned i) {
        if (i < Size()) return at(i);
        return ECBase::ECDynArray<T>::s_default;
    }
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
    virtual void vf28();
    virtual void CreateJoints();

    int scene;
    int unk8;
    PtrVec<PhysicsActor*> actors;
    int unk18;
    PtrVec<PhysicsCloth*> cloths;
    void* owner;
};

}

__forceinline void Loop(register unsigned n, register Physics::PhysicsObject* self) {
    for (unsigned i = 0; i < n; ++i) {
        self->actors[i]->CreateJoints();
    }
}
// FUNCTION: 0x00839020
void Physics::PhysicsObject::CreateJoints() {
    unsigned n; if (!actors.first) n = 0; else n = actors.last - actors.first;
    Loop(n, this);
}


