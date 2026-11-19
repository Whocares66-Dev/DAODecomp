// Candidate for 0x00A2D980 CVirtualMachine::StackPushObject. Check: python tools/daocheck.py <this file>

class Stub
{
public:
    int GetDword_0x0();
};

class CVirtualMachineStack
{
public:
    void PushCell(int tag);
    int pad0[0x10 / 4];
};

class CVirtualMachine
{
public:
    int pad0[0x1738 / 4];
    CVirtualMachineStack stack;
    int* stackBase;
    int StackPushObject(int value);
};

// FUNCTION: 0x00A2D980
int CVirtualMachine::StackPushObject(int value)
{
    stack.PushCell(6);
    int idx = reinterpret_cast<Stub*>(&stack)->GetDword_0x0();
    stackBase[idx - 1] = value;
    return 1;
}
