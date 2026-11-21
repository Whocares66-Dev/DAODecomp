#include "Graphics/ISceneSubManager.h"  // verified class header (tools/adopt.py)
namespace Renderer {
class LightList {
public:
    int unk0[6];
    ~LightList();
};
}

namespace Graphics {

}

namespace Renderer {
class LightManagerDefault : public Graphics::ISceneSubManager {
public:
    virtual ~LightManagerDefault();
    virtual void PrepareFrame();
    virtual void BeginUpdate(void* unused1, void* unused2);
    virtual void OnObjectAdded(void* object);
    virtual void OnObjectRemoved(void* object);
    LightList levelDynamic;
    LightList levelStatic;
    LightList probes;
    LightList ambient;
    LightList figureStatic;
    LightList figureDynamic;
};
}

// FUNCTION: 0x004632F0
Renderer::LightManagerDefault::~LightManagerDefault()
{
}
