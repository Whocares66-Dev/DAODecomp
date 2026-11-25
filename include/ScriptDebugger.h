#pragma once
#include <string>

// The script debugger (0xC4 bytes, built by CVirtualMachine::RunDebugSession 0x00A2D9C0). Only what the VM's
// interpreter reads is declared: the line table lookup (0x00A3D4C0). The members behind it stay undeclared until a
// header-level consolidation of the debugger's own files.
class ScriptDebugger {
public:
    int FindLine(int offset, int exact);  // 0x00A3D4C0

    // Constructor 0x00A3DCA0 (allocated 0xC4 at 0x00A2D9EA): +0x8..+0x9C zeroed word by word, a wstring built at +0xA0
    // (0x004C0D90 sets its size 0 and capacity 7, then assigns 0x00ADEF14 via 0x004C2AD0), an 8-byte object built at
    // +0xBC by 0x00A3D200 (calls 0x00451780). +0x0 and +0x4 are not written by the constructor (no vftable).
    char pad_0000[8];
    int unk08[38];       // +0x8..+0x9C
    std::wstring text;   // +0xA0
    char pad_00BC[8];    // +0xBC
};

typedef char ScriptDebugger_size[sizeof(ScriptDebugger) == 0xC4 ? 1 : -1];
