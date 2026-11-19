namespace Multithreading {
class TaskGroup {
public:
    TaskGroup();
    ~TaskGroup();
};
}

namespace Graphics {
class ISceneSubManager {
public:
    ISceneSubManager(int type, void* scene);
    virtual ~ISceneSubManager() throw();
    virtual void PrepareFrame();
    virtual void vf08();
    virtual void BeginUpdate(void* unused1, void* unused2);
    virtual void WaitUpdate();
    virtual void OnObjectAdded(void* object) = 0;
    virtual void vf18();
    virtual void OnObjectRemoved(void* object) = 0;
    virtual void OnObjectEvent(void* object, int kind);
private:
    int kind;
    void* scene;
};
}

namespace Animation {
class AnimSceneManagerDefault : public Graphics::ISceneSubManager {
public:
    AnimSceneManagerDefault(void* param_1);
    virtual ~AnimSceneManagerDefault();
    virtual void BeginUpdate(void* unused1, void* unused2);
    virtual void WaitUpdate();
    virtual void OnObjectAdded(void* object);
    virtual void OnObjectRemoved(void* object);
private:
    Multithreading::TaskGroup AnimSceneManagerDefault_data;
};
}

// FUNCTION: 0x0046C520
Animation::AnimSceneManagerDefault::AnimSceneManagerDefault(void* param_1)
    : Graphics::ISceneSubManager(0, param_1)
{
}
