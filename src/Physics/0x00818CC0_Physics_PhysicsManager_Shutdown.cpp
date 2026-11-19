#include <windows.h>

__declspec(dllimport) void NxCloseCooking();

namespace Physics {
class CookingInterface {
public:
    virtual void vfunction0();
    virtual void vfunction1();
};

class PhysicsManager {
public:
    virtual void vfunction0();
    bool Shutdown();
private:
    int pad0[9];
    CookingInterface* cooking;
    bool flag2C;
    bool flag2D;
};
}

// FUNCTION: 0x00818CC0
bool Physics::PhysicsManager::Shutdown() {
    CookingInterface* c = cooking;
    flag2D = false;
    if (c != 0) {
        c->vfunction1();
        NxCloseCooking();
    }
    flag2C = true;
    return flag2C;
}
