#include "SmartData/CustomPolicyHelpers/MemberSetterFunctor.h"

__forceinline void *operator new(unsigned int, void *where)
{
    return where;
}

// From
// src/Data/0x00736050_SmartData_CustomPolicyHelpers_MemberSetterFunctor_Call.cpp
// FUNCTION: 0x00736050
template <> void SmartData::CustomPolicyHelpers::MemberSetterFunctor<float, GUI::GUIPaperdoll>::Call(float value)
{
    fn((char *)obj + adj, value);
}

// From
// src/Data/0x007380D0_SmartData_CustomPolicyHelpers_MemberSetterFunctor_Create.cpp
// FUNCTION: 0x007380D0
template <>
void *SmartData::CustomPolicyHelpers::MemberSetterFunctor<float, GUI::GUIPaperdoll>::Create(void *object,
                                                                                            void *function, int adjust)
{
    typedef SmartData::CustomPolicyHelpers::MemberSetterFunctor<float, GUI::GUIPaperdoll> T;
    T *p = (T *)::operator new(0x10);
    if (p != 0)
    {
        new (p) T(object, function, adjust);
        return p;
    }
    return 0;
}
