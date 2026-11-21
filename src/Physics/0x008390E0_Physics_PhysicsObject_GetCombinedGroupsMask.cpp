extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Physics {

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
    virtual unsigned int GetGroupsMask();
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
    __forceinline unsigned Size() const { return first == 0 ? 0 : last-first; }
    __forceinline T& at(unsigned i) {
        if (!(i < Size())) _invalid_parameter_noinfo();
        return *(first+i);
    }
    __forceinline T& operator[](unsigned i);
};

}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    static T s_default;
};
}

namespace Physics {
template<class T> __forceinline T& PtrVec<T>::operator[](unsigned i) {
    if (i < Size()) return at(i);
    return ECBase::ECDynArray<T>::s_default;
}
}

namespace Physics {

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
    virtual unsigned int GetCombinedGroupsMask();

    int scene;
    int unk8;
    PtrVec<PhysicsActor*> actors;
    int unk18;
    PtrVec<PhysicsCloth*> cloths;
    void* owner;
};

}

// FUNCTION: 0x008390E0
unsigned int Physics::PhysicsObject::GetCombinedGroupsMask()
{
    unsigned int mask;
    unsigned int n;
    if (actors.first == 0)
        n = 0;
    else
        n = (unsigned int)(actors.last - actors.first);
    mask = 0;
    for (unsigned int i = 0; i < n; ++i) {
        mask |= actors[i]->GetGroupsMask();
    }
    return mask;
}
