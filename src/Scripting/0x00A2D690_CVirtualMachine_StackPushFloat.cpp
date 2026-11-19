class CVirtualMachineStack
{
public:
    void PushCell(int tag);
    int GetDword_0x0();
    int pad0[0x10 / 4];
    float* cells;
    int pad1[2];
};

class CVirtualMachine
{
public:
    int pad0[0x1738 / 4];
    CVirtualMachineStack stack;
    int StackPushFloat(float value);
};

// FUNCTION: 0x00A2D690
int CVirtualMachine::StackPushFloat(float value)
{
    stack.PushCell(4);
    int index = stack.GetDword_0x0();
    stack.cells[index - 1] = value;
    return 1;
}
