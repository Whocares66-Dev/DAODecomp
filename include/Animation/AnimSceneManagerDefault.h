#pragma once
namespace Multithreading {
class TaskGroup {
public:
    TaskGroup();
    virtual ~TaskGroup();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual unsigned int GetTaskCount();
    void Begin();
    void Wait();
    int pad4[5];
    bool flag18;
    bool flag19;
};
}
namespace Graphics {
class ISceneSubManager {
public:
    ISceneSubManager(int type, void* scene);
    virtual ~ISceneSubManager() throw();
    virtual void PrepareFrame();
    virtual void vf08();
    virtual void BeginUpdate(void*, void*);
    virtual void WaitUpdate();
    virtual void OnObjectAdded(void*) = 0;
    virtual void vf18();
    virtual void OnObjectRemoved(void*) = 0;
    virtual void OnObjectEvent(void*, int);
private:
    int kind;
    void* scene;
};
}
namespace std {
template <class T> struct vector { void push_back(const T&); void* storage[4]; };
}
namespace Animation {
class AnimSceneManagerDefault : public Graphics::ISceneSubManager {
public:
    AnimSceneManagerDefault(void* param_1);
    virtual ~AnimSceneManagerDefault();
    virtual void BeginUpdate(void*, void*);
    virtual void WaitUpdate();
    virtual void OnObjectAdded(void*);
    virtual void OnObjectRemoved(void*);
    virtual void OnObjectEvent(void*, int);
private:
    Multithreading::TaskGroup AnimSceneManagerDefault_data;
    char pad28[8];
    std::vector<unsigned int> animGroup;
};
}

