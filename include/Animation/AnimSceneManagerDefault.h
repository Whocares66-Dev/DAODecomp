#pragma once

#include "Graphics/ISceneSubManager.h"
#include "Multithreading/TaskGroup.h"

namespace Animation
{
class AnimSceneManagerDefault : public Graphics::ISceneSubManager
{
  public:
    AnimSceneManagerDefault(Graphics::ISceneInstance *scene);
    virtual ~AnimSceneManagerDefault();
    virtual void BeginUpdate(Graphics::ISceneInstance *scene, Renderer::ICameraInternal *camera);
    virtual void WaitForUpdate();
    virtual void AddObject(Graphics::IBaseObject *object);
    virtual void RemoveObject(Graphics::IBaseObject *object);
    virtual void OnObjectEvent(Graphics::IBaseObject *object, int);

  private:
    Multithreading::TaskGroup taskGroup;
};
} // namespace Animation
