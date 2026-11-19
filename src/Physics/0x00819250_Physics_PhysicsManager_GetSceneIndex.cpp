namespace Physics {

class SceneList {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual unsigned int GetCount();
    virtual int GetHandle(unsigned int index);
};

struct SceneDesc {
    int unk0[9];
    int sceneId;
};

class PhysicsManager {
public:
    int GetSceneIndex(SceneDesc* desc);
private:
    int unk0[10];
    SceneList* scenes;
};

}

// FUNCTION: 0x00819250
int Physics::PhysicsManager::GetSceneIndex(SceneDesc* desc) {
    unsigned int i = 0;
    unsigned int n = scenes->GetCount();
    if (n > 0) {
        do {
            int id = desc->sceneId;
            if (id == scenes->GetHandle(i)) {
                return i;
            }
            ++i;
            n = scenes->GetCount();
        } while (i < n);
    }
    return -1;
}
