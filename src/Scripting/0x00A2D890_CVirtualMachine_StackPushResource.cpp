#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


struct WStringBox {
    ECBase::ECString str;
};





// FUNCTION: 0x00A2D890
int CVirtualMachine::StackPushResource(ECBase::ECString* s)
{
    stack.PushCell(0x60);
    int idx = stack.GetDword_0x0();
    WStringBox* p = new WStringBox(*(WStringBox*)s);
    stack.values[idx - 1] = (int)p;
    return 1;
}
