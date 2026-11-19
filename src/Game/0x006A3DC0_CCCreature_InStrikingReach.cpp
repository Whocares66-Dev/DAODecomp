// Candidate for 0x006A3DC0 CCCreature::InStrikingReach.

#include <math.h>
#include <xmmintrin.h>

__declspec(align(16)) struct Vec4A {
    float x;
    float y;
    float z;
    float w;
};

class CCObject {
public:
    static float PersonalSpaces(int* param_1, int* param_2);
};

class ShapeObj {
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
    virtual void vf29(void* out, void* pos);
    int pad0[4];                 // 0x04 - 0x13
    unsigned char kind;          // 0x14
};

class CCCreature {
public:
    int pad0[0x120 / 4];
    float position[4];           // 0x120

    bool InStrikingReach(ShapeObj* param_1);
};

// FUNCTION: 0x006A3DC0
bool CCCreature::InStrikingReach(ShapeObj* param_1)
{
    bool result = true;
    if (param_1->kind == 6)
    {
        float reach = (float)(CCObject::PersonalSpaces((int*)this, (int*)param_1) + 1.2000000476837158);
        Vec4A out;
        param_1->vf29(&out, position);
        *(__m128*)&out = _mm_sub_ps(*(__m128*)position, *(__m128*)&out);
        float zero = 0.0f;
        float d = out.y * out.y + out.x * out.x + zero * zero;
        d = sqrtf(d);
        if (d > (float)(reach + 1.0))
        {
            result = false;
        }
    }
    return result;
}
