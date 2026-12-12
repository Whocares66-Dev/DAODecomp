#pragma once
#include "SmartData/CustomPolicyHelpers/Functors.h"

namespace SmartData
{
namespace CustomPolicyHelpers
{
// Reads the value through a member function of an object (0x10 bytes: the
// GUIPaperdoll instantiation's Call 0x00736040 adds the this adjustment at +0xC
// to the object and jumps to the code pointer at +0x8).
template <class T, class C> class MemberGetterFunctor : public GetterFunctor<T>
{
  public:
    MemberGetterFunctor(C *obj, T (C::*fn)()) : object(obj), function(fn)
    {
    }
    virtual T Call();
    static GetterFunctor<T> *Create(C *object, T (C::*function)());
    C *object;          // +0x4
    T (C::*function)(); // +0x8
};

template <class T, class C> T MemberGetterFunctor<T, C>::Call()
{
    return (object->*function)();
}

template <class T, class C> GetterFunctor<T> *MemberGetterFunctor<T, C>::Create(C *object, T (C::*function)())
{
    return new MemberGetterFunctor(object, function);
}
} // namespace CustomPolicyHelpers
} // namespace SmartData
