namespace Physics {
class IMemoryFootprint {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Release();
};

class PhysicsActor {
public:
    void ReleaseOwner();
private:
    int pad0[7];
public:
    IMemoryFootprint* memoryOwner;
};
}

// FUNCTION: 0x0081CD70
void Physics::PhysicsActor::ReleaseOwner() {
    if (memoryOwner != 0) {
        memoryOwner->Release();
        memoryOwner = 0;
    }
}
