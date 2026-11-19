namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
private:
    int pad[2];
};
}

namespace Physics {
float* __cdecl ToNxVec3(float* dst, const float* src);

class SceneContext;

class PhysicsScene {
public:
    char pad0[0x24];
    SceneContext* unk24;
    bool RaycastAnyRay(const float* origin, const float* dir, unsigned int hitMask, bool flag);
};

// FUNCTION: 0x008212F0
bool PhysicsScene::RaycastAnyRay(const float* origin, const float* dir, unsigned int hitMask, bool flag)
{
    float dirN[3];
    float originN[3];
    Multithreading::ScopedLock lock((char*)this + 4, false);
    lock.Lock(-1);
    float* d = ToNxVec3(dirN, dir);
    float* o = ToNxVec3(originN, origin);
    float ray[6];
    ray[0] = o[0];
    ray[1] = o[1];
    ray[2] = o[2];
    ray[3] = d[0];
    ray[4] = d[1];
    ray[5] = d[2];
    unsigned int hit[4];
    hit[0] = hitMask;
    hit[1] = 0;
    hit[2] = 0;
    hit[3] = 0;
    if (flag) {
        typedef bool (__thiscall *Fn5)(void*, float*, int, int, float, unsigned int*);
        return ((Fn5)(*(void***)unk24)[0x1ac / 4])(unk24, ray, 3, -1, 3.4028234663852886e+38f, hit);
    }
    typedef bool (__thiscall *Fn6)(void*, float*, int, int, float, unsigned int*, int);
    return ((Fn6)(*(void***)unk24)[0x1b0 / 4])(unk24, ray, 3, -1, 3.4028234663852886e+38f, hit, 0);
}
}
