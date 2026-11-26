#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include "VC8StringOperations.h"
#include <windows.h>
#include "GUI/PrintToLogWindowMessage.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"

// The verified string header omits the default constructor at 0x004C0D90.
// Inherit its layout and destructor, and bind only that omitted entry.
class FUN_004C0D90 : public std::wstring {
public:
    FUN_004C0D90();
};
#pragma comment(linker, "/alternatename:??0FUN_004C0D90@@QAE@XZ=??0wstring@std@@QAE@XZ")

namespace Messages {
bool Send(void* param_1, void* param_2);
}

class CClientExoAppData {
public:
    char pad[0x158];
    void* guiSystem; __forceinline void* GetGUI() { return guiSystem; }
};

class CClientExoApp {
public:
    CClientExoAppData CClientExoApp_data;
};

extern CClientExoApp* g_clientExoApp;

class TokenObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void SetValue(ECBase::ECString* value);
};

namespace SmartData {
class TokenManager {
public:
    static TokenManager* Get();
    TokenObject* Find(ECBase::ECString* key, int hint);
};
}

// From src/Scripting/0x006D4230_ClientScriptCommand_PRINTTOLOGWINDOW.cpp
// FUNCTION: 0x006D4230
int ClientScriptCommand::PRINTTOLOGWINDOW(int id, int nArgs)
{
    FUN_004C0D90 text;
    if (g_VirtualMachine->StackPopString((ECBase::ECString *)&text) == 0)
        return -0x27f;
    FUN_004C0D90 logType;
    if (nArgs >= 2) {
        if (g_VirtualMachine->StackPopString((ECBase::ECString *)&logType) == 0)
            return -0x27f;
    }
    Messages::Send(&GUI::PrintToLogWindowMessage(text, logType, true), g_clientExoApp->CClientExoApp_data.GetGUI());
    return 0;
}

// From src/Scripting/0x006D4B30_ClientScriptCommand_SETSTRINGTOKEN.cpp
// FUNCTION: 0x006D4B30
int ClientScriptCommand::SETSTRINGTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString name;
    ECBase::ECString value;
    int found = 0;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&value) == 0)
        return -0x27f;
    TokenObject* obj = SmartData::TokenManager::Get()->Find(&name, 0);
    if (obj != 0) {
        obj->SetValue(&value);
        found = 1;
    }
    if (g_VirtualMachine->StackPushInteger(found) == 0)
        return -0x27e;
    return 0;
}
