void operator_delete(void* p);

namespace Multithreading {
class Mutex {
public:
    bool Lock(int timeout);
    bool Unlock();
    ~Mutex();
    int pad[11];
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
};
}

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
private:
    Multithreading::Mutex IMemoryFootprint_data;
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

