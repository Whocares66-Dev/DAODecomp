class CVirtualMachineStack {
public:
    int sp;
    int pad0[2];
    int* tags;
    float* values;
    __declspec(noinline) int GetDword_0x0();
    void Truncate(int count);
};
int CVirtualMachineStack::GetDword_0x0() { return sp; }
class CVirtualMachine {
public:
    int pad0[0x1738 / 4];
    CVirtualMachineStack stack;
    int StackPopFloat(float* out);
};
// FUNCTION: 0x00A2F410
int CVirtualMachine::StackPopFloat(float* out) {
    int n = stack.GetDword_0x0();
    if (n <= 0) return 0;
    n = n - 1;
    if (stack.tags[n] != 4) return 0;
    *out = stack.values[n];
    stack.Truncate(n);
    return 1;
}

