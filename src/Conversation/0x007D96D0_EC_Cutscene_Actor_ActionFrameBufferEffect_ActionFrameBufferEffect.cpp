// Forward-declare the derived action in Actor's scope.
#define SnapToWalkmesh(position) SnapToWalkmesh(position); class ActionFrameBufferEffect
#include "EC/Cutscene/Actor/Action.h"  // verified class header (tools/adopt.py)
#undef SnapToWalkmesh

namespace Renderer {
class FrameBufferEffect {
public:
    virtual ~FrameBufferEffect();
};
class FrameBufferResource;
}

class Core {
public:
    template <class T>
    void VectorRemoveValue(T* value);
};

extern Core g_screenFrameBufferEffects;

namespace EC {
namespace Cutscene {
class Actor::ActionFrameBufferEffect : public Actor::Action {
public:
    virtual ~ActionFrameBufferEffect();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    Renderer::FrameBufferEffect* effect;
    Renderer::FrameBufferResource* timeResource;
    unsigned char addedToScreenList;
    std::vector<void*> unk34;
    std::vector<void*> unk44;
};
}
}

// FUNCTION: 0x007D96D0
EC::Cutscene::Actor::ActionFrameBufferEffect::~ActionFrameBufferEffect()
{
    void* e = effect;
    g_screenFrameBufferEffects.VectorRemoveValue<void*>(&e);
    if (effect) {
        delete effect;
    }
}
