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
template <class T, class C> class MemberGetterFunctor : public GetterFunctor<T>
{
  public:
    MemberGetterFunctor(C *obj, void *fn, int adj) : object(obj), function(fn), adjust(adj)
    {
    }
    virtual T Call();
    static void *Create(C *object, void *function, int adjust);
    C *object;
    void *function;
    int adjust;
};
} // namespace CustomPolicyHelpers
} // namespace SmartData
