#pragma once
#include <stddef.h>
#include "ECBase/ECString.h"
#include "Resources.h"

class CVirtualMachine;

// The script debugger (0xC4 bytes, built by CVirtualMachine::RunDebugSession 0x00A2D9C0).
class ScriptDebugger {
public:
    static bool LaunchDebugServer();                                                        // 0x004027F0
    void EndSession();                                                                      // 0x00A3D220
    int ReadInt(int* pos, unsigned int* out);                                               // 0x00A3D270
    int ReadString(int* pos, ECBase::ECString* out);                                        // 0x00A3D2C0
    void ToggleExpanded(ECBase::ECString name);                                             // 0x00A3D370
    static char* __stdcall FindLineEnd(char* text, unsigned int length, unsigned int pos,
                                       unsigned int* outNext, int skipTerminator);          // 0x00A3D420
    int FindFunction(int offset);                                                           // 0x00A3D490
    int FindLine(int offset, int exact);                                                    // 0x00A3D4C0
    int FindNextVariableInScope(int file, int offset, int minStackOffset);                  // 0x00A3D580
    int FindFunctionVariable(int file, int n);                                              // 0x00A3D620
    int AllocVariableSlot();                                                                // 0x00A3D690
    int FindVariable(void* name, void* type, int stackSlot);                                // 0x00A3DC20
    ScriptDebugger();                                                                       // 0x00A3DCA0
    ~ScriptDebugger();                                                                      // 0x00A3DDA0
    int LoadResource(void* name, void* outData, void* outSize, void* owner);                // 0x00A3E1B0
    unsigned int GetTypeSize(const ECBase::ECString& type);                                 // 0x00A3E2C0
    ECBase::ECString GetTypeName(const ECBase::ECString& type);                             // 0x00A3E3A0
    ECBase::ECString FormatValue(int slot, const ECBase::ECString& type);                   // 0x00A3E500
    int GetFrameLocalsSize(int file, int offset);                                           // 0x00A3E6A0
    ECBase::ECString FormatVariable(int slot, const ECBase::ECString& name,
                                    const ECBase::ECString& type);                          // 0x00A3E790
    ECBase::ECString FormatFrame(int file, int offset, int slot);                           // 0x00A3E890
    void SendCallStack();                                                                   // 0x00A3EB50
    void SendVariable(ECBase::ECString* id, ECBase::ECString* name,
                      ECBase::ECString* valueText, ECBase::ECString* type, int stackSlot);  // 0x00A3EDB0
    void SendFrameVariables(int frame);                                                     // 0x00A3F6F0
    void SendStringLists();                                                                 // 0x00A3FC30
    void SendSource(ECBase::ECString file, int line);                                       // 0x00A3FF30
    int SelectFrame(int frame, int mode);                                                   // 0x00A40210
    int ResumeExecution(unsigned int mode);                                                 // 0x00A403B0
    int ProcessCommand(int* pos);                                                           // 0x00A40450
    int Poll();                                                                             // 0x00A406D0

    CVirtualMachine* owner;         // +0x00
    int* programCounter;            // +0x04
    unsigned char* buf08;           // +0x08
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
    Resources res;                  // +0xBC
    int curFrame;                   // +0xC0
};

typedef char ScriptDebugger_off_text[offsetof(ScriptDebugger, text) == 0xA0 ? 1 : -1];
typedef char ScriptDebugger_off_res[offsetof(ScriptDebugger, res) == 0xBC ? 1 : -1];
typedef char ScriptDebugger_off_curFrame[offsetof(ScriptDebugger, curFrame) == 0xC0 ? 1 : -1];
typedef char ScriptDebugger_size[sizeof(ScriptDebugger) == 0xC4 ? 1 : -1];
