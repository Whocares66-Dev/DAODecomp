namespace Multithreading {
class Mutex {
public:
    bool Lock(int timeout);
    bool Unlock();
};
}

class Stub {
public:
    void SetDword_0x4(int value);
};

namespace Physics {
class PhysicsManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Lock(bool wait);
    virtual void Unlock();
    static PhysicsManager* Get();
};

class PhysicsScene {
public:
    char pad0[4];
    Multithreading::Mutex mutex;   // +0x04
    char pad1[0xC4 - 5];
    Stub triggerReport;  // +0xC4
    void SetTriggerReport(int value);
};
}

// FUNCTION: 0x008224F0
namespace Physics {
void PhysicsScene::SetTriggerReport(int value)
{
    mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    triggerReport.SetDword_0x4(value);
    PhysicsManager::Get()->Unlock();
    mutex.Unlock();
}
}
