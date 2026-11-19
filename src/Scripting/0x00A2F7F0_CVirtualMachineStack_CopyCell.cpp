class CVirtualMachine;

class CVirtualMachineStack {
public:
    int sp;
    int pad0[2];
    int* tags;
    int* values;
    CVirtualMachine* owner;
    void PushCell(int tag);
    void ClearCell(int index);
    void CopyCellValue(int sourceIndex, int destIndex, void* sourceStack);
    void CopyCell(int sourceCell, int destinationCell);
};

// FUNCTION: 0x00A2F7F0
void CVirtualMachineStack::CopyCell(int sourceCell, int destinationCell)
{
    if (sourceCell >= 0 && destinationCell >= 0 && this->owner != 0) {
        if (destinationCell == this->sp) {
            this->PushCell(this->tags[sourceCell]);
        }
        this->ClearCell(destinationCell);
        this->tags[destinationCell] = this->tags[sourceCell];
        this->CopyCellValue(sourceCell, destinationCell, 0);
    }
}
