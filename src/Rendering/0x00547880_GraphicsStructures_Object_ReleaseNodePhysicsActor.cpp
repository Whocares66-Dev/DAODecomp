void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned size() const { return first == 0 ? 0 : last - first; }
    bool empty() const { return size() == 0; }
    T& front0() {
        if (first == 0 || size() == 0) return s_default2;
        unsigned n = size();
        if (!(0u < n)) _invalid_parameter_noinfo();
        return *first;
    }
    static T s_default2;
private:
    int pad0;
    T* first;
    T* last;
};
template<class T> T ECDynArray<T>::s_default2;
}

namespace Physics {
class PhysicsObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void ReleaseActor(void* actor);
};
}

namespace Graphics {
class IBaseObject {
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
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void UnbindEmittersFromPhysics(void* actor);
};
}

namespace GraphicsStructures {
class Object {
public:
    void ReleaseNodePhysicsActor(void* actor);
private:
    int pad0A[2];
    Graphics::IBaseObject base;
    int pad0[(0x90 - 0x0C) / 4];
    ECBase::ECDynArray<Object*> attachedObjects;
    int pad1[(0x1BC - 0x9C) / 4];
    Physics::PhysicsObject* physicsObject;
};
}

// FUNCTION: 0x00547880
void GraphicsStructures::Object::ReleaseNodePhysicsActor(void* actor)
{
    physicsObject->ReleaseActor(actor);
    while (!attachedObjects.empty()) {
        Object* e = attachedObjects.front0();
        base.UnbindEmittersFromPhysics(e ? (void*)&e->base : 0);
    }
}
