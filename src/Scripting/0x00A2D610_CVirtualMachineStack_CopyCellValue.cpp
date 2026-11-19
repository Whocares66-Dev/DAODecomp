// Candidate for 0x00A2D610 CVirtualMachineStack::CopyCellValue. Check: python tools/daocheck.py <this file>

class CVirtualMachineStack {
public:
    char pad0[0xC];
    int* tags;
    int* values;
    void CopyValue(int tag, void* source, void* destination);
    void CopyCellValue(int sourceIndex, int destIndex, void* sourceStack);
};

// FUNCTION: 0x00A2D610
void CVirtualMachineStack::CopyCellValue(int sourceIndex, int destIndex, void* sourceStack)
{
    if (sourceStack == 0) {
        sourceStack = this;
    }
    CVirtualMachineStack* src = (CVirtualMachineStack*)sourceStack;
    CopyValue(src->tags[sourceIndex], src->values + sourceIndex, this->values + destIndex);
}
