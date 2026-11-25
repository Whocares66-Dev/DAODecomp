#include "CVirtualMachineStack.h"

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
