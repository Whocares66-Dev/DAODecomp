#include <windows.h>
namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    wstring(const char* s);
    ~wstring();
    wstring& operator=(const wstring& s);
};
}
class ScriptVariableKey {
public:
    void* ScriptVariableKey_wstring(void* table, std::wstring* name, int mode);
    int pad[2];
};
class ScriptVariableTable {
public:
    int ForScript_GetLocalInt(const void* key);
    float ForScript_GetLocalFloat(const void* key);
    std::wstring ForScript_GetLocalString(const void* key);
};
class GameObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual char* vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual char* vslot18();
    virtual char* vslot1C();
    int unk04[4];
    unsigned char type;
};
class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};
class CVirtualMachine {
public:
    void* GetDword_0x0();
    int StackPopObject(int* out);
    int StackPopString(std::wstring* s);
    int StackPushInteger(int value);
    int StackPushFloat(float value);
    int StackPushString(std::wstring* s);
};
extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;
class ClientScriptCommand {
public:
    int GETLOCALSTRING(int commandId, int argumentCount);
};
// FUNCTION: 0x006D6210
int ClientScriptCommand::GETLOCALSTRING(int commandId, int argumentCount)
{
    std::wstring name;
    int ival = 0;
    float fval = 0.0f;
    std::wstring result("");
    int objectId;
    if (!g_VirtualMachine->StackPopObject(&objectId)) return -0x27f;
    if (!g_VirtualMachine->StackPopString(&name)) return -0x27f;
    ScriptVariableTable* backend = 0;
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(objectId);
    if (obj != 0) {
        if (obj->type == 4) { char* p = obj->vslot08(); backend = (ScriptVariableTable*)(p + 0x260); }
        else if (obj->type == 3) { char* p = obj->vslot1C(); backend = (ScriptVariableTable*)(p + 0x394); }
        else if (obj->vslot18() != 0) { char* p = obj->vslot18(); backend = (ScriptVariableTable*)(p + 0x2e0); }
    }
    if (commandId == 0x59) {
        if (backend != 0) {
            ScriptVariableKey key;
            key.ScriptVariableKey_wstring(g_VirtualMachine->GetDword_0x0(), &name, 1);
            ival = backend->ForScript_GetLocalInt(&key);
        }
        if (g_VirtualMachine->StackPushInteger(ival) == 0) return -0x27e;
    } else if (commandId == 0x5b) {
        if (backend != 0) {
            ScriptVariableKey key;
            key.ScriptVariableKey_wstring(g_VirtualMachine->GetDword_0x0(), &name, 1);
            fval = backend->ForScript_GetLocalFloat(&key);
        }
        if (g_VirtualMachine->StackPushFloat(fval) == 0) return -0x27e;
    } else {
        if (backend != 0) {
            ScriptVariableKey key;
            key.ScriptVariableKey_wstring(g_VirtualMachine->GetDword_0x0(), &name, 1);
            result = backend->ForScript_GetLocalString(&key);
        }
        if (g_VirtualMachine->StackPushString(&result) == 0) return -0x27e;
    }
    return 0;
}
