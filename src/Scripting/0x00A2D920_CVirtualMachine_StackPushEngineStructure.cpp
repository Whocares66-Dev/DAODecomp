class CVirtualMachineCmdImplementer
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual int Slot8(int a, int b);
};

class CVirtualMachineStack
{
public:
    int pad0[4];
    int* cells;
    int pad1;
    void PushCell(int tag);
    int GetDword_0x0();
};

class CVirtualMachine
{
public:
    int pad0[0x1738 / 4];
    CVirtualMachineStack stack;
    int pad1[(0x1968 - 0x1738 - 0x18) / 4];
    CVirtualMachineCmdImplementer* implementer;
    int StackPushEngineStructure(int a, int b);
};

// FUNCTION: 0x00A2D920
int CVirtualMachine::StackPushEngineStructure(int a, int b)
{
    if (implementer == 0) {
        return 0;
    }
    int handle = implementer->Slot8(a, b);
    stack.PushCell(a + 0x10);
    int index = stack.GetDword_0x0();
    stack.cells[index - 1] = handle;
    return 1;
}
