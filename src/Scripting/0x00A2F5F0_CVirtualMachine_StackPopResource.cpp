namespace std {
class wstring {
public:
    wstring& operator=(const wstring& other);
};
}

class CVirtualMachineStack {
public:
    int pad0[3];
    int* types;
    std::wstring** strings;
    int GetDword();
    void Truncate(int count);
};

class CVirtualMachine
{
public:
    int pad0[0x1738 / 4];
    CVirtualMachineStack stack;
    int StackPopResource(std::wstring* out);
};

__declspec(noinline) int CVirtualMachineStack::GetDword() { return 0; }

// FUNCTION: 0x00A2F5F0
int CVirtualMachine::StackPopResource(std::wstring* out)
{
    int n = stack.GetDword();
    if (n <= 0) {
        return 0;
    }
    n = n - 1;
    if (stack.types[n] != 96) {
        return 0;
    }
    *out = *stack.strings[n];
    stack.Truncate(n);
    return 1;
}
