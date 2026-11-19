// Candidate for 0x005B6810 SoundEventInstance::SetOrientationFromQuat.

namespace EclipsePrivate {
class CContent {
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
    virtual void SetVector4(void* forward);
};
}

class Quaternion {
public:
    static void RotateVector(float* out, const float* quat, const float* v);
};

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    void SetOrientationFromQuat(const float* quat_xyzw);
};

// FUNCTION: 0x005B6810
void SoundEventInstance::SetOrientationFromQuat(const float* quat_xyzw)
{
    if (content)
    {
        __declspec(align(16)) float out[4];
        __declspec(align(16)) float v[4];
        v[0] = 0.0f;
        v[1] = 1.0f;
        v[2] = 0.0f;
        Quaternion::RotateVector(out, quat_xyzw, v);
        content->SetVector4(out);
    }
}
