#include "ECBase/ECDynArray.h"
// The exe calls push_back out of line.
template<> void std::vector<unsigned int>::push_back(const unsigned int& value);

namespace GUI {
// keeps its own GUIPaperdoll: C2065 'field_0xF0' : undeclared identifier
class GUIPaperdoll {
public:
    char pad0[0xF0];
    ECBase::ECDynArray<unsigned int> field_0xF0;
    bool HandleMessage_CharGenAssignAbilityMessage(void* param_1);
};
}

// FUNCTION: 0x007B8900
bool GUI::GUIPaperdoll::HandleMessage_CharGenAssignAbilityMessage(void* param_1)
{
    unsigned int* value = (unsigned int*)((char*)param_1 + 8);
    if ((int)*value < 0) {
        param_1 = (void*)(-(int)*value);
        field_0xF0.RemoveValue((unsigned int&)param_1);
        return true;
    }
    if (!field_0xF0.VectorContains(*value)) {
        field_0xF0.push_back(*value);
    }
    return true;
}
