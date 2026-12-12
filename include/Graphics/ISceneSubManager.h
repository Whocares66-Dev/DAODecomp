#pragma once

namespace Renderer
{
class ICameraInternal;
}

namespace Graphics
{
class IBaseObject;
class ISceneInstance;
class ISceneSubManager
{
  public:
    ISceneSubManager(int type, ISceneInstance *scene);
    static ISceneSubManager *Create(int kind, ISceneInstance *scene);
    // The animation destructor calls this with no EH state transition.
#ifdef DAO_ANIM_SCENE_BASE_DTOR_NOTHROW
    __declspec(nothrow)
#endif
    virtual ~ISceneSubManager();
    virtual void PrepareFrame();
    virtual void vf08();
    virtual void BeginUpdate(Graphics::ISceneInstance *scene, Renderer::ICameraInternal *camera);
    virtual void WaitForUpdate();
    virtual void AddObject(IBaseObject *object) = 0;
    virtual void vf18(int);
    virtual void RemoveObject(IBaseObject *object) = 0;
    virtual void OnObjectEvent(IBaseObject *object, int kind) = 0;

    int kind;              // +0x04
    ISceneInstance *scene; // +0x08
};
} // namespace Graphics
