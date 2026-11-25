#include "CVirtualMachine.h"
class CVirtualMachine;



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
