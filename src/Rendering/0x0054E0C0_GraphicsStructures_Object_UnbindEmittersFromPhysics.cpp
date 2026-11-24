#include "ECBase/ECDynArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo(void);

struct Elem12A {
    int pad[3];
};

namespace GraphicsStructures {
class ObjectNodeEmitter {
public:
    char pad0[0x4c0];
    unsigned char flag4C0;
    char pad1[3];
    int pad2[4];
    float f4D4;
};
}



namespace GraphicsStructures {
class Object {
public:
    void UnbindEmittersFromPhysics(void* effectInterface);
private:
    char pad0[0x88];
    ECBase::ECDynArray<GraphicsStructures::Object*> attachedObjects;
    char pad1[0x8];
    ECBase::ECDynArray<ObjectNodeEmitter*> emitters;
};
}

// FUNCTION: 0x0054E0C0
void GraphicsStructures::Object::UnbindEmittersFromPhysics(void* effectInterface)
{
    GraphicsStructures::Object* obj;
    if (effectInterface != 0) {
        obj = (GraphicsStructures::Object*)((char*)effectInterface - 8);
    } else {
        obj = 0;
    }
    effectInterface = obj;
    if (attachedObjects.VectorContains((GraphicsStructures::Object*&)effectInterface)) {
        attachedObjects.RemoveValue((GraphicsStructures::Object*&)effectInterface);
        unsigned int count = obj->emitters.size();
        for (unsigned int i = 0; i < count; ++i) {
            ObjectNodeEmitter* em = *obj->emitters.GetOrDefault(i);
            if (em != 0) {
                em->flag4C0 = 0;
                ((ECBase::ECDynArray<Elem12A>*)((char*)em + 0x4c4))->Clear(false);
                em->f4D4 = 0.0f;
            }
        }
    }
}
