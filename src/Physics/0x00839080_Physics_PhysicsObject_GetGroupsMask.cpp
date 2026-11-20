extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first; T* last; T* end;
    static T s_default;
    __forceinline unsigned size() const { if (first == 0) return 0; return (unsigned)(last-first); }
    __forceinline T& at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return *(first + i); }
    __forceinline T& operator[](unsigned i) { if (i < size()) return at(i); return s_default; }
};
}
namespace Physics {
class PhysicsScene;

class PhysicsActor;
class PhysicsScene;

class IPhysicsObject {
public:
};

class PhysicsObject : public IPhysicsObject {
public:
    virtual ~PhysicsObject();
    PhysicsScene* scene;
    int unk8;
    ECBase::ECDynArray<PhysicsActor*> actors;
    int unk18;
    void* owner;
    int GetGroupsMask();
};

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
    virtual int GetGroupsMask();
};

}

// FUNCTION: 0x00839080
int Physics::PhysicsObject::GetGroupsMask()
{
    unsigned n = actors.size();
    int r = 0;
    unsigned i = 0;
    while (i < n) {
        r = actors[i]->GetGroupsMask();
        if (r != 0) break;
        ++i;
    }
    return r;
}
