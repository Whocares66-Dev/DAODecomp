namespace Graphics {
class ISceneInstance {
public:
    void AddObject(void* object, int flag);
};
}

class AnimModelLods {
public:
    char pad0[4];
    void* currentModel;
};

class AnimBase {
public:
    virtual ~AnimBase();
    virtual void AddToScene(void* scene);

    char pad0[0x10];                       // +0x04 .. +0x13
    Graphics::ISceneInstance* sceneInstance; // +0x14
    AnimModelLods* modelLods;              // +0x18
};

// FUNCTION: 0x00A5CB70
void AnimBase::AddToScene(void* scene)
{
    if (scene != 0) {
        sceneInstance = (Graphics::ISceneInstance*)scene;
        void* model = modelLods->currentModel;
        if (model != 0) {
            sceneInstance->AddObject(model, 1);
        }
    }
}
