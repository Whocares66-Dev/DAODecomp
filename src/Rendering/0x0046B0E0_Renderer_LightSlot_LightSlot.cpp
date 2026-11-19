namespace Renderer {
class ObjectNodeLightReference;
}

namespace General {
template <class T>
class SafePointer {
public:
    int unk0;
    int unk4;
    SafePointer(const SafePointer<T>& other);
    ~SafePointer();
    void MakeWeak();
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
    LightSlot(const Multithreading::SynchSafePointer<ObjectNodeLightReference>& ref, bool flag, unsigned char fadingIn);
    ~LightSlot();
};

// FUNCTION: 0x0046B0E0
LightSlot::LightSlot(const Multithreading::SynchSafePointer<ObjectNodeLightReference>& ref, bool flag, unsigned char fadingIn)
    : light(ref)
{
    light.MakeWeak();
    fadeSeconds = 0.0f;
    fadeState = fadingIn ? 1 : 2;
    chosen = flag;
}
}
