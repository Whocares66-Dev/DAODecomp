// Candidate for 0x0046DD80 Renderer::EmitterManager::EmitterManager.

namespace Physics { struct Contact { int pad[8]; }; }
namespace GraphicsStructures { struct ObjectNodeEmitter; }

namespace std {
template<class T>
struct vector {
    int pad[4];
    vector(int);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Multithreading {
class TaskGroup {
public:
    int pad[0xD];
    TaskGroup();
    ~TaskGroup();
};
}

namespace Graphics {
class ISceneInstance;
class ISceneSubManager {
public:
    ISceneSubManager(int type, void* scene);
    virtual ~ISceneSubManager();
    virtual void PrepareFrame();
    virtual void vf08();
    virtual void BeginUpdate(void* unused1, void* unused2);
    virtual void WaitUpdate();
    virtual void OnObjectAdded(void* object) = 0;
    virtual void vf18();
    virtual void OnObjectRemoved(void* object) = 0;
    virtual void OnObjectEvent(void* object, int kind) = 0;
    int kind;
    ISceneInstance* scene;
};
}

namespace Renderer {
class EmitterManager : public Graphics::ISceneSubManager {
public:
    EmitterManager(void* owner);
    virtual ~EmitterManager();
    virtual void BeginUpdate(void* unused1, void* unused2);
    virtual void WaitUpdate();
    virtual void OnObjectAdded(void* object);
    virtual void OnObjectRemoved(void* object);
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
