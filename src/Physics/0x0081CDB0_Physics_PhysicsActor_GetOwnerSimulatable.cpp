namespace Physics {
class IMemoryFootprint {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual int Slot3();
    virtual void Release();
};

class PhysicsActor {
public:
    int GetOwnerSimulatable();
private:
    int pad0[7];
public:
    IMemoryFootprint* memoryOwner;
    bool unk20;
};
}

// FUNCTION: 0x0081CDB0
int Physics::PhysicsActor::GetOwnerSimulatable() {
    if (!unk20 && memoryOwner != 0) {
        return memoryOwner->Slot3();
    }
    return 0;
}
