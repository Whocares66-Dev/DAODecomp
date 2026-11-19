namespace Physics {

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
    virtual int* GetRegistrySlot();
};

class IPhysicsControllerBox {
public:
    virtual ~IPhysicsControllerBox();
};

class PhysicsControllerBox : public IPhysicsControllerBox {
public:
    int unk4;
    PhysicsScene* unk8;
    bool unk0C;
    bool unk0D;
    bool unk0E;
    bool unk0F;
    PhysicsControllerBox(int a, PhysicsScene* scene);
    virtual ~PhysicsControllerBox();
    virtual void vf08();
    virtual void GetMemoryFootprint(int* a, int* b);
};

}

// FUNCTION: 0x008381A0
Physics::PhysicsControllerBox::PhysicsControllerBox(int a, Physics::PhysicsScene* scene) : unk4(a), unk8(scene), unk0C(true), unk0D(false), unk0E(false), unk0F(true)
{
    *scene->GetRegistrySlot() = (int)this;
}
