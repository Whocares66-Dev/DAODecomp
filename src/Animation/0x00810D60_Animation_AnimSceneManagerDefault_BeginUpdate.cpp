namespace Multithreading {
class TaskGroup {
public:
    virtual ~TaskGroup();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual unsigned int GetTaskCount();
    void Begin();
    int pad4[5];
    bool flag18;
    bool flag19;
};

class ThreadManager {
public:
    bool QueueTask(void* waiter, void* task);
    static ThreadManager* Get();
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

// FUNCTION: 0x00810D60
void Animation::AnimSceneManagerDefault::BeginUpdate(void* unused1, void* unused2)
{
    Multithreading::TaskGroup* g = &AnimSceneManagerDefault_data;
    g->Begin();
    if (g->GetTaskCount() > 0) {
        g->flag19 = false;
        g->flag18 = false;
        Multithreading::ThreadManager* tm = Multithreading::ThreadManager::Get();
        tm->QueueTask(g, 0);
    }
}
