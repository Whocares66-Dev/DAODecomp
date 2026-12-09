#pragma once
#include "SmartData/CustomPolicyHelpers/Functors.h"

namespace SmartData
{
namespace CustomPolicyHelpers
{
// Writes the value through a member function of an object (0x10 bytes, laid out
// as MemberGetterFunctor: the object, then the member-function pointer).
template <class T, class C> class MemberSetterFunctor : public SetterFunctor<T>
{
  public:
    MemberSetterFunctor(C *obj, void (C::*fn)(T)) : object(obj), function(fn)
    {
    }
    virtual void Call(T value);
    static SetterFunctor<T> *Create(C *object, void (C::*function)(T));
    C *object;              // +0x4
    void (C::*function)(T); // +0x8
};
} // namespace CustomPolicyHelpers
} // namespace SmartData
