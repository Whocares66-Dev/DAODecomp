// Candidate for 0x00652D60 CVirtualMachineCommands::CreateGameDefinedStructure.

#include "CommandPool.h"  // verified class header (tools/adopt.py)
#include "CScriptLocation.h"  // verified class header (tools/adopt.py)
class CScriptEvent {
public:
    char pad0[0x50];
    CScriptEvent();
};



class CGameEffect {
public:
    char pad0[0x7c];
    CGameEffect(int flags);
};



struct AiMaster {
    char pad0[0x6c];
    CommandPool* commandHandler;
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AiMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachineCommands {
public:
    virtual ~CVirtualMachineCommands();
    virtual void InitializeCommands();
    virtual int ExecuteCommand(int index, int arg);
    virtual void ReportMessage(void* text);
    virtual void ReportError(void* scriptName, int error);
    int selfValid;
    unsigned int selfId;
    void** commandTable;
    void* CreateGameDefinedStructure(int type);
};

// FUNCTION: 0x00652D60
void* CVirtualMachineCommands::CreateGameDefinedStructure(int type)
{
    if (type == 0) {
        return new CScriptEvent();
    }
    if (type == 1) {
        return new CScriptLocation();
    }
    if (type == 2) {
        void* result = 0;
        CClientExoApp* app = g_clientExoApp;
        AiMaster* ai = app->aiMaster;
        CommandPool* h = ai->commandHandler;
        if (h != 0) {
            result = h->New();
        }
        return result;
    }
    if (type == 3) {
        return new CGameEffect(0);
    }
    if (type == 4) {
        return new CGameEffect(0);
    }
    return 0;
}
