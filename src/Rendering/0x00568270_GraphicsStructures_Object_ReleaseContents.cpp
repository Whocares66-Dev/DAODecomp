// Isolate ObjectNode's legacy dependencies from the complete Physics declarations.
#define std ObjectNodeStd
#define ECBase ObjectNodeECBase
#define Quaternion ObjectNodeQuaternion
#define IMemoryFootprint ObjectNodeMemoryFootprint
#define PhysicsObject ObjectNodePhysicsObject
#define Object ObjectNodeOwner
#define Vector ObjectNodeVector
#include "GraphicsStructures/ObjectNode.h"
#undef Vector
#undef Object
#undef PhysicsObject
#undef IMemoryFootprint
#undef Quaternion
#undef ECBase
#undef std
// ObjectNode.h supplies the scalar placement-new definition.
#define __PLACEMENT_NEW_INLINE
#include "Physics/PhysicsObject.h"
namespace ECMemory {
void operator_delete(void* p);
}

namespace General {
class SafePointer {
public:
    void* Assign(void* target);
private:
    void* target;
};
}

namespace Graphics {
class IBaseObject {
public:
    virtual ~IBaseObject();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual void vf1D();
    virtual void vf1E();
    virtual void vf1F();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27(int flag);
    virtual void vf28();
    virtual unsigned int vf29();
};
}

namespace Physics {

}

namespace GraphicsStructures {

class CrustHookMap {
public:
    void Tidy();
};

class Core {
public:
    void VectorClear(char c);
private:
    int pad[4];
};

class Object {
public:
    virtual ~Object();
    static void ReleaseContents(void* object);
private:
    int pad04[1];
    Graphics::IBaseObject base;
    int pad0C[(0x40 - 0xC) / 4];
    General::SafePointer blueprintRef;
    int pad44[(0x58 - 0x44) / 4];
    ObjectNode* rootNode;
    int pad5C[(0x60 - 0x5C) / 4];
    Core renderableNodes;
    Core lightNodes;
    int pad80[(0xA0 - 0x80) / 4];
    Core emitters;
    int padB0[(0x1BC - 0xB0) / 4];
    Physics::PhysicsObject* physicsObject;
    int pad1C0[(0x274 - 0x1C0) / 4];
    CrustHookMap* crustMap;
public:
    void ClearAnimationArrays();
};
}

// FUNCTION: 0x00568270
void GraphicsStructures::Object::ReleaseContents(void* object)
{
    Object* o = (Object*)object;
    if (o != 0) {
        Graphics::IBaseObject* b = &o->base;
        unsigned int flags = b->vf29();
        if ((flags & 2) == 0 || o->rootNode != 0) {
            o->blueprintRef.Assign(0);
            o->ClearAnimationArrays();
            o->renderableNodes.VectorClear(0);
            o->lightNodes.VectorClear(0);
            o->renderableNodes.VectorClear(0);
            o->emitters.VectorClear(0);
            CrustHookMap* m = o->crustMap;
            if (m != 0) {
                m->Tidy();
                ECMemory::operator_delete(m);
                o->crustMap = 0;
            }
            if (o->physicsObject != 0) {
                delete o->physicsObject;
            }
            o->physicsObject = 0;
            o->rootNode->~ObjectNode();
            if (o->rootNode != 0) {
                delete o->rootNode;
            }
            o->rootNode = 0;
            o->base.vf27(2);
        }
    }
}
