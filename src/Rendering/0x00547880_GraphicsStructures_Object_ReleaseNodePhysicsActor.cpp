#include "Physics/PhysicsObject.h" // verified class header (tools/adopt.py)
namespace GraphicsStructures
{
class Object;
}

namespace ECBase
{
template <> class ECDynArray<GraphicsStructures::Object *> : public std::_Container_base
{
  public:
    int proxy;
    GraphicsStructures::Object **_Myfirst;
    GraphicsStructures::Object **_Mylast;
    GraphicsStructures::Object **_Myend;
    static GraphicsStructures::Object *s_default2;
    unsigned size() const
    {
        return _Myfirst == 0 ? 0 : (unsigned)(_Mylast - _Myfirst);
    }
    GraphicsStructures::Object *&operator[](unsigned i)
    {
        if (_Myfirst == 0 || size() == 0)
            return s_default2;
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return _Myfirst[i];
    }
};
} // namespace ECBase

namespace Graphics
{
class IBaseObject
{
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
    virtual void UnbindEmittersFromPhysics(void *actor);
};
} // namespace Graphics

namespace GraphicsStructures
{
class Object
{
  public:
    void ReleaseNodePhysicsActor(void *actor);

  private:
    int pad0A[2];
    Graphics::IBaseObject base;
    int pad0[(0x90 - 0x0C) / 4];
    ECBase::ECDynArray<Object *> attachedObjects;
    int pad1[(0x1BC - 0xA0) / 4];
    Physics::PhysicsObject *physicsObject;
};
} // namespace GraphicsStructures

// FUNCTION: 0x00547880
void GraphicsStructures::Object::ReleaseNodePhysicsActor(void *actor)
{
    physicsObject->ReleaseActor(actor);
    while (attachedObjects.size() != 0)
    {
        Object *e = attachedObjects[0];
        base.UnbindEmittersFromPhysics(e ? (void *)&e->base : 0);
    }
}
