namespace Physics {
class SceneSet {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual int GetNbScenes();
};

class PhysicsManager {
public:
    int GetNbScenes();
private:
    int pad0[10];
    SceneSet* sceneSet;
};
}

// FUNCTION: 0x00818F10
int Physics::PhysicsManager::GetNbScenes() {
    return sceneSet->GetNbScenes();
}
