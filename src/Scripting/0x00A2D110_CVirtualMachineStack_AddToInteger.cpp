class CVirtualMachine;

class CVirtualMachineStack {
public:
    char pad0[0xC];
    int* tags;
    int* values;
    CVirtualMachine* owner;
    int AddToInteger(int index, int delta);
};

// FUNCTION: 0x00A2D110
int CVirtualMachineStack::AddToInteger(int index, int delta)
{
    if (index >= 0 && this->owner != 0 && this->tags[index] == 3) {
        int* p = this->values;
        this->values[index] += delta;
        return (int)&p[index];
    }
    return index;
}
