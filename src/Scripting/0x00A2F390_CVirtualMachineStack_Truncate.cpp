class CVirtualMachineStack {
public:
    int sp;
    int pad0[2];
    int* tags;
    int* values;
    void ClearCell(int index);
    void Truncate(int count);
};

// FUNCTION: 0x00A2F390
void CVirtualMachineStack::Truncate(int count)
{
    int top = this->sp;
    if (count < top) {
        int i = top - 1;
        while (i >= count) {
            ClearCell(i);
            i = i - 1;
        }
        this->sp = count;
    }
}
