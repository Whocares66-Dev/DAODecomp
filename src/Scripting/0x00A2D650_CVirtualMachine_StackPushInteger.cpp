// Candidate for 0x00A2D650 CVirtualMachine::StackPushInteger. Check: python tools/daocheck.py <this file>

class CVirtualMachineStack
{
public:
    int pad0[4];
    int* cells;
    void PushCell(int tag);
    int GetDword_0x0();
};

class CVirtualMachine
{
public:
    int pad0[0x1738 / 4];
    CVirtualMachineStack stack;
    int StackPushInteger(int value);
};

// FUNCTION: 0x00A2D650
int CVirtualMachine::StackPushInteger(int value)
{
    stack.PushCell(3);
    int index = stack.GetDword_0x0();
    stack.cells[index - 1] = value;
    return 1;
}
