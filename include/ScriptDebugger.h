#pragma once
#include <stddef.h>
#include "ECBase/ECString.h"

class CVirtualMachine;

// The script debugger (0xC4 bytes, built by CVirtualMachine::RunDebugSession 0x00A2D9C0).
class ScriptDebugger {
public:
    int FindLine(int offset, int exact);                                                    // 0x00A3D4C0
    int AllocVariableSlot();                                                                // 0x00A3D690
    int FindVariable(void* name, void* type, int stackSlot);                                // 0x00A3DC20
    unsigned int GetTypeSize(const ECBase::ECString& type);                                 // 0x00A3E2C0
    ECBase::ECString FormatValue(int slot, const ECBase::ECString& type);                   // 0x00A3E500
    void SendVariable(ECBase::ECString* id, ECBase::ECString* name,
                      ECBase::ECString* valueText, ECBase::ECString* type, int stackSlot);  // 0x00A3EDB0

    CVirtualMachine* owner;         // +0x00
    int unk04;                      // +0x04
    void* buf08;                    // +0x08
    int unk0C;                      // +0x0C
    char* buf10;                    // +0x10
    int unk14;                      // +0x14
    int unk18;                      // +0x18
    ECBase::ECString* unk1C;        // +0x1C
    int unk20;                      // +0x20
    ECBase::ECString* unk24;        // +0x24
    int* unk28;                     // +0x28
    ECBase::ECString** unk2C;       // +0x2C
    ECBase::ECString** unk30;       // +0x30
    int funcCount;                  // +0x34
    ECBase::ECString* unk38;        // +0x38
    int* starts;                    // +0x3C
    int* ends;                      // +0x40
    int* unk44;                     // +0x44
    ECBase::ECString* unk48;        // +0x48
    ECBase::ECString** unk4C;       // +0x4C
    int unk50;                      // +0x50
    int* unk54;                     // +0x54
    int* unk58;                     // +0x58
    int* unk5C;                     // +0x5C
    ECBase::ECString* unk60;        // +0x60
    ECBase::ECString* unk64;        // +0x64
    int lineCount;                  // +0x68
    int* lines;                     // +0x6C
    int* lineFiles;                 // +0x70
    int* lines_74;                  // +0x74
    int* unk78;                     // +0x78
    int count_7C;                   // +0x7C
    int* flagsA;                    // +0x80
    int* unk84;                     // +0x84
    int* flagsB;                    // +0x88
    int* slots;                     // +0x8C
    ECBase::ECString* names90;      // +0x90
    ECBase::ECString* types;        // +0x94
    ECBase::ECString* names;        // +0x98
    ECBase::ECString* unk9C;        // +0x9C
    ECBase::ECString text;          // +0xA0
    char pad_00BC[8];               // +0xBC
};

typedef char ScriptDebugger_off_text[offsetof(ScriptDebugger, text) == 0xA0 ? 1 : -1];
typedef char ScriptDebugger_size[sizeof(ScriptDebugger) == 0xC4 ? 1 : -1];
