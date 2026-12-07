#pragma once

namespace Graphics
{
class ISceneInstance;
class ISceneSubManager
{
  public:
    ISceneSubManager(int type, void *scene);
    static ISceneSubManager *Create(int kind, void *scene);
    // The animation destructor calls this with no EH state transition.
#ifdef DAO_ANIM_SCENE_BASE_DTOR_NOTHROW
    __declspec(nothrow)
#endif
    virtual ~ISceneSubManager();
    virtual void PrepareFrame();
    virtual void vf08();
    virtual void BeginUpdate(Graphics::ISceneInstance *unused1, void *unused2);
    virtual void WaitForUpdate();
    virtual void AddObject(void *object) = 0;
    virtual void vf18(int);
    virtual void RemoveObject(void *object) = 0;
    virtual void OnObjectEvent(void *object, int kind) = 0;
    struct Data
    {
        int kind;
        ISceneInstance *scene;
    };
    Data ISceneSubManager_data;
};
} // namespace Graphics
