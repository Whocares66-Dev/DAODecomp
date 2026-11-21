#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

class Stub {
public:
    void NoOp();
};

namespace Physics {
class PhysicsScene {
public:
    void Simulate();
    void FetchResults();
    int unk0;
    Multithreading::Mutex mutex;
};

class PhysicsWorld {
public:
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    bool unk1C;
    void StepScene(PhysicsScene* scene);
};
}

// FUNCTION: 0x008370F0
void Physics::PhysicsWorld::StepScene(Physics::PhysicsScene* scene)
{
    if (scene != 0 && this->unk1C) {
        scene->mutex.Lock(-1);
        scene->Simulate();
        scene->FetchResults();
        ((Stub*)scene)->NoOp();
        scene->mutex.Unlock();
    }
}
