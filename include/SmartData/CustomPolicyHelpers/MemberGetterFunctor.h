#pragma once

namespace GUI { class GUIPaperdoll; }
namespace SmartData {
namespace CustomPolicyHelpers {
template<class T>
struct GetterFunctor {
public:
    virtual T Call() = 0;
    virtual ~GetterFunctor() {}
};
template<class T, class C>
class MemberGetterFunctor : public GetterFunctor<T> {
public:
    MemberGetterFunctor(C* obj, void* fn, int adj) : object(obj), function(fn), adjust(adj) {}
    virtual T Call();
    static void* Create(C* object, void* function, int adjust);
    C* object;
    void* function;
    int adjust;
};
}
}

