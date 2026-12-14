#pragma once

#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "CVirtualMachineStack.h"
#include "CVirtualMachineScript.h"

class ScriptCache;
struct ResumeRecord;
class ScriptArray;
class ScriptStackValue;
class CVirtualMachineCmdImplementer;
class ScriptVariableNames;

// The script virtual machine (0x198C bytes: the game's and the client's
// machines, CClientExoApp::Initialize 0x005DBA6E / 0x005DBD17; constructor
// 0x00A2FF60). Layout from data/structs.csv; the stack accessors are what every
// script command calls (the value is popped or pushed as the cell type on the
// operand stack says).
class CVirtualMachine
{
  public:
    CVirtualMachine(const ECBase::ECString &compiled, const ECBase::ECString &source, const ECBase::ECString &debug);
    ~CVirtualMachine();

    ScriptVariableNames *GetDword_0x0();               // 0x004621C0, the linker-folded `mov eax,[ecx]` getter (reads
                                                       // variableNames)
    int PopReturnAddress(int *outValue);               // 0x00A2D140
    int PushReturnAddress(int value);                  // 0x00A2D180
    int GetReturnInteger(int *outType, int *outValue); // 0x00A2D1B0
    int StackPeekString(ECBase::ECString **outString, int depth);           // 0x00A2D1E0
    void RequestDebuggerBreak(int value);                                   // 0x00A2D230
    void SetCommandImplementer(CVirtualMachineCmdImplementer *implementer); // 0x00A2D240
    int StackPushInteger(int value);                                        // 0x00A2D650
    int StackPushFloat(float value);                                        // 0x00A2D690
    int StackPushVector(const float *v);                                    // 0x00A2D6D0
    int StackPushString(const ECBase::ECString *s);                         // 0x00A2D730
    int StackPushArray(const ScriptArray *array);                           // 0x00A2D7C0
    int StackPushResource(const ECBase::ECString *s);                       // 0x00A2D890
    int StackPushEngineStructure(int type, void *structure);                // 0x00A2D920
    int StackPushObject(int value);                                         // 0x00A2D980
    void RunDebugSession(int *programCounter);                              // 0x00A2D9C0
    int LoadScript(const ECBase::ECString *scriptName);                     // 0x00A2DC10
    int PushScript(CVirtualMachineScript *scriptState);                     // 0x00A2DE20
    int StackPushNewArray(int arrayType);                                   // 0x00A2F140
    int StackPopInteger(int *out);                                          // 0x00A2F3C0
    int StackPopFloat(float *out);                                          // 0x00A2F410
    int StackPopVector(float *v);                                           // 0x00A2F460
    int StackPopString(ECBase::ECString *out);                              // 0x00A2F4C0
    int StackPopArray(ScriptArray **out);                                   // 0x00A2F520
    int StackPopResource(ECBase::ECString *out);                            // 0x00A2F5F0
    int StackPopEngineStructure(int type, void *out);                       // 0x00A2F650
    int StackPopObject(int *out);                                           // 0x00A2F6D0
    int StackPopValue(ScriptStackValue *value);                             // 0x00A2F720
    int StackPopCells(int count);                                           // 0x00A2F780
    int StackPopCommand(CVirtualMachineScript **out);                       // 0x00A2FD10
    void DeleteScript(CVirtualMachineScript *script);                       // 0x00A30190
    int RunScriptChunk(int *pc, unsigned char *code, int codeSize,
                       ResumeRecord *extra);   // 0x00A301B0
    int RunLoadedScript(int param, char keep); // 0x00A31D00
    int RunScript(const ECBase::ECString &script, int id, int valid,
                  int eventType);                                             // 0x00A31E70
    int RunScriptSituation(CVirtualMachineScript *savedScript, int a, int b); // 0x00A320B0

    ScriptVariableNames *variableNames;         // +0x0, zeroed by the constructor; the
                                                // key table of ScriptVariableKey
    ECBase::ECString compiledExtension;         // +0x4
    ECBase::ECString sourceExtension;           // +0x20
    ECBase::ECString debugExtension;            // +0x3C
    int returnType;                             // +0x58
    int returnValue;                            // +0x5C
    int instructionCount;                       // +0x60
    int nestingLevel;                           // +0x64
    CVirtualMachineScript scripts[10];          // +0x68, one per nesting level
    int selfValid[10];                          // +0x16E8
    int selfId[10];                             // +0x1710
    CVirtualMachineStack stack;                 // +0x1738
    int returnDepth;                            // +0x1750
    int levelBaseDepth;                         // +0x1754
    unsigned char balancedRun;                  // +0x1758
    int returnAddresses[128];                   // +0x175C
    int resumeAddress;                          // +0x195C
    int stateLocalsBytes;                       // +0x1960
    int stateGlobalsBytes;                      // +0x1964
    CVirtualMachineCmdImplementer *implementer; // +0x1968
    int debuggerBreakRequested;                 // +0x196C
    int unk1970;                                // +0x1970
    ScriptCache *scriptCache;                   // +0x1974
    ECBase::ECDynArray<char> stringScratch;     // +0x1978
    int profiling;                              // +0x1988
};

extern CVirtualMachine *g_pVirtualMachine; // the game's machine
extern CVirtualMachine *g_VirtualMachine;  // the client's machine
