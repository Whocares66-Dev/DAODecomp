#include "CVirtualMachine.h"
// Candidate for 0x00A2D140 CVirtualMachine::PopReturnAddress.



// FUNCTION: 0x00A2D140
int CVirtualMachine::PopReturnAddress(int* outValue)
{
    returnDepth = returnDepth - 1;
    if (returnDepth < 0) {
        returnDepth = 0;
        return 0;
    }
    *outValue = returnAddresses[returnDepth];
    return 1;
}
