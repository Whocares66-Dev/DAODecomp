#pragma once
#include <windows.h>

namespace std {
struct wstring {
    wstring();
    wstring(const char* text);
    ~wstring();
    wstring& operator=(const wstring& other);
    void append(const void* right);
    int pad0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } storage;
    int size;
    unsigned int capacity;
};
}

#include "CVirtualMachineCmdImplementer.h"

class CClientVirtualMachineCommands : public CVirtualMachineCmdImplementer {
public:
    CClientVirtualMachineCommands();
    virtual ~CClientVirtualMachineCommands();
    virtual void InitializeCommands();
    virtual int ExecuteCommand(int commandId, int parameterCount);
    virtual void ReportMessage(void* text);
    virtual void ReportError(void* scriptName, int error);
    virtual void* CreateGameDefinedStructure(int type);
    virtual void DestroyGameDefinedStructure(int type, void* obj);
    virtual int CompareGameDefinedStructure(int type, void* a, void* b);
    virtual void* CopyGameDefinedStructure(int structureType, void* source);
    virtual int SaveGameDefinedStructure(int type, void* structure, void* gff, void* gffStruct);
    virtual int LoadGameDefinedStructure(int type, void** out, void* reader, int fieldId);
    virtual int WaitFor(void* state, float seconds);
    virtual int WaitUntil(void* state, int delay);
    virtual int GetWaitUntilTimeout();
    virtual void vf3C(int);
    virtual int vf40();
    virtual std::wstring GetGameDefinedStructureName(int type);
    virtual std::wstring GetGameDefinedStructureDisplayName(int type);
    virtual int DescribeGameDefinedStructure(int a1, int a2, int *out, int a4, int a5);
    virtual void DescribeObject(unsigned int objectId, int* status, void** outLabel, void** outValue);
    virtual int ConnectDebugger();
    virtual void DisconnectDebugger();
    virtual int SendToDebugger(void* buffer, int length);
    virtual int ReceiveFromDebugger(void* buffer, void* length);
    virtual void vf64();
    void LogScriptOutput(void* message, int logChannel);
    static int __stdcall PopCreaturePropertyValue(void* out);
    static int __stdcall AddCommand(int a, int paramCount);
    void** commandTable;
    int waitUntilTimeout;
    int waitUntilDone;
};
