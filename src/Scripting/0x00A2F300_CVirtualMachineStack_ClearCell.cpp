// Candidate for 0x00A2F300 CVirtualMachineStack::ClearCell.

#include "CVirtualMachineStack.h"

// FUNCTION: 0x00A2F300
void CVirtualMachineStack::ClearCell(int index)
{
    FreeCellValue(this->tags[index], (void**)(this->values + index));
    this->tags[index] = 0;
}
