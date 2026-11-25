#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();






// FUNCTION: 0x00A2D730
int CVirtualMachine::StackPushString(ECBase::ECString* s)
{
    stack.PushCell(5);
    int idx = stack.GetDword_0x0();
    ECBase::ECString* p = new ECBase::ECString(*s);
    stack.values[idx - 1] = (int)p;
    return 1;
}
