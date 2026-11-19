namespace Physics {
class IScene {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
};
}

namespace Graphics {
class ISceneInstance {
public:
    int pad0[0x32];
    void* physicsManager;   // +0xC8
    void* physicsScene;     // +0xCC
    void CreatePhysicsScene();
    void SetPhysicsSimulationEnabled(bool enable);
};
}

// FUNCTION: 0x00537DB0
void Graphics::ISceneInstance::SetPhysicsSimulationEnabled(bool enable)
{
    if (enable) {
        if (physicsManager == 0 && physicsScene == 0) {
            CreatePhysicsScene();
        }
        ((Physics::IScene*)physicsScene)->Slot21();
        return;
    }
    if (physicsScene != 0) {
        ((Physics::IScene*)physicsScene)->Slot22();
    }
}
