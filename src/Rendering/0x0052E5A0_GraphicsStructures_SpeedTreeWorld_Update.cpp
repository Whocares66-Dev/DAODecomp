#include <windows.h>

extern float g_debugSpeedTreeWorldTime;

struct Vec3 {
    float x, y, z;
};

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

class CSpeedTreeRT {
public:
    static void GetCamera(Vec3* pos, Vec3* dir);
};

class IWindWorld {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C(float t, Vec4* v, int a, int b);
};

namespace GraphicsStructures {

class SpeedTreeWorld {
public:
    void Update();

    int unk0;
    IWindWorld* windWorld;   // +0x04
    float unk8;              // +0x08
    char pad0[0x4];
};

// FUNCTION: 0x0052E5A0
void SpeedTreeWorld::Update()
{
    float now = g_debugSpeedTreeWorldTime;
    volatile float diff = now - unk8;
    if (diff > 0.001f && windWorld != 0) {
        Vec3 pos;
        Vec3 dir;
        CSpeedTreeRT::GetCamera(&pos, &dir);
        Vec4 v;
        v.x = pos.x;
        v.y = pos.y;
        v.z = pos.z;
        windWorld->vf0C(now, &v, 1, 1);
        unk8 = now;
    }
}

}
