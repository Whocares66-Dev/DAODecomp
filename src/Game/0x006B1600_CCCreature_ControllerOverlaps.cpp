// Candidate for 0x006B1600 CCCreature::ControllerOverlaps.

#include <xmmintrin.h>

namespace std {
template<class T> class vector {
public:
    T* unk0;
    T* last;
    T* end;
    int unk12;
    vector() : last(0), end(0), unk12(0) {}
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    void push_back(T const& v);
};
}

namespace SmartData {
class Attribute {
public:
    int pad[4];
    void* Get();
};
}

namespace Graphics {
class ISceneInstance {
public:
    void* GetPhysicsScene(int unused);
};
}

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

class PhysicsScene {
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
    virtual bool Overlap(void* a, void* b, float radius, int mask, int ignoreId, void* hits);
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
    virtual Vec4* GetPosition(Vec4* out);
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
    virtual float GetRadius();
    virtual void vf26();
    virtual float GetHeight();
};

class CCCreature {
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
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual int GetArea();

    SmartData::Attribute attr4;      // 0x004
    char pad0[0x770 - 0x14];
    void* physicsController;         // 0x770
    char pad1[0x784 - 0x774];
    float controllerCenterY;         // 0x784

    bool ControllerOverlaps(void* position);
};

// FUNCTION: 0x006B1600
bool CCCreature::ControllerOverlaps(void* position)
{
    PhysicsController* ctrl = (PhysicsController*)physicsController;
    if (ctrl != 0) {
        int area = GetArea();
        Graphics::ISceneInstance* inst = 0;
        if (area != 0) inst = *(Graphics::ISceneInstance**)(area + 0x62c);
        if (inst != 0) {
            PhysicsScene* scene = (PhysicsScene*)inst->GetPhysicsScene(0);
            if (scene != 0) {
                float radius = ctrl->GetRadius();
                float height = ctrl->GetHeight();
                Vec4 a;
                Vec4 b;
                a.x = 0.0f;
                a.y = 0.0f;
                a.z = 0.0f;
                b.x = 0.0f;
                b.y = 0.0f;
                std::vector<void*> hits;
                b.z = 0.0f;
                void* attr = attr4.Get();
                hits.push_back(attr);


                if (position != 0) {
                    *(__m128*)&a = *(__m128*)position;
                    a.z = controllerCenterY + a.z;
                } else {
                    Vec4 t;
                    *(__m128*)&a = *(__m128*)ctrl->GetPosition(&t);
                }

                double half = height * 0.5;
                *(__m128*)&b = *(__m128*)&a;
                a.z = a.z + half;
                b.z = b.z - half;

                return scene->Overlap(&b, &a, radius, 0x2011134, 0, &hits);
            }
        }
    }
    return false;
}
