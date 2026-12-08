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
    MemberSetterFunctor(C *o, void *f, int a) : obj(o), fnPtr(f), adj(a)
    {
    }
    virtual void Call(T value);
    static void *Create(C *object, void *function, int adjust);
    C *obj; // +0x4
    union {
        void *fnPtr;
        void(__thiscall *fn)(void *, T);
    }; // +0x8
    int adj; // +0xC
};
} // namespace CustomPolicyHelpers
} // namespace SmartData
