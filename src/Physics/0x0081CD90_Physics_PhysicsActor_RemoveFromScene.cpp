namespace Physics {
class IMemoryFootprint {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6(void* owner);
};

class PhysicsActor {
public:
    void RemoveFromScene();
private:
    int pad0;
    IMemoryFootprint* memoryFootprint;
};
}

// FUNCTION: 0x0081CD90
void Physics::PhysicsActor::RemoveFromScene() {
    if (memoryFootprint != 0) {
        memoryFootprint->vfunc6(this);
        memoryFootprint = 0;
    }
}
