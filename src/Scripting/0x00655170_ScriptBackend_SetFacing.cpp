class Vector3;
class MovementController;

class CCSubObject {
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
    virtual bool IsActive();
};

class CCObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* ReturnZero_10();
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
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void SetFacingAngle(float angle);
    int pad0[0x70 / 4 - 1];
    CCSubObject sub;
    void SetOrientation(const void* v);
};

class Vector3 {
public:
    static float __cdecl ToAngle(Vector3* v);
};

class MovementController {
public:
    void SetDesiredFacing(Vector3* v);
};

// FUNCTION: 0x00655170
void __cdecl SetFacing(CCObject* param_1, Vector3* param_2)
{
    if (!param_1->sub.IsActive()) {
        param_1->SetOrientation(param_2);
        return;
    }
    void* pvVar3 = param_1->ReturnZero_10();
    if (pvVar3 != 0) {
        ((MovementController*)((char*)pvVar3 + 0xa30))->SetDesiredFacing(param_2);
        return;
    }
    int* vt = *(int**)param_1;
    ((void (__thiscall*)(CCObject*, float))vt[30])(param_1, Vector3::ToAngle(param_2));
}
