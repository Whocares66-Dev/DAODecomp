#pragma once

#include "Graphics/ISceneSubManager.h"
#include "Multithreading/TaskGroup.h"
namespace Graphics { class ISceneInstance; }

namespace Animation
{
class AnimSceneManagerDefault : public Graphics::ISceneSubManager
{
  public:
    AnimSceneManagerDefault(void *param_1);
    virtual ~AnimSceneManagerDefault();
    virtual void BeginUpdate(Graphics::ISceneInstance *, void *);
    virtual void WaitForUpdate();
    virtual void AddObject(void *);
    virtual void RemoveObject(void *);
    virtual void OnObjectEvent(void *, int);

  private:
    Multithreading::TaskGroup taskGroup;
};
} // namespace Animation
