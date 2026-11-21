// Candidate for 0x00A2F6D0 CVirtualMachine::StackPopObject.

class CVirtualMachineStack
{
public:
    int GetDword_0x0();
    void Truncate(int count);
    int pad0[3];
    int* types;
    int* values;
    int unk14;
};

class CVirtualMachine
{
public:
    int pad0[0x1738 / 4];
    CVirtualMachineStack stack;
    int StackPopObject(int* out);
};

__declspec(noinline) int CVirtualMachineStack::GetDword_0x0() { return pad0[0]; }

// FUNCTION: 0x00A2F6D0
int CVirtualMachine::StackPopObject(int* out)
{
    int n = stack.GetDword_0x0();
    if (n <= 0) {
        return 0;
    }
    if (stack.types[--n] != 6) {
        return 0;
    }
    *out = stack.values[n];
    stack.Truncate(n);
    return 1;
}
