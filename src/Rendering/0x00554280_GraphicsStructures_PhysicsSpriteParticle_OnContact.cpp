#include <math.h>
#include <xmmintrin.h>

struct __declspec(align(16)) Vec4 {
    float x;
    float y;
    float z;
    float w;
};

class Vector3 {
public:
    float x;
    float y;
    float z;
    void* CopyXYZ(void* src);
    static void Normalized(Vector3* __restrict out, const Vector3* v);
};

class __declspec(align(16)) Quaternion {
public:
    float x;
    float y;
    float z;
    float w;
    Quaternion* FromAxisAngle(const float* axis, float angle);
    static Vec4* RotateVector(Vec4* out, const Quaternion* q, const Vec4* v);
};

namespace GraphicsStructures {

class PhysicsSpriteParticle {
public:
    void OnContact(void* contactPoint, void* contactNormal);
    void ReleasePhysicsActor();
    Vec4 pos;                 // +0x00
    int pad1[12];             // +0x10..0x3F
    Vec4 A;                   // +0x40
    Vec4 B;                   // +0x50
    Vec4 rot;                 // +0x60
    int pad2;                 // +0x70
    unsigned char pad3;       // +0x74
    unsigned char flag75;     // +0x75
    unsigned short pad4[5];   // +0x76..0x7F
    void* actor;              // +0x80
    void* physicsScene;       // +0x84
};

}

// FUNCTION: 0x00554280
void GraphicsStructures::PhysicsSpriteParticle::OnContact(void* contactPoint, void* contactNormal)
{
    flag75 = 1;
    Vec4* puVar2 = &B;
    Vec4* puVar1 = &A;
    struct { Vector3 c; float pad; Vec4 m; } temps;

    temps.c.x = puVar1->y * puVar2->z - puVar1->z * puVar2->y;
    temps.c.y = ((volatile Vec4*)puVar1)->z * puVar2->x - puVar1->x * puVar2->z;
    temps.c.z = ((volatile Vec4*)puVar2)->y * puVar1->x - ((volatile Vec4*)puVar1)->y * puVar2->x;
    float* pn = (float*)((Vector3*)&temps.m)->CopyXYZ(contactNormal);
    Vec4 nrm;
    nrm.x = -pn[0];
    nrm.y = -pn[1];
    nrm.z = -pn[2];

    temps.m.x = temps.c.y * nrm.z - temps.c.z * nrm.y;
    temps.m.y = nrm.x * temps.c.z - temps.c.x * nrm.z;
    temps.m.z = nrm.y * temps.c.x - temps.c.y * nrm.x;
    Vec4 axis;
    Vector3::Normalized((Vector3*)&axis, (Vector3*)&temps.m);
    float d = nrm.y * temps.c.y + nrm.x * temps.c.x + nrm.z * temps.c.z;
    float angle = (float)acos((double)d);
    Quaternion q;
    q.FromAxisAngle(&axis.x, angle);
    *(__m128*)&rot = *(__m128*)&nrm;
    Vec4* r = Quaternion::RotateVector(&temps.m, &q, puVar1);
    *(__m128*)puVar1 = *(__m128*)r;
    r = Quaternion::RotateVector(&temps.m, &q, puVar2);
    *(__m128*)puVar2 = *(__m128*)r;
    temps.c.CopyXYZ(contactPoint);
    temps.m.x = nrm.x * 0.009999999776482582;
    temps.m.y = nrm.y * 0.009999999776482582;
    temps.m.z = nrm.z * 0.009999999776482582;
    *(__m128*)&pos = _mm_add_ps(*(__m128*)&temps.c, *(__m128*)&temps.m);
    if (actor != 0) {
        ReleasePhysicsActor();
    }
}



