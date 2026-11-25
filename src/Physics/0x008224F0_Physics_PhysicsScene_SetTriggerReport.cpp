#include "Physics/PhysicsScene.h"
#include "Stub.h"

namespace Physics {
class PhysicsManager {
public:
    virtual void unk0();
    virtual void unk1();
    virtual bool Lock(bool wait);
    virtual void Unlock();
    static PhysicsManager* Get();  // 0x00819550
};
}

// FUNCTION: 0x008224F0
void Physics::PhysicsScene::SetTriggerReport(int value)
{
    mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    // the handler at +4, through the folded dword setter Stub::SetDword_0x4
    ((Stub*)&triggerReport)->SetDword_0x4(value);
    PhysicsManager::Get()->Unlock();
    mutex.Unlock();
}