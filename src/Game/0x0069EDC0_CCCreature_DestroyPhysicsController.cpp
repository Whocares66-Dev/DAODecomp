// Candidate for 0x0069EDC0 CCCreature::DestroyPhysicsController.

class PhysicsObject {
public:
    virtual void vf0(int flag);
};

class PhysicsController {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17(int flag);
    virtual PhysicsObject* vf18();
};

class CCCreature {
public:
    int pad0[0x770 / 4];
    PhysicsController* physicsController;  // 0x770
    void DestroyPhysicsController();
};

// FUNCTION: 0x0069EDC0
void CCCreature::DestroyPhysicsController()
{
    if (physicsController != 0)
    {
        PhysicsObject* obj = physicsController->vf18();
        if (obj != 0)
        {
            physicsController->vf17(0);
            obj->vf0(1);
        }
        physicsController->vf3();
        physicsController = 0;
    }
}
