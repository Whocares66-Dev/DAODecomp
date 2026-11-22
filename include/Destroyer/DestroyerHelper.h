#pragma once

class AbilityInstance {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual ~AbilityInstance() {}
};

namespace Destroyer {
struct DestroyerHelperBase {
public:
    virtual void Destroy() = 0;
};

template<class T>
struct DestroyerHelper : public Destroyer::DestroyerHelperBase {
public:
    DestroyerHelper(T* value) : instance(value) {}
    virtual void Destroy();
    T* instance;
};
}
