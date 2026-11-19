class PhysicsActor;

class PhysicsScene {
public:
    virtual void vf00(int flags);
    virtual void* vf04(void* position, void* node);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14(PhysicsActor* actor);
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
    virtual bool vf94();
};

namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    int pad0[8];
    int position[4];
    char pad1[0xE0 - 0x30];
    PhysicsScene* physicsScene;
    PhysicsActor* physicsActor;
    void CreatePhysicsActor();
    bool AttachToPhysicsScene(void* scene);
};
}

// FUNCTION: 0x00531E90
bool GraphicsStructures::SpeedTreeInstance::AttachToPhysicsScene(void* scene)
{
    if (scene == 0) {
        return false;
    }
    PhysicsScene* s = (PhysicsScene*)scene;
    if (s->vf94()) {
        return false;
    }
    void* newScene = s->vf04(position, this);
    if (physicsScene != 0) {
        if (physicsActor != 0) {
            physicsScene->vf14(physicsActor);
        }
        if (physicsScene != 0) {
            physicsScene->vf00(1);
        }
        physicsScene = 0;
    }
    physicsScene = (PhysicsScene*)newScene;
    CreatePhysicsActor();
    return true;
}
