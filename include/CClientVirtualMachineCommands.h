#pragma once
#include <windows.h>

#include "ECBase/ECString.h"

#include "CVirtualMachineCmdImplementer.h"
class CVirtualMachineScript;

class __single_inheritance CClientVirtualMachineCommands : public CVirtualMachineCmdImplementer
{
  public:
    typedef int (CClientVirtualMachineCommands::*CommandHandler)(int, int);
    CClientVirtualMachineCommands();
    virtual ~CClientVirtualMachineCommands();
    virtual void InitializeCommands();
    virtual int ExecuteCommand(int commandId, int parameterCount);
    virtual void ReportMessage(ECBase::ECString *text);
    virtual void ReportError(ECBase::ECString * scriptName, int error);
    virtual void *CreateGameDefinedStructure(int type);
    virtual void DestroyGameDefinedStructure(int type, void *obj);
    virtual int CompareGameDefinedStructure(int type, void *a, void *b);
    virtual void *CopyGameDefinedStructure(int structureType, void *source);
    virtual int SaveGameDefinedStructure(int type, void *structure, CResGFF *gff, unsigned int *gffStruct)
    {
        return 0;
    }
    virtual int LoadGameDefinedStructure(int type, void **out, CResGFF *gff, unsigned int *gffStruct)
    {
        return 0;
    }
    virtual int WaitFor(CVirtualMachineScript * state, float seconds);
    virtual int WaitUntil(CVirtualMachineScript * state, int delay);
    virtual int GetWaitUntilTimeout();
    virtual void vf3C(int);
    virtual int vf40();
    virtual ECBase::ECString GetGameDefinedStructureName(int type);
    virtual ECBase::ECString GetGameDefinedStructureDisplayName(int type);
    virtual void DescribeGameDefinedStructure(int a1, void *a2, int *out, ECBase::ECString **a4, ECBase::ECString **a5);
    virtual void DescribeObject(unsigned int objectId, int *status, ECBase::ECString **outLabel, ECBase::ECString **outValue);
    virtual int ConnectDebugger();
    virtual void DisconnectDebugger();
    virtual void SendToDebugger(char *buffer, int length);
    virtual int ReceiveFromDebugger(char **buffer, int *length);
    virtual void vf64();
    void LogScriptOutput(ECBase::ECString *message, int logChannel);
    static int __stdcall PopCreaturePropertyValue(float *out);
    int AddCommand(int a, int paramCount);
    CommandHandler *commandTable;
    int waitUntilTimeout;
    int waitUntilDone;
};
