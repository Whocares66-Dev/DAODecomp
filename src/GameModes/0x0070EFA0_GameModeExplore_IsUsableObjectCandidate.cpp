// Candidate for 0x0070EFA0 GameModeExplore::IsUsableObjectCandidate.

class Stub {
public:
    double GetFloat_0xC();
};

class Component {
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

class CandidateObject {
public:
    char pad0[0x14];
    unsigned char kind14;
    char pad15[0x70 - 0x15];
    Component comp70;
    char pad74[0x23c - 0x74];
    unsigned char flag23c;
};

class World {
public:
    static float DistanceToCamera(void* object);
};

class GameModeExplore {
public:
    static int GetPrimaryActionKind(void* object);
    static Stub s_targetRadius;
};

unsigned char IsObjectOnScreen(void* object, void* offset, int marginX, int marginY);

// FUNCTION: 0x0070EFA0
int IsUsableObjectCandidate(CandidateObject* obj)
{
    int kind = GameModeExplore::GetPrimaryActionKind(obj);
    float dist = World::DistanceToCamera(obj);
    if (kind != 0 && obj->kind14 != 6 && obj->flag23c != 0) {
        if (obj->comp70.vf27()) {
            if ((double)dist <= GameModeExplore::s_targetRadius.GetFloat_0xC()) {
                if (IsObjectOnScreen(obj, 0, 0, 0)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
