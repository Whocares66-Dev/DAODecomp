// Candidate for 0x00736050 SmartData::CustomPolicyHelpers::MemberSetterFunctor<float,GUI::GUIPaperdoll>::Call.

namespace GUI {
class GUIPaperdoll;
}

namespace SmartData {
namespace CustomPolicyHelpers {
template <class T, class C>
class MemberSetterFunctor {
public:
    char pad0[4];
    void* obj;                                  // +4
    void (__thiscall *fn)(void*, T);            // +8
    int adj;                                    // +0xC
    void Call(T value);
};
}
}

// FUNCTION: 0x00736050
void SmartData::CustomPolicyHelpers::MemberSetterFunctor<float, GUI::GUIPaperdoll>::Call(float value)
{
    fn((char*)obj + adj, value);
}
