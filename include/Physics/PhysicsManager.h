#pragma once
// Physics::PhysicsManager, read from the exe.
// Size 0xB0: the one instance is the function-local static of Get 0x00819550
// (s_instance 0x00C397E0, its init guard 0x00C39890 follows directly; the
// constructor 0x00819310 is called on it) and the 16-byte debug origin sits at
// +0xA0. Bases (RTTI): IMemoryFootprint, IPhysicsManager, then this class. One
// vftable 0x00B26A4C of 19 slots.
#include "Physics/IPhysicsManager.h"
#include "Physics/ErrorStream.h"
#include "Multithreading/Mutex.h"
#include "Math/Vector3f.h"
#include <xmmintrin.h>
#include <stddef.h>

class NxFoundationSDK;
class NxPhysicsSDK;
class NxTriangleMesh;
class NxConvexMesh;
class NxClothMesh;
namespace EC
{
class ITimer;
}

namespace Physics
{
class ClothMeshPrototype;
class MeshShapePrototype;
class ConvexShapePrototype;
}
namespace Physics
{
class MemoryStream;
class PhysicsWorld;
class PhysicsScene;

class PhysicsManager : public IPhysicsManager
{
  public:
    PhysicsManager();          // 0x00819310
    virtual ~PhysicsManager(); // slot 0, scalar deleting destructor 0x00819400,
                               // body 0x00818C00
    virtual void GetMemoryFootprint(int *total,
                                    int *other); // slot 1, 0x00818720 (ret 8)
    virtual bool Lock(bool wait);                // slot 2, 0x00818680 (ret 4): the mutex at +4
                                                 // with timeout -1 (wait) or 0
    virtual bool Unlock();                       // slot 3, 0x008186B0: the mutex's Unlock
    virtual bool Initialize(bool buildSphere,
                            bool lockAfter); // slot 4, 0x00819420 (ret 8); parameter meanings
                                             // INFERRED from their uses (arg1 -> slot 17
                                             // ConnectRemoteDebugger is tested at 0x008194F8,
                                             // arg2 -> GetGeodesicSphere at 0x00819528)
    virtual bool Shutdown();                 // slot 5, 0x00818CC0
    virtual PhysicsWorld *CreateWorld();     // slot 6, 0x00818CF0: new 0x24-byte PhysicsWorld(sdk)
    virtual EC::ITimer *GetTimer();          // slot 7, 0x004431A0 (shared stub: mov eax,[ecx+0x30]; ret),
                                             // unnamed in the library
    // slots 8-10: the exe's functions ignore this and take two stack arguments
    // (ret 8); the library lists them as static
    virtual bool CookConvexMesh(ConvexShapePrototype *src, MemoryStream *owner);   // slot 8, 0x00819680
    virtual bool CookTriangleMesh(MeshShapePrototype *src, MemoryStream *owner); // slot 9, 0x008195C0
    virtual bool CookClothMesh(ClothMeshPrototype *src, MemoryStream *owner);    // slot 10, 0x008196F0
    virtual void EnableDebugVisualization(float value);    // slot 11, 0x00818E40 (ret 4): sets +0x80 and +0x84
    virtual void DisableDebugVisualization();              // slot 12, 0x00818E90
    virtual bool IsDebugVisualizationEnabled();            // slot 13, 0x00818C90: the byte at +0x80
    virtual void GetDebugRenderable(int index, unsigned int *count, Vector3f **vertices,
                                    unsigned int **colors);  // slot 14, 0x00818F20 (ret 0x10; the first argument is a
                                                             // scene index handed to the SDK's getScene)
    virtual unsigned int GetNbScenes();                      // slot 15, 0x00818F10: tail call through
                                                             // the SDK object at +0x28
    virtual int GetSceneIndex(PhysicsScene *scene);          // slot 16, 0x00819250
    virtual void ConnectRemoteDebugger();                    // slot 17, 0x008186F0
    virtual void SetDebugRenderOrigin(const __m128 *origin); // slot 18, 0x00818CA0 (ret 4): movaps into +0xA0

    static PhysicsManager *Get(); // 0x00819550 (cdecl)
    // non-virtual: tail calls through the SDK object's vftable (slots 0x24, 0x4C,
    // 0x58, 0x20, 0x48, 0x54)
    void ReleaseTriangleMesh(NxTriangleMesh *mesh);   // 0x008186C0
    void ReleaseConvexMesh(NxConvexMesh *mesh);       // 0x008186D0
    void ReleaseClothMesh(NxClothMesh *mesh);         // 0x008186E0
    NxTriangleMesh *CreateTriangleMesh(MemoryStream *stream); // 0x00818D60
    NxConvexMesh *CreateConvexMesh(MemoryStream *stream);     // 0x00818DC0
    NxClothMesh *CreateClothMesh(MemoryStream *streamHolder); // 0x00818E20

    Multithreading::Mutex mutex;    // +0x04 (constructor 0x004CB280 with 1, 7), 0x20 bytes
    NxFoundationSDK *foundationSdk; // +0x24: set to NxGetFoundationSDK() in Initialize
                                    // (0x008194FD), zero in the constructor
    NxPhysicsSDK *sdk;              // +0x28 (Initialize stores the 0xADA338 call's result; the
                                    // Release*/Create* members call through its vftable)
    bool shutDown;                  // +0x2C (Shutdown sets it)
    bool initialized;               // +0x2D (Initialize sets it, Shutdown clears it)
    char pad_002E[0x2];             // +0x2E
    EC::ITimer *timer;              // +0x30 (new 0x20-byte ITimer in the constructor;
                                    // destroyed through slot 0 in the destructor)
    ErrorStream errorStream;        // +0x34 (the constructor stores the ErrorStream
                                    // vftable 0x00B26900; the destructor puts back
                                    // NxUserOutputStream's 0x00B268BC)
    ErrorStream outputStream;       // +0x38 (the same pair of stores; Initialize passes its
                                    // address with the allocator to the 0xADA310 call)
    char pad_003C[0x44];            // +0x3C..+0x7F: nothing proven
    bool debugVisualization;        // +0x80
    float debugScale;               // +0x84
    unsigned int debug88;           // +0x88 (zeroed by the constructor; GetDebugRenderable
                                    // compares and fills +0x88..+0x90)
    Vector3f *debug8C;              // +0x8C (freed with operator delete by the destructor)
    unsigned int *debug90;          // +0x90 (freed with operator delete by the destructor)
    char pad_0094[0xC];             // +0x94..+0x9F: nothing proven
    Vector3f debugRenderOrigin;     // +0xA0 (aligned movaps in slot 18; Vector3f()
                                    // zeroes its x, y, z)
};
} // namespace Physics

typedef char Physics__PhysicsManager_off_mutex[offsetof(Physics::PhysicsManager, mutex) == 0x4 ? 1 : -1];
typedef char Physics__PhysicsManager_off_sdk[offsetof(Physics::PhysicsManager, sdk) == 0x28 ? 1 : -1];
typedef char Physics__PhysicsManager_off_timer[offsetof(Physics::PhysicsManager, timer) == 0x30 ? 1 : -1];
typedef char Physics__PhysicsManager_off_errorStream[offsetof(Physics::PhysicsManager, errorStream) == 0x34 ? 1 : -1];
typedef char Physics__PhysicsManager_off_outputStream[offsetof(Physics::PhysicsManager, outputStream) == 0x38 ? 1 : -1];
typedef char
    Physics__PhysicsManager_off_debugVisualization[offsetof(Physics::PhysicsManager, debugVisualization) == 0x80 ? 1
                                                                                                                 : -1];
typedef char Physics__PhysicsManager_off_debugRenderOrigin[offsetof(Physics::PhysicsManager, debugRenderOrigin) == 0xA0
                                                               ? 1
                                                               : -1];
typedef char Physics__PhysicsManager_size[sizeof(Physics::PhysicsManager) == 0xB0 ? 1 : -1];
