#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
namespace GraphicsStructures {
class Object {
public:
    bool GetSoundMaterial(int* outMaterial);
};
}

class ShapeHolder {
public:
    virtual void vf00();
    virtual GraphicsStructures::Object* GetSoundObject();
};

class ActorComponent {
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
    virtual ShapeHolder* GetShapeHolder();
};

class ActorHolder {
public:
    int unk0;
    ActorComponent* component;
    int unk8;
    int soundMaterial;
};

class PhysicsObject {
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
    virtual short vf58();
    ActorHolder* holder;
};

class Physics {
public:
    static int __cdecl GetActorSoundMaterial(NxActor* actor);
};

// FUNCTION: 0x0081C4F0
int __cdecl Physics::GetActorSoundMaterial(NxActor* actor) {
    if (actor && actor->userData) {
        if (actor->getGroup() != 4) {
            ActorHolder* h = (ActorHolder*)actor->userData;
            if (h->component) {
                int result = 0;
                ShapeHolder* sh = h->component->GetShapeHolder();
                if (sh) {
                    GraphicsStructures::Object* o = sh->GetSoundObject();
                    if (o) o->GetSoundMaterial(&result);
                }
                return result;
            }
            return h->soundMaterial;
        }
    }
    return 0;
}
