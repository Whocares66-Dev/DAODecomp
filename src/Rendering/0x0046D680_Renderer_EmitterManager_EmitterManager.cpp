// Candidate for 0x0046D680 Renderer::EmitterManager::~EmitterManager.

#include "Graphics/ISceneSubManager.h"
#include <vector>

namespace Physics { struct Contact { int pad[8]; }; }
namespace GraphicsStructures { struct ObjectNodeEmitter; }

template<> __declspec(nothrow) void std::vector<void*>::_Tidy();

namespace Multithreading {
class TaskGroup {
public:
    int pad[0xD];
    ~TaskGroup();
};
}

namespace Renderer {
class EmitterManager : public Graphics::ISceneSubManager {
public:
    virtual ~EmitterManager();
    virtual void BeginUpdate(void* unused1, void* unused2);
    virtual void WaitForUpdate();
    virtual void AddObject(void* object);
    virtual void RemoveObject(void* object);
    virtual void OnObjectEvent(void* object, int kind);
    Multithreading::TaskGroup taskGroup;
    std::vector<void*> contacts;
    std::vector<void*> splatEmitters;
    bool lockSplatBuffers;
};
}

// FUNCTION: 0x0046D680
Renderer::EmitterManager::~EmitterManager()
{
}

