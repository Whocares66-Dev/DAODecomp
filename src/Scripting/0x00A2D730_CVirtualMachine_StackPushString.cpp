#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


class CVirtualMachineStack {
public:
    int pad0[4];
    int* values;
    void PushCell(int tag);
    int GetDword_0x0();
};

class CVirtualMachine {
public:
    char pad0[0x1738];
    CVirtualMachineStack stack;
    int StackPushString(std::wstring* s);
};

// FUNCTION: 0x00A2D730
int CVirtualMachine::StackPushString(std::wstring* s)
{
    stack.PushCell(5);
    int idx = stack.GetDword_0x0();
    std::wstring* p = new std::wstring(*s);
    stack.values[idx - 1] = (int)p;
    return 1;
}
