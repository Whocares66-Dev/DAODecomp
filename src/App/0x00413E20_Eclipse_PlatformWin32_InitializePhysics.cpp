namespace Physics {
class PhysicsManager {
public:
    virtual ~PhysicsManager();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void Initialize(int a, int b);
    static PhysicsManager* Get();
};
}

namespace Eclipse {
class PlatformWin32 {
public:
    virtual void InitializePhysics();
};
}

// FUNCTION: 0x00413E20
void Eclipse::PlatformWin32::InitializePhysics()
{
    Physics::PhysicsManager::Get()->Initialize(1, 1);
}
