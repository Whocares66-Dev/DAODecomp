// Candidate for 0x00A2D7C0 CVirtualMachine::StackPushArray.

class ScriptArray
{
public:
    ScriptArray(const ScriptArray& other);
    ~ScriptArray();
    int unk0;
    int unk4;
};

class CVirtualMachineStack
{
public:
    int pad0[4];
    int* values;
    void PushCell(int tag);
    int GetDword_0x0();
};

class CVirtualMachine
{
public:
    int pad0[0x1738 / 4];
    CVirtualMachineStack stack;
    int StackPushArray(int* param);
};

// FUNCTION: 0x00A2D7C0
int CVirtualMachine::StackPushArray(int* param)
{
    if (param != 0) {
        stack.PushCell(*param);
        int count = stack.GetDword_0x0();
        stack.values[count - 1] = (int)new ScriptArray(*(ScriptArray*)param);
        return 1;
    }
    return 0;
}
