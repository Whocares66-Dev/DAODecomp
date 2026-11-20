#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <PhysXLoader.h>
#include <NxCooking.h>
namespace Physics {
class PhysicsAllocator : public NxUserAllocator {
public:
    virtual void* mallocDEBUG(size_t, const char*, int);
    virtual void* mallocDEBUG(size_t, const char*, int, const char*, NxMemoryType);
    virtual void* malloc(size_t);
    virtual void* malloc(size_t, NxMemoryType);
    virtual void* realloc(void*, size_t);
    virtual void free(void*);
    static PhysicsAllocator* Get();
};
inline PhysicsAllocator* PhysicsAllocator::Get() { static PhysicsAllocator s_instance; return &s_instance; }
class ErrorStream : public NxUserOutputStream {
public:
    virtual void reportError(NxErrorCode, const char*, const char*, int);
    virtual NxAssertResponse reportAssertViolation(const char*, const char*, int);
    virtual void print(const char*);
};
class GeodesicSphere;
GeodesicSphere* GetGeodesicSphere();
class PhysicsManager {
public:
    virtual ~PhysicsManager();
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*);
    virtual bool Lock(bool);
    virtual void Unlock();
    virtual bool Initialize(bool, bool);
    virtual bool Shutdown();
    virtual void CreateWorld();
    virtual void vf1C();
    virtual void CookConvexMesh();
    virtual void CookTriangleMesh();
    virtual void CookClothMesh();
    virtual void EnableDebugVisualization(float);
    virtual void DisableDebugVisualization();
    virtual void IsDebugVisualizationEnabled();
    virtual void GetDebugRenderable();
    virtual void GetNbScenes();
    virtual int GetSceneIndex(void*);
    virtual void ConnectRemoteDebugger();
    int unk4[8];
    NxFoundationSDK* foundationSdk;
    NxPhysicsSDK* physicsSdk;
    bool flag2C, flag2D;
    int unk30;
    ErrorStream es34, es38;
};
}
// FUNCTION: 0x00819420
bool Physics::PhysicsManager::Initialize(bool arg1, bool arg2)
{
    if (flag2D == true) return true;
    NxSDKCreateError result;
    NxPhysicsSDKDesc desc;
    desc.flags = 1;
    physicsSdk = NxCreatePhysicsSDK(NX_PHYSICS_SDK_VERSION, PhysicsAllocator::Get(), &es34, desc, &result);
    if (physicsSdk != 0) {
        physicsSdk->setParameter((NxParameter)1, 0.05f);
        physicsSdk->setParameter((NxParameter)0x27, 1.0f);
        physicsSdk->setParameter((NxParameter)0x43, 1.0f);
        foundationSdk = NxGetFoundationSDK();
        if (arg1) ConnectRemoteDebugger();
        if (foundationSdk != 0) {
            if (NxInitCooking(PhysicsAllocator::Get(), &es38) == true) {
                if (arg2) GetGeodesicSphere();
                flag2D = true;
                return true;
            }
        }
    }
    return false;
}


