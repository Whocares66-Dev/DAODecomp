void* operator_new(unsigned int size);

namespace SmartData {
namespace CustomPolicyHelpers {
class MemberGetterFunctor {
public:
    MemberGetterFunctor(void* obj, void* fn, int adj) : object(obj), function(fn), adjust(adj) {}
    virtual ~MemberGetterFunctor() {}
    static void* Create(void* object, void* function, int adjust);
    void* object;
    void* function;
    int adjust;
};
}
}

// FUNCTION: 0x007380A0
void* SmartData::CustomPolicyHelpers::MemberGetterFunctor::Create(void* object, void* function, int adjust)
{
    SmartData::CustomPolicyHelpers::MemberGetterFunctor* p =
        (SmartData::CustomPolicyHelpers::MemberGetterFunctor*)operator_new(0x10);
    if (p != 0) {
        p->SmartData::CustomPolicyHelpers::MemberGetterFunctor::MemberGetterFunctor(object, function, adjust);
        return p;
    }
    return 0;
}
