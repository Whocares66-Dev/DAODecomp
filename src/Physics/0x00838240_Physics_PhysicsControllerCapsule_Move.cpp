namespace Physics {

struct Vec3 {
    float x, y, z;
};

struct FilterData {
    unsigned int a, b, c, d;
};

class PhysicsScene {
public:
    void PushFilter(int a, unsigned int* p, unsigned int* q);
    void PushFilterOps(int a, int b, int c);
    void PopFilter();
    void PopFilterOps();
};

class IPhysicsControllerShape {
public:
    virtual void vf00();
    virtual void vf04(float* v, unsigned int a, float b, unsigned char* flags, float c, unsigned int* d);
};

class PhysicsControllerCapsule {
public:
    virtual void vf00() {}
    void Move(float* p, unsigned int a2, float a3, unsigned char* a4, float a5, unsigned int* a6);
    PhysicsScene* scene;              // +0x04
    IPhysicsControllerShape* shape;   // +0x08
    unsigned char flag0C;             // +0x0C
    unsigned char flag0D;             // +0x0D
    unsigned char flag0E;             // +0x0E
    unsigned char flag0F;             // +0x0F
};

float* __cdecl ToNxVec3(float* dst, const float* src);
}

// FUNCTION: 0x00838240
void Physics::PhysicsControllerCapsule::Move(float* p, unsigned int a2, float a3, unsigned char* a4, float a5, unsigned int* a6)
{
    if (flag0F != 0) {
        Vec3 tmp;
        FilterData f;
        if (a6 != 0) {
            f.a = *a6;
        } else {
            f.a = 0;
        }
        f.b = 0;
        f.c = 0;
        f.d = 0;
        scene->PushFilter(1, &f.a, &f.a);
        scene->PushFilterOps(0, 0, 0);
        shape->vf04(ToNxVec3((float*)&tmp, p), a2, a3, a4, a5, &f.a);
        flag0C = (*a4 >> 2) & 1;
        flag0D = *a4 & 1;
        flag0E = (*a4 >> 1) & 1;
        scene->PopFilter();
        scene->PopFilterOps();
    }
}
