namespace std {
class wstring {
public:
    wstring& operator=(const wstring& other);
};
}

class ScriptArray {
public:
    int pad0[2];
    ScriptArray(const ScriptArray& other);
};

class CVirtualMachineStack {
public:
    int pad0[3];
    int* tags;
    int* values;
    int GetDword();
    void Truncate(int count);
};

class CVirtualMachine
{
public:
    int pad0[0x1738 / 4];
    CVirtualMachineStack stack;
    int StackPopArray(int* param_1);
};

// FUNCTION: 0x00A2F520
int CVirtualMachine::StackPopArray(int* param_1)
{
    int n = stack.GetDword();
    if (n <= 0)
        return 0;
    int tag = stack.tags[n - 1];
    n = n - 1;
    if (!((tag >= 0x40 && tag <= 0x59) || tag == 0x44))
        return 0;
    ScriptArray* p = new ScriptArray(*(ScriptArray*)stack.values[n]);
    *param_1 = (int)p;
    stack.Truncate(n);
    return 1;
}
