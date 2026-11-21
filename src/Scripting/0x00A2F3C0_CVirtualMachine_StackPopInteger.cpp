// Candidate for 0x00A2F3C0 CVirtualMachine::StackPopInteger.

class CVirtualMachineStack
{
public:
    int pad0[3];
    int* types;
    int* values;
    int GetDword_0x0();
    void Truncate(int index);
};

class CVirtualMachine
{
public:
    int pad0[0x1738 / 4];
    CVirtualMachineStack stack;
    int StackPopInteger(int* out);
};

__declspec(noinline) int CVirtualMachineStack::GetDword_0x0() { return pad0[0]; }

// FUNCTION: 0x00A2F3C0
int CVirtualMachine::StackPopInteger(int* out)
{
    int n = stack.GetDword_0x0();
    if (n <= 0) {
        return 0;
    }
    --n;
    if (stack.types[n] != 3) {
        return 0;
    }
    *out = stack.values[n];
    stack.Truncate(n);
    return 1;
}



