#pragma once

namespace ECBase
{
class ECString;
}
class Command;
class CResGFF;
class CVirtualMachineScript;

class CVirtualMachineCmdImplementer
{
  public:
    CVirtualMachineCmdImplementer()
    {
    }
    virtual ~CVirtualMachineCmdImplementer()
    {
    }
    virtual void InitializeCommands() = 0;
    virtual int ExecuteCommand(int commandId, int parameterCount) = 0;
    virtual void ReportMessage(ECBase::ECString *text) = 0;
    virtual void ReportError(ECBase::ECString *scriptName, int error) = 0;
    virtual void *CreateGameDefinedStructure(int type) = 0;
    virtual void DestroyGameDefinedStructure(int type, void *obj) = 0;
    virtual int CompareGameDefinedStructure(int type, void *a, void *b) = 0;
    virtual void *CopyGameDefinedStructure(int type, void *source) = 0;
    virtual int SaveGameDefinedStructure(int type, void *structure, CResGFF *gff, unsigned int *gffStruct) = 0;
    virtual int LoadGameDefinedStructure(int type, void **out, CResGFF *gff, unsigned int *gffStruct) = 0;
    virtual int WaitFor(CVirtualMachineScript *state, float seconds)
    {
        return 0;
    }
    virtual int WaitUntil(CVirtualMachineScript *state, int delay)
    {
        return 0;
    }
    virtual int GetWaitUntilDelay();
    virtual int GetWaitUntilTimeout();
    virtual void vf3C(int)
    {
    }
    virtual int vf40()
    {
        return 0;
    }
    virtual ECBase::ECString GetGameDefinedStructureName(int type) = 0;
    virtual ECBase::ECString GetGameDefinedStructureDisplayName(int type) = 0;
    virtual void DescribeGameDefinedStructure(int a1, void *a2, int *out, ECBase::ECString **a4,
                                              ECBase::ECString **a5) = 0;
    virtual void DescribeObject(unsigned int objectId, int *status, ECBase::ECString **outLabel,
                                ECBase::ECString **outValue) = 0;
    virtual int ConnectDebugger() = 0;
    virtual void DisconnectDebugger() = 0;
    virtual void SendToDebugger(char *buffer, int length) = 0;
    virtual int ReceiveFromDebugger(char **buffer, int *length) = 0;
    virtual void vf64() = 0;
    // 0x0065AC40. Common base inferred from client slot 0x91 and server slot 0x27C.
    int OPENITEMUPGRADEGUI(int commandId, int argumentCount);
    // 0x0066E3A0 (ret 4): releases *command through the client app's command pool
    // (g_clientExoApp->aiMaster->commandHandler); never reads this, though every
    // ScriptCommand and ClientScriptCommand handler passes its own
    __declspec(noalias) void ReleaseCommand(Command **command);
    int selfValid;
    unsigned int selfId;
};
