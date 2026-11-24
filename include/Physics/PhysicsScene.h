#pragma once
// Physics::PhysicsScene, as its users call it: one definition for ISceneInstance.h and PhysicsObject.h (each had its
// own view). Slots are unnamed until their functions are matched; vf78 and vf94 return a byte their callers test.
// +0x24: the PhysX scene (PhysicsObject.h's cloth code reads it).
class NxScene;
class NxCloth;
namespace Physics {
class PhysicsActor;
class PhysicsCloth;
#define DAO_PHYSICS_OBJECT_SCENE_DECLARED
class PhysicsScene {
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
    virtual bool vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual bool vf94();
    char pad4[0x20];
    union { void* sceneObject; NxScene* nxScene; };
    void SetClothParameter(NxCloth*, float, int);
    void QueueObjectRelease(void*);
    void QueueObjectRelease(PhysicsActor*);
    void QueueClothRelease(PhysicsCloth*);
};
}
