#pragma once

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
    ~SafePointer() { Reset(); }
    void Reset();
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
    Multithreading::SynchSafePointer<ObjectNodeLightReference> light;
    int fadeState;
    float fadeSeconds;
    bool chosen;

    void SetFadeState(int state);
    float Weight();
    ~LightSlot();
    LightSlot(const Multithreading::SynchSafePointer<ObjectNodeLightReference>& ref, bool flag, unsigned char fadingIn);
};
}



