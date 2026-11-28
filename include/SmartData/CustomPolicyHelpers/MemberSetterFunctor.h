#pragma once
#include "SmartData/CustomPolicyHelpers/Functors.h"

namespace GUI
{
class GUIPaperdoll;
}

namespace SmartData
{
namespace CustomPolicyHelpers
{

template <class T, class C> class MemberSetterFunctor : public SetterFunctor<T>
{
  public:
    MemberSetterFunctor(void *o, void *f, int a) : obj(o), fn((void(__thiscall *)(void *, T))f), adj(a)
    {
    }
    virtual void Call(T value);
    static void *Create(void *object, void *function, int adjust);
    void *obj;                       // +0x4
    void(__thiscall *fn)(void *, T); // +0x8
    int adj;                         // +0xC
};
} // namespace CustomPolicyHelpers
} // namespace SmartData
