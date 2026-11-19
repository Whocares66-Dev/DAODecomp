#include <windows.h>

namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    int pad[2];
};
}

namespace Physics {
float* ToNxVec3(float* dst, const float* src);

class NxUserRaycastReport {
public:
    virtual void onHit(int a) = 0;
    virtual ~NxUserRaycastReport() {}
};

class RaycastReportRay : public NxUserRaycastReport {
public:
    RaycastReportRay(int hit) : hitMask(hit), unk(0) {}
    virtual void onHit(int a);
    int hitMask;
    int unk;
};

class PhysicsScene {
public:
    virtual void Step();
    virtual ~PhysicsScene();
    int mutexStorage;
    char pad1[0x1c];
    void* unk24;
    void PushFilter(int a, void* b, void* c);
    void PushFilterOps(int a, int b, int c);
    void PopFilterOps();
    void PopFilter();
    void RaycastAllRay(int p1, const float* origin, const float* dir, unsigned p4, int p5);
};
}

// FUNCTION: 0x0082E830
namespace Physics {
void PhysicsScene::RaycastAllRay(int p1, const float* origin, const float* dir, unsigned p4, int p5)
{
    Multithreading::ScopedLock lock((void*)((char*)this + 4), false);
    lock.Lock(-1);
    float a[3];
    float b[3];
    float* pb = ToNxVec3(a, dir);
    float* po = ToNxVec3(b, origin);
    float ray[6];
    ray[0] = po[0];
    ray[1] = po[1];
    ray[2] = po[2];
    ray[3] = pb[0];
    ray[4] = pb[1];
    ray[5] = pb[2];
    RaycastReportRay report(p1);
    unsigned mask[4];
    mask[0] = p4;
    mask[1] = 0;
    mask[2] = 0;
    mask[3] = 0;
    PushFilter(1, mask, mask);
    PushFilterOps(0, 0, 0);
    typedef int (__thiscall *RaycastAllFn)(void*, float*, void*, unsigned, unsigned, float, unsigned, void*);
    void** vt = *(void***)unk24;
    ((RaycastAllFn)vt[110])(unk24, ray, &report, 3, 0xffffffff, 3.4028234663852886e+38f, 0xffffffff, mask);
    PopFilterOps();
    PopFilter();
}
}
