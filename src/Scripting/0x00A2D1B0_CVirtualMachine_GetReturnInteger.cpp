#include "CVirtualMachine.h"
// Candidate for 0x00A2D1B0 CVirtualMachine::GetReturnInteger.



// FUNCTION: 0x00A2D1B0
int CVirtualMachine::GetReturnInteger(int* outType, int* outValue)
{
    if (returnType != 3) {
        return 0;
    }
    *outType = 3;
    *outValue = returnValue;
    return 1;
}
