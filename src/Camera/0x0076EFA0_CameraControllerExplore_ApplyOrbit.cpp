#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
struct __declspec(align(16)) AlignedVector4f {
    float x;
    float y;
    float z;
    float w;
};
}

class CameraRig {
public:
    bool HasOrbit();
    bool HasLookAt();
    void StartOrbit(unsigned int id, Math::Vector4f* p, float b, float c, float d, Math::Vector4f* e);
    void StartLookAt(unsigned int objectId, Math::Vector4f* offset, Math::Vector4f* focus);
    bool SetOrbit(const Math::Vector4f* a, float b, float c, float d, const Math::Vector4f* e);
    bool SetLookAt(const Math::Vector4f* position, const Math::Vector4f* target);
    char pad0[0x3c];
    bool flag3C;
};

class CameraControllerExplore {
public:
    virtual void vf0();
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
    virtual void vf30();
    virtual Math::Vector4f* GetFocus(Math::Vector4f* out);
    void ApplyOrbit();
    CameraRig* rig;
    int pad1;
    float f0C;
    char pad2[0x1C - 0x10];
    float f1C;
    float f20;
    char pad3[0x70 - 0x24];
    Math::Vector4f focus;
    char pad4[0x188 - 0x80];
    unsigned char flag188;
};

// FUNCTION: 0x0076EFA0
void CameraControllerExplore::ApplyOrbit()
{
    Math::AlignedVector4f tmp;
    if (!rig->HasOrbit() || !rig->HasLookAt()) {
        float a = f20;
        float b = f0C;
        CameraRig* r = rig;
        float c = f1C;
        Math::Vector4f* fp = &focus;
        r->StartOrbit(0xffffffff, GetFocus((Math::Vector4f*)&tmp), c, b, a, fp);
        r = rig;
        r->StartLookAt(0xffffffff, GetFocus((Math::Vector4f*)&tmp), fp);
    }
    float a = f20;
    float b = f0C;
    CameraRig* r = rig;
    float c = f1C;
    Math::Vector4f* fp = &focus;
    r->SetOrbit(GetFocus((Math::Vector4f*)&tmp), c, b, a, fp);
    r = rig;
    r->SetLookAt(GetFocus((Math::Vector4f*)&tmp), fp);
    rig->flag3C = flag188 == 0;
}
