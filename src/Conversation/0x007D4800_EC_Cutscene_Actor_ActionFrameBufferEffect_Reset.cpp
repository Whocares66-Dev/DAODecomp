namespace Renderer {
class FrameBufferEffect;
}

class Core {
public:
    template <class T>
    void VectorRemoveValue(T* value);
};

extern Core g_screenFrameBufferEffects;

namespace EC {
namespace Cutscene {
namespace Actor {
class ActionFrameBufferEffect {
public:
    char pad0[0x28];
    Renderer::FrameBufferEffect* effect;
    char pad1[0x30 - 0x2C];
    unsigned char addedToScreenList;
    void Reset();
};
}
}
}

// FUNCTION: 0x007D4800
void EC::Cutscene::Actor::ActionFrameBufferEffect::Reset()
{
    void* e = effect;
    g_screenFrameBufferEffects.VectorRemoveValue<void*>(&e);
    addedToScreenList = 0;
}
