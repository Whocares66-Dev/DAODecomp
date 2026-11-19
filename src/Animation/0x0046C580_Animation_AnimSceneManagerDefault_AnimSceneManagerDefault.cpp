namespace Multithreading {
class TaskGroup {
public:
    ~TaskGroup();
};
}

namespace Graphics {
class ISceneSubManager {
public:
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
class AnimSceneManagerDefault : public Graphics::ISceneSubManager, public Multithreading::TaskGroup {
public:
    virtual ~AnimSceneManagerDefault();
    virtual void BeginUpdate(void* unused1, void* unused2);
    virtual void WaitUpdate();
    virtual void OnObjectAdded(void* object);
    virtual void OnObjectRemoved(void* object);
};
}

// FUNCTION: 0x0046C580
Animation::AnimSceneManagerDefault::~AnimSceneManagerDefault()
{
}
