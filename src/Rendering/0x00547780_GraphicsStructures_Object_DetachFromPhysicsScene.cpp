#include "Physics/PhysicsObject.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures { class Object; class ObjectNodeEmitter; }

namespace ECBase {
template<> class ECDynArray<GraphicsStructures::Object*> : public std::_Container_base {
public:
    int proxy;
    GraphicsStructures::Object** _Myfirst;
    GraphicsStructures::Object** _Mylast;
    GraphicsStructures::Object** _Myend;
    static GraphicsStructures::Object* s_default2;
    unsigned size() const { return _Myfirst == 0 ? 0 : (unsigned)(_Mylast - _Myfirst); }
    GraphicsStructures::Object*& operator[](unsigned i) {
        if (_Myfirst == 0 || size() == 0) return s_default2;
        if (!(i < size())) _invalid_parameter_noinfo();
        return _Myfirst[i];
    }
};
}

namespace std {
template<> class vector<GraphicsStructures::ObjectNodeEmitter*> {
public:
    GraphicsStructures::ObjectNodeEmitter** first;
    GraphicsStructures::ObjectNodeEmitter** last;
    static GraphicsStructures::ObjectNodeEmitter* s_default;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    GraphicsStructures::ObjectNodeEmitter*& at(unsigned n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return first[n];
    }
    GraphicsStructures::ObjectNodeEmitter*& operator[](unsigned i) {
        if (i < size()) return at(i);
        return s_default;
    }
};
}

namespace Graphics {
class IBaseObject {
public:
    virtual ~IBaseObject();
    virtual void GetMemoryFootprint(int* a, int* b);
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
    virtual void UnbindEmittersFromPhysics(void* obj);
};
}

namespace GraphicsStructures {
struct EmitterNodeData {
    int pad0[0x130 / 4];
    unsigned char flag130;
};

class ObjectNodeEmitter {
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
    virtual void UnregisterPhysics(void* scene);
    int pad0[(0x310 - 4) / 4];
    EmitterNodeData* nodeData310;
};

class Object {
public:
    virtual ~Object();
    bool DetachFromPhysicsScene(void* physicsScene);
private:
    int pad0[0x80 / 4];
    ECBase::ECDynArray<Object*> attachedObjects;
    int unk94;
    std::vector<ObjectNodeEmitter*> emitters;
    int pad2[(0x1B0 - 0xA0) / 4];
    Physics::PhysicsObject* physicsObject1B0;
};
}

// FUNCTION: 0x00547780
bool GraphicsStructures::Object::DetachFromPhysicsScene(void* physicsScene)
{
    unsigned i = 0;
    if (physicsObject1B0 != 0) {
        delete physicsObject1B0;
    }
    physicsObject1B0 = 0;
    while (attachedObjects.size() != 0) {
        Object* e = attachedObjects[0];
        ((Graphics::IBaseObject*)((char*)this - 4))->UnbindEmittersFromPhysics(e ? (char*)e + 8 : 0);
    }
    for (; i < emitters.size(); ++i) {
        ObjectNodeEmitter* em = emitters[i];
        if (em->nodeData310->flag130 & 1) {
            em->UnregisterPhysics(physicsScene);
        }
    }
    return true;
}
