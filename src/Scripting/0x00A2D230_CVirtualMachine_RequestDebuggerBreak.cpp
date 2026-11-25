#include "CVirtualMachine.h"
// Candidate for 0x00A2D230 CVirtualMachine::RequestDebuggerBreak. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.



// FUNCTION: 0x00A2D230
void CVirtualMachine::RequestDebuggerBreak(int value)
{
    debuggerBreakRequested = value;
}
