#include "SmartData/CustomPolicyHelpers/MemberGetterFunctor.h"

// From
// src/Data/0x007380A0_SmartData_CustomPolicyHelpers_MemberGetterFunctor_Create.cpp
// FUNCTION: 0x007380A0
template <>
void *SmartData::CustomPolicyHelpers::MemberGetterFunctor<float, GUI::GUIPaperdoll>::Create(GUI::GUIPaperdoll *object,
                                                                                            void *function, int adjust)
{
    SmartData::CustomPolicyHelpers::MemberGetterFunctor<float, GUI::GUIPaperdoll> *p =
        (SmartData::CustomPolicyHelpers::MemberGetterFunctor<float, GUI::GUIPaperdoll> *)::operator new(0x10);
    if (p != 0)
    {
        p->SmartData::CustomPolicyHelpers::MemberGetterFunctor<float, GUI::GUIPaperdoll>::MemberGetterFunctor(
            object, function, adjust);
        return p;
    }
    return 0;
}
