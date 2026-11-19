namespace Core {
template <class T>
struct Vector {
    T* data;
    int count;
    int cap;
    void VectorRemoveValue(T* value);
};
}

namespace Physics {
void __cdecl DestroyShapeUserRecord(void* shape);
void __cdecl DestroyActorUserRecord(void* actor);
}

class SceneContext {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void ReleaseActor(void* actor);
};

class NxActor {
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
    virtual unsigned int GetShapeCount();
    virtual void** GetShapes();
};

namespace Physics {
class PhysicsScene {
public:
    char pad0[0x24];
    SceneContext* unk24;
    char pad1[0xe4 - 0x28];
    Core::Vector<void*> nxActors;
    void ReleaseNxActor(void* nxActor);
};

// FUNCTION: 0x00823D20
void PhysicsScene::ReleaseNxActor(void* nxActor)
{
    NxActor* actor = (NxActor*)nxActor;
    if (actor != 0) {
        nxActors.VectorRemoveValue(&nxActor);
        unsigned int count = actor->GetShapeCount();
        void** shapes = actor->GetShapes();
        unsigned int i = 0;
        if (count > 0) {
            do {
                DestroyShapeUserRecord(shapes[i]);
                i = i + 1;
            } while (i < count);
        }
        DestroyActorUserRecord(actor);
        unk24->ReleaseActor(actor);
    }
}
}
