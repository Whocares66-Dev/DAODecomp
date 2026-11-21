class CVirtualMachineStack {
public:
    int sp;
    int GetDepth();
    void Truncate(int count);
};
int CVirtualMachineStack::GetDepth() { return sp; }

class CVirtualMachine {
public:
    int pad0[0x1738 / 4];
    CVirtualMachineStack stack;
    int StackPopCells(int count);
};

// FUNCTION: 0x00A2F780
int CVirtualMachine::StackPopCells(int count)
{
    int depth = stack.GetDepth();
    int c = count;
    int last = c - 1;
    if (depth > last && c > 0) {
        stack.Truncate(depth - count);
        return 1;
    }
    return 0;
}
