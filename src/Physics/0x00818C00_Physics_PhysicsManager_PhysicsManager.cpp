#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
void operator_delete(void* p);

inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}

namespace Physics {
class PhysicsDebugSettings {
public:
    virtual ~PhysicsDebugSettings();
};

class NxUserOutputStream {
public:
    virtual void reportError();
    ~NxUserOutputStream() {}
};

class ErrorStream : public NxUserOutputStream {
public:
    ~ErrorStream() {}
};

class IPhysicsManager {
public:
};

class PhysicsManager : public Graphics::IMemoryFootprint {
public:
    virtual ~PhysicsManager();
    virtual void GetMemoryFootprint(int*, int*);
private:
    Multithreading::Mutex IMemoryFootprint_data;
    int pad24[3];
    PhysicsDebugSettings* unk30;
    ErrorStream nxA;
    ErrorStream nxB;
    int unk3C[20];
    void* unk8C;
    void* unk90;
};
}

// FUNCTION: 0x00818C00
Physics::PhysicsManager::~PhysicsManager() {
    delete unk30;
    void* p = unk8C;
    operator_delete(p);
    operator_delete(unk90);
}

