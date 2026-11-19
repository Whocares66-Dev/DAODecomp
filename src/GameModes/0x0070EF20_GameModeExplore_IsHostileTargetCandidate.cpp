// Candidate for 0x0070EF20 GameModeExplore::IsHostileTargetCandidate. Check: python tools/daocheck.py <this file>

class Stub {
public:
    double GetFloat_0xC();
};

class AttackTargetHolder {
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
    virtual unsigned char vf27();
};

class World {
public:
    static float __cdecl DistanceToCamera(void* object);
};

unsigned char __cdecl IsObjectOnScreen(void* object, void* offset, int marginX, int marginY);

class GameModeExplore {
public:
    static int __cdecl GetPrimaryActionKind(void* object);
    static Stub s_targetRadius;
    static int __cdecl IsHostileTargetCandidate(void* object);
};

class GameModeObject {
public:
    char pad0[0x70];
    AttackTargetHolder unk70;
    char pad74[0x23c - 0x74];
    unsigned char unk23c;
};

// FUNCTION: 0x0070EF20
int __cdecl GameModeExplore::IsHostileTargetCandidate(void* object)
{
    int kind = GetPrimaryActionKind(object);
    const float dist = World::DistanceToCamera(object);
    if (kind != 0 && ((GameModeObject*)object)->unk23c != 0) {
        if (((GameModeObject*)object)->unk70.vf27()) {
            double d = dist;
            double radius = s_targetRadius.GetFloat_0xC();
            if (d <= radius) {
                if (IsObjectOnScreen(object, 0, 0, 0)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
