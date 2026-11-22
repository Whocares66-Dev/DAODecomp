#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "EC/ITimer.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}


namespace Physics {
class PhysicsDebugSettings {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void SetDebugValue(int id, float value);
};

class ErrorStream {
public:
    ErrorStream() {}
    ~ErrorStream() {}
    virtual void reportError();
};

class DebugVis {
public:
    DebugVis() {
        debugValue = -1.0f;
        debugEnabled = false;
    }
    bool debugEnabled;
    float debugValue;
};

class Vec3 {
public:
    Vec3() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
    float x, y, z;
};

class IPhysicsManager {
public:
    virtual ~IPhysicsManager();
    virtual void GetMemoryFootprint(unsigned int* amount, unsigned int* second);
};

class PhysicsManager : public IPhysicsManager {
public:
    PhysicsManager();
    virtual ~PhysicsManager();
    virtual void GetMemoryFootprint(unsigned int* amount, unsigned int* second);
    virtual bool Lock(bool wait);
    virtual void Unlock();
    virtual void Initialize();
    virtual void Shutdown();
    virtual void CreateWorld();
    virtual void vf1C();
    virtual void CookConvexMesh();
    virtual void CookTriangleMesh();
    virtual void CookClothMesh();
    virtual void EnableDebugVisualization(float value);
    virtual void DisableDebugVisualization();
private:
    Multithreading::Mutex IMemoryFootprint_data;
    int unk24;
    PhysicsDebugSettings* debugSettings;
    bool unk2C;
    bool unk2D;
    EC::ITimer* timer;
    ErrorStream es34;
    ErrorStream es38;
    int pad3C[17];
    DebugVis debugVis;
    int unk88;
    void* unk8C;
    void* unk90;
    int pad94[3];
    Vec3 debugRenderOrigin;
};
}

// FUNCTION: 0x00819310
Physics::PhysicsManager::PhysicsManager()
    : IMemoryFootprint_data(true, 7)
    , unk24(0)
    , debugSettings(0)
    , unk2C(false)
    , unk2D(false)
    , unk88(0)
    , unk8C(0)
    , unk90(0)
{
    timer = new EC::ITimer();
    typedef double (__thiscall *UpdateMethod)(EC::ITimer*, float);
    UpdateMethod* methods = *reinterpret_cast<UpdateMethod**>(timer);
    methods[1](timer, 0.0f);
}
