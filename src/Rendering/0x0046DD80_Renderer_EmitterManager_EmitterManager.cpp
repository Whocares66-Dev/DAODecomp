// Candidate for 0x0046DD80 Renderer::EmitterManager::EmitterManager.

#include "Graphics/ISceneSubManager.h"
#include <vector>

namespace Physics { struct Contact { int pad[8]; }; }
namespace GraphicsStructures { struct ObjectNodeEmitter; }

template<> std::vector<Physics::Contact>::vector(size_type);
template<> std::vector<unsigned int>::vector(size_type);
template<> __declspec(nothrow) void std::vector<Physics::Contact>::_Tidy();
template<> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();

namespace Multithreading {
class TaskGroup {
public:
    int pad[0xD];
    TaskGroup();
    ~TaskGroup();
};
}

namespace Renderer {
class EmitterManager : public Graphics::ISceneSubManager {
public:
    EmitterManager(void* owner);
    virtual ~EmitterManager();
    virtual void BeginUpdate(void* unused1, void* unused2);
    virtual void WaitForUpdate();
    virtual void AddObject(void* object);
    virtual void RemoveObject(void* object);
    virtual void OnObjectEvent(void* object, int kind);
    Multithreading::TaskGroup taskGroup;
    std::vector<Physics::Contact> contacts;
    std::vector<unsigned int> splatEmitters;
    bool lockSplatBuffers;
};
}

// FUNCTION: 0x0046DD80
Renderer::EmitterManager::EmitterManager(void* owner)
    : Graphics::ISceneSubManager(2, owner), contacts(0), splatEmitters(0)
{
    lockSplatBuffers = true;
}

