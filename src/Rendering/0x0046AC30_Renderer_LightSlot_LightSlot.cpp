// Candidate for 0x0046AC30 Renderer::LightSlot::~LightSlot. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class ObjectNodeLightReference;
}

namespace General {
template <class T>
class SafePointer {
public:
    int unk0;
    int unk4;
    void Reset();
};
}

namespace Multithreading {
template <class T>
class SynchSafePointer : public General::SafePointer<T> {
};
}

namespace Renderer {
class LightSlot {
public:
    Multithreading::SynchSafePointer<ObjectNodeLightReference> light;  // +0x0
    int fadeState;                                                     // +0x8
    float fadeSeconds;                                                 // +0xC
    bool chosen;                                                       // +0x10
    ~LightSlot();
};

// FUNCTION: 0x0046AC30
LightSlot::~LightSlot()
{
    fadeSeconds = 0.0f;
    fadeState = 0;
    chosen = false;
    light.Reset();
}
}
