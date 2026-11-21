#include "Graphics/IRenderable.h"  // verified class header (tools/adopt.py)
#include "Graphics/IAnimatable.h"  // verified class header (tools/adopt.py)
namespace std {
template <class T> struct vector {
    void push_back(const T& v);
    int pad[4];
};
}
namespace Graphics {


class IBaseObject { public: virtual ~IBaseObject(); };
class ISceneInstanceManager {
public:
    virtual void vf00();
    virtual void Update();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void OnObjectAdded(IBaseObject* object);
};
}
namespace GraphicsStructures {
class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject {};
}
namespace Renderer {
class EclipseUmbraScene {
public:
    void AddObject(Graphics::IBaseObject* objectInterface);
};
}
namespace Graphics {
class ISceneInstance {
public:
    int pad0[0x34];
    unsigned char simple;
    Renderer::EclipseUmbraScene* umbraScene;
    ISceneInstanceManager* animManager;
    ISceneInstanceManager* lightManager;
    ISceneInstanceManager* emitterManager;
    std::vector<unsigned int> pendingObjects;
    void OnObjectAdded(IBaseObject* objectInterface);
};
}
// FUNCTION: 0x0053A340
void Graphics::ISceneInstance::OnObjectAdded(IBaseObject* objectInterface)
{
    if (simple == 0) {
        IBaseObject* obj = objectInterface;
        umbraScene->AddObject(obj);
        animManager->OnObjectAdded(obj);
        lightManager->OnObjectAdded(obj);
        emitterManager->OnObjectAdded(obj);
        return;
    }
    objectInterface = reinterpret_cast<IBaseObject*>(static_cast<IRenderable*>(static_cast<GraphicsStructures::Object*>(objectInterface)));
    pendingObjects.push_back((const unsigned int&)objectInterface);
}
