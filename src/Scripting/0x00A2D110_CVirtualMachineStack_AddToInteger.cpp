#include "CVirtualMachine.h"
class CVirtualMachine;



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
