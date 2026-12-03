#pragma once
#include <windows.h>

#include "ECBase/ECString.h"

#include "CVirtualMachineCmdImplementer.h"

class CClientVirtualMachineCommands : public CVirtualMachineCmdImplementer
{
  public:
    // a command handler, called as (this, commandId, parameterCount)
    typedef int (CClientVirtualMachineCommands::*CommandHandler)(int, int);

    CClientVirtualMachineCommands();
    virtual ~CClientVirtualMachineCommands();
    virtual void InitializeCommands();
    virtual int ExecuteCommand(int commandId, int parameterCount);
    virtual void ReportMessage(void *text);
    virtual void ReportError(void *scriptName, int error);
    virtual void *CreateGameDefinedStructure(int type);
    virtual void DestroyGameDefinedStructure(int type, void *obj);
    virtual int CompareGameDefinedStructure(int type, void *a, void *b);
    virtual void *CopyGameDefinedStructure(int structureType, void *source);
    virtual int SaveGameDefinedStructure(int type, void *structure, void *gff, void *gffStruct)
    {
        return 0;
    }
    virtual int LoadGameDefinedStructure(int type, void **out, void *reader, int fieldId)
    {
        return 0;
    }
    virtual int WaitFor(void *state, float seconds);
    virtual int WaitUntil(void *state, int delay);
    virtual int GetWaitUntilTimeout();
    virtual void vf3C(int);
    virtual int vf40();
    virtual ECBase::ECString GetGameDefinedStructureName(int type);
    virtual ECBase::ECString GetGameDefinedStructureDisplayName(int type);
    virtual void DescribeGameDefinedStructure(int a1, void *a2, int *out, void **a4, void **a5);
    virtual void DescribeObject(unsigned int objectId, int *status, void **outLabel, void **outValue);
    virtual int ConnectDebugger();
    virtual void DisconnectDebugger();
    virtual int SendToDebugger(void *buffer, int length);
    virtual int ReceiveFromDebugger(void *buffer, void *length);
    virtual void vf64();
    void LogScriptOutput(void *message, int logChannel);
    static int __stdcall PopCreaturePropertyValue(void *out);
    int AddCommand(int commandId, int paramCount);
    CommandHandler *commandTable;
    int waitUntilTimeout;
    int waitUntilDone;
};
