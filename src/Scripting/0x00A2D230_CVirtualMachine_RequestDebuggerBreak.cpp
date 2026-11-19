// Candidate for 0x00A2D230 CVirtualMachine::RequestDebuggerBreak. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CVirtualMachine
{
public:
    int pad0[0x196C / 4];
    int debuggerBreakRequested;
    void RequestDebuggerBreak(int value);
};

// FUNCTION: 0x00A2D230
void CVirtualMachine::RequestDebuggerBreak(int value)
{
    debuggerBreakRequested = value;
}
