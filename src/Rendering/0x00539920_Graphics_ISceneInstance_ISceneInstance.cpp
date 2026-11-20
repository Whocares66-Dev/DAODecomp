#include <new>

namespace std {
template<class T> class vector {
public:
    int pad[4];
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
template<class T> class list {
public:
    int pad[4];
    ~list() throw();
};
}

namespace GraphicsStructures {
class SpeedTreeWorld {
public:
    SpeedTreeWorld();
    virtual ~SpeedTreeWorld();
    virtual void vfunc1();
    virtual void vfunc2();
    int pad0[6];
};
}

class ISceneInstanceManager {
public:
    virtual ~ISceneInstanceManager();
};

class PhysicsManager {
public:
    virtual ~PhysicsManager();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18(void* scene);
};

class PhysicsScene;

namespace Renderer {
class EclipseUmbraScene {
public:
    virtual ~EclipseUmbraScene();
};
}

class CameraBase {
public:
    virtual ~CameraBase();
};

namespace Graphics {
class ISceneInstance {
public:
    virtual void OnObjectAdded(void* objectInterface);
    virtual void OnObjectRemoved(void* objectInterface);
    virtual void HandleObjectEvent(void* objectInterface, int event);
    virtual ~ISceneInstance();
    int pad0[4];
    std::vector<void*> fogParameters;      // +0x14
    int waterFogParameters;                // +0x24
    int pad1[3];
    std::vector<void*> skyParameters;      // +0x34
    std::vector<void*> cloudParameters;    // +0x44
    std::vector<void*> field_0x54;         // +0x54
    int layout;                            // +0x64
    void* focusObject;                     // +0x68
    int pad2;                              // +0x6C
    int playerPosition[4];                 // +0x70
    GraphicsStructures::SpeedTreeWorld* speedTreeWorld;  // +0x80
    void* offscreenTarget;                 // +0x84
    void* atmosphere;                      // +0x88
    int unk8C;                             // +0x8C
    std::list<void*> objects;              // +0x90
    std::vector<void*> field_0xA0;         // +0xA0
    std::vector<void*> updateObjects;      // +0xB0
    CameraBase* camera;                    // +0xC0
    unsigned char ownsCamera;              // +0xC4
    PhysicsManager* physicsManager;        // +0xC8
    PhysicsScene* physicsScene;            // +0xCC
    int pad4;                              // +0xD0
    Renderer::EclipseUmbraScene* umbraScene;   // +0xD4
    ISceneInstanceManager* animManager;    // +0xD8
    ISceneInstanceManager* lightManager;   // +0xDC
    ISceneInstanceManager* emitterManager; // +0xE0
    std::vector<void*> pendingObjects;     // +0xE4
    int pad5[3];
    void DetachAllObjects();
};
}

// FUNCTION: 0x00539920
Graphics::ISceneInstance::~ISceneInstance()
{
    DetachAllObjects();
    delete animManager;
    animManager = 0;
    delete umbraScene;
    umbraScene = 0;
    delete lightManager;
    lightManager = 0;
    delete emitterManager;
    emitterManager = 0;
    delete speedTreeWorld;
    if (physicsManager != 0) {
        physicsManager->vf18(physicsScene);
        delete physicsManager;
    }
    if (ownsCamera == 1) {
        delete camera;
    }
    ::operator delete(atmosphere);
}

