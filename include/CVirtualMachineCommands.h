#pragma once

#include "ECBase/ECString.h"
#include "CVirtualMachineCmdImplementer.h"

// The game's script command implementer (0x10 bytes; CClientExoApp::Initialize
// 0x005DBE0A, vftable 0x00B0030C with 26 slots). Its handlers (ScriptCommand,
// ScriptCommand.h) are called through commandTable as thiscall (this,
// commandId, argumentCount).
class __single_inheritance CVirtualMachineCommands : public CVirtualMachineCmdImplementer
{
  public:
    typedef int (CVirtualMachineCommands::*CommandHandler)(int, int);
    virtual ~CVirtualMachineCommands() throw();
    virtual void InitializeCommands();
    virtual int ExecuteCommand(int commandId, int parameterCount);
    virtual void ReportMessage(ECBase::ECString *text);
    virtual void ReportError(ECBase::ECString * scriptName, int error);
    virtual void *CreateGameDefinedStructure(int type);
    virtual void DestroyGameDefinedStructure(int type, void *obj);
    virtual int CompareGameDefinedStructure(int type, void *a, void *b);
    virtual void *CopyGameDefinedStructure(int type, void *source);
    virtual int SaveGameDefinedStructure(int type, void *structure, CResGFF *gff, unsigned int *gffStruct);
    virtual int LoadGameDefinedStructure(int type, void **out, CResGFF *gff, unsigned int *gffStruct);
    virtual ECBase::ECString GetGameDefinedStructureName(int type);
    virtual ECBase::ECString GetGameDefinedStructureDisplayName(int type);
    virtual void DescribeGameDefinedStructure(int a1, void *a2, int *out, ECBase::ECString **a4, ECBase::ECString **a5);
    virtual void DescribeObject(unsigned int objectId, int *status, ECBase::ECString **outLabel, ECBase::ECString **outValue);
    virtual int ConnectDebugger();
    virtual void DisconnectDebugger();
    virtual void SendToDebugger(char *buffer, int length);
    virtual int ReceiveFromDebugger(char **buffer, int *length);
    virtual void vf64();
    int IgnoreCommand(int commandId, int argumentCount);
    void Register(int index, CommandHandler handler, const char *name); // 0x0064DD40
    CommandHandler *commandTable;                                       // +0xC
};
