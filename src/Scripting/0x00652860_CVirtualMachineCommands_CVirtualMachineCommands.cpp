#include "CVirtualMachineCmdImplementer.h"  // verified class header (tools/adopt.py)
void operator delete(void* p) throw();

class CVirtualMachineCommands : public CVirtualMachineCmdImplementer {
public:
    void** commandTable;
    virtual ~CVirtualMachineCommands() throw();
    virtual void InitializeCommands();
    virtual int ExecuteCommand(int commandId, int parameterCount);
    virtual void ReportMessage(void* text);
    virtual void ReportError(void* scriptName, int error);
    virtual void* CreateGameDefinedStructure(int type);
    virtual void DestroyGameDefinedStructure(int type, void* obj);
    virtual int CompareGameDefinedStructure(int type, void* a, void* b);
    virtual void* CopyGameDefinedStructure(int type, void* source);
    virtual int SaveGameDefinedStructure(int type, void* structure, void* gff, void* gffStruct);
    virtual int LoadGameDefinedStructure(int type, void** out, void* reader, int fieldId);
    virtual ECBase::ECString GetGameDefinedStructureName(int type);
    virtual ECBase::ECString GetGameDefinedStructureDisplayName(int type);
    virtual int DescribeGameDefinedStructure(int a1, int a2, int* out, int a4, int a5);
    virtual void DescribeObject(unsigned int objectId, int* status, void** outLabel, void** outValue);
    virtual int ConnectDebugger();
    virtual void DisconnectDebugger();
    virtual int SendToDebugger(void* buffer, int length);
    virtual int ReceiveFromDebugger(void* buffer, void* length);
    virtual void vf64();
};

// FUNCTION: 0x00652860
CVirtualMachineCommands::~CVirtualMachineCommands() throw()
{
    if (commandTable != 0) {
        operator delete(commandTable);
        commandTable = 0;
    }
}
