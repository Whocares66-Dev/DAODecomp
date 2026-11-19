namespace Physics {
class PhysicsManager {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual void unk10();
    virtual bool Shutdown();
    static PhysicsManager* Get();
};
}

class EclipseGame {
public:
    bool ShutdownPhysics();
};

// FUNCTION: 0x00401FE0
bool EclipseGame::ShutdownPhysics()
{
    return Physics::PhysicsManager::Get()->Shutdown();
}
