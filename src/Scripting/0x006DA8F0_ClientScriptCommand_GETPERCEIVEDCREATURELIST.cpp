#include <windows.h>

namespace std {
template<class T> class vector;
template<> class vector<void*> {
public:
    int pad[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    vector& operator=(const vector& other);
};
}

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPopInteger(int* out);
    int StackPushArray(void* arr);
};

extern CVirtualMachine* g_VirtualMachine;

class ScriptArray {
public:
    int pad[2];
    ScriptArray(void* objectVector);
    ~ScriptArray();
};

class ScriptBackend {
public:
    std::vector<void*> ForScript_GetPerceivedCreatureList(int mode);
};

class CClientObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual ScriptBackend* GetBackend();
};

class CClientExoApp {
public:
    CClientObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

void operator_delete(void* p);

class ClientScriptCommand {
public:
    int GETPERCEIVEDCREATURELIST(int commandId, int argumentCount);
};

// FUNCTION: 0x006DA8F0
int ClientScriptCommand::GETPERCEIVEDCREATURELIST(int commandId, int argumentCount)
{
    unsigned int objectId;
    int mode;
    if (g_VirtualMachine->StackPopObject(&objectId) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&mode) == 0)
        return -0x27f;
    std::vector<void*> list(0);
    CClientObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0) {
        if (obj->GetBackend() != 0) {
            list = obj->GetBackend()->ForScript_GetPerceivedCreatureList(mode);
        }
    }
    ScriptArray* arr = new ScriptArray(&list);
    if (g_VirtualMachine->StackPushArray(arr) == 0)
        return -0x27e;
    if (arr != 0) {
        arr->~ScriptArray();
        operator_delete(arr);
    }
    return 0;
}
