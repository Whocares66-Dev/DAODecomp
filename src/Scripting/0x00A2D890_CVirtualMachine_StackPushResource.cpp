#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


struct WStringBox {
    std::wstring str;
};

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
    int StackPushResource(std::wstring* s);
};

// FUNCTION: 0x00A2D890
int CVirtualMachine::StackPushResource(std::wstring* s)
{
    stack.PushCell(0x60);
    int idx = stack.GetDword_0x0();
    WStringBox* p = new WStringBox(*(WStringBox*)s);
    stack.values[idx - 1] = (int)p;
    return 1;
}
