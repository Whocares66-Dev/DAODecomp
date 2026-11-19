// Candidate for 0x006B2220 CCCreature::SyncPositionFromController.

struct Vector3 {
    float x;
    float y;
    float z;
    static bool NotEquals(const Vector3* a, const Vector3* b);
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
    virtual void vf8(Vector3* out);
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual bool vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual float vf27();
};

class CCObject {
public:
    void SetPosition(void* position, bool force);
};

class CCCreature : public CCObject {
public:
    char pad0[0x120];
    float position[4];            // 0x120
    char pad1[0x420 - 0x130];
    unsigned char field420;       // 0x420
    char pad2[0x770 - 0x421];
    PhysicsController* physicsController;  // 0x770
    char pad3[0x780 - 0x774];
    float controllerHeight;       // 0x780
    float controllerCenterY;      // 0x784
    void SnapToGround(bool skipOverlapTest);
    void SyncPositionFromController();
};

// FUNCTION: 0x006B2220
void CCCreature::SyncPositionFromController()
{
    if (physicsController != 0 && field420 == 0)
    {
        __declspec(align(16)) Vector3 p;
        physicsController->vf8(&p);
        p.z = p.z - controllerCenterY;
        if (controllerHeight != -1.0f)
        {
            double h = (double)controllerHeight;
            p.z = (float)((h - physicsController->vf27()) * 0.5 + p.z);
        }
        if (!physicsController->vf14())
        {
            Vector3 t;
            t.x = p.x;
            t.y = p.y;
            t.z = position[2];
            SetPosition(&t, false);
            SnapToGround(false);
            return;
        }
        if (Vector3::NotEquals(&p, (const Vector3*)&position[0]))
        {
            SetPosition(&p, false);
        }
    }
}
