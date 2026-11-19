void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* where) { return where; }

namespace GUI {
class GUIPaperdoll;
}

namespace SmartData {
namespace CustomPolicyHelpers {
class MemberSetterFunctor {
public:
    MemberSetterFunctor(void* o, void* f, int a) : obj(o), fn(f), adj(a) {}
    virtual void Call(float value);
    virtual ~MemberSetterFunctor() {}
    void* obj;                                  // +4
    void* fn;                                   // +8
    int adj;                                    // +0xC
    static void* Create(void* object, void* function, int adjust);
};
}
}

// FUNCTION: 0x007380D0
void* SmartData::CustomPolicyHelpers::MemberSetterFunctor::Create(void* object, void* function, int adjust)
{
    typedef SmartData::CustomPolicyHelpers::MemberSetterFunctor T;
    T* p = (T*)operator_new(0x10);
    if (p != 0) {
        new (p) T(object, function, adjust);
        return p;
    }
    return 0;
}
