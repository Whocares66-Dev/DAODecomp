#pragma once

class AbilityInstance;

namespace Destroyer
{
struct DestroyerHelperBase
{
  public:
    virtual void Destroy() = 0;
};

template <class T> struct DestroyerHelper : public Destroyer::DestroyerHelperBase
{
  public:
    DestroyerHelper(T *value) : instance(value)
    {
    }
    virtual void Destroy();
    T *instance;
};
} // namespace Destroyer
