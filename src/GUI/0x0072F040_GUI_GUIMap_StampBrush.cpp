// Candidate for 0x0072F040 GUI::GUIMap::StampBrush.

namespace Math {
class Matrix4x4f {
public:
    static void* FromQuaternionTranslationScale(void* out, void* q, void* translation, void* scale);
};
}

class Quaternion {
public:
    static void FromYawPitchRoll(void* out, float yaw, float pitch, float roll);
};

void __cdecl srand(unsigned int seed);
int __cdecl rand();

namespace Stub {
class VirtualObj {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void Slot2(int a, int b, int c);
};
}

__declspec(align(16)) struct Vec3 {
    float x, y, z;
};

struct Quat {
    float x, y, z, w;
};

namespace GUI {
class GUIMap {
public:
    char pad0[0xc0];
    bool maskActive;
    char pad1[3];
    float brushScale;
    char pad2[0xd4 - 0xc8];
    int unkD4;
    void* unkD8;
    char pad3[0xe4 - 0xdc];
    int unkE4;
    void StampBrush(float* pos);
};
}

// FUNCTION: 0x0072F040
void GUI::GUIMap::StampBrush(float* pos)
{
    if (maskActive) {
        Quat q;
        Vec3 scale;
        scale.x = brushScale;
        scale.y = brushScale;
        scale.z = 0.0f;
        float seed = pos[0] * 10.0 + pos[1];
        srand(*(unsigned int*)&seed);
        Quaternion::FromYawPitchRoll(&q, (float)(rand() % 0x168), 0.0f, 0.0f);
        Math::Matrix4x4f::FromQuaternionTranslationScale((void*)(unkE4 + 0x80), &q, pos, &scale);
        ((Stub::VirtualObj*)unkD8)->Slot2(unkD4, unkE4, 1);
    }
}
