#pragma once

#include "Graphics/ISceneSubManager.h"
#include <vector>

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
    char pad1A[0xA];
    std::vector<void*> tasks;  // +0x24
};
}
namespace Animation {
class AnimSceneManagerDefault : public Graphics::ISceneSubManager {
public:
    AnimSceneManagerDefault(void* param_1);
    virtual ~AnimSceneManagerDefault();
    virtual void BeginUpdate(void*, void*);
    virtual void WaitForUpdate();
    virtual void AddObject(void*);
    virtual void RemoveObject(void*);
    virtual void OnObjectEvent(void*, int);
private:
    Multithreading::TaskGroup taskGroup;
};
}

