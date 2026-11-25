#pragma once

// The script debugger (0xC4 bytes, built by CVirtualMachine::RunDebugSession 0x00A2D9C0). Only what the VM's
// interpreter reads is declared: the line table lookup (0x00A3D4C0). The members behind it stay undeclared until a
// header-level consolidation of the debugger's own files.
class ScriptDebugger {
public:
    int FindLine(int offset, int exact);  // 0x00A3D4C0
};
