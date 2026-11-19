// Candidate for 0x00A2F300 CVirtualMachineStack::ClearCell.

class CVirtualMachineStack {
public:
    char pad0[0xC];
    int* tags;
    int* values;
    void FreeCellValue(int type, void** cell);
    void ClearCell(int index);
};

// FUNCTION: 0x00A2F300
void CVirtualMachineStack::ClearCell(int index)
{
    FreeCellValue(this->tags[index], (void**)(this->values + index));
    this->tags[index] = 0;
}
