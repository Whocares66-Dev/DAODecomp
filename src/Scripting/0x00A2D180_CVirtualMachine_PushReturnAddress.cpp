#include "CVirtualMachine.h"
// Candidate for 0x00A2D180 CVirtualMachine::PushReturnAddress. Check: python tools/daocheck.py <this file>



// FUNCTION: 0x00A2D180
bool CVirtualMachine::PushReturnAddress(int value)
{
    returnAddresses[returnDepth] = value;
    returnDepth = returnDepth + 1;
    return returnDepth < 0x80;
}
