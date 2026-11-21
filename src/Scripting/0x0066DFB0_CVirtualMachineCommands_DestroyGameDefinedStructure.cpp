#include "CommandPool.h"  // verified class header (tools/adopt.py)
namespace ECMemory {
void __cdecl operator_delete(void* p);
}

class Stub {
public:
    void NoOp();
};

class GameObject {
public:
    virtual void Destroy(int flags);
};



class CSCommandHandler {
public:
    int pad0;
    CommandPool pool;
};

class AIMaster {
public:
    char pad0[0x6c];
    CSCommandHandler* commandHandler;
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachineCommands {
public:
    int pad0[3];
    void** commandTable;
    void DestroyGameDefinedStructure(int type, void* obj);
};

// FUNCTION: 0x0066DFB0
void CVirtualMachineCommands::DestroyGameDefinedStructure(int type, void* obj)
{
    if (type == 0) {
        if (obj != 0) {
            static_cast<GameObject*>(obj)->Destroy(1);
            return;
        }
        return;
    }
    else if (type == 1) {
        if (obj != 0) {
            reinterpret_cast<Stub*>(obj)->NoOp();
            ECMemory::operator_delete(obj);
        }
        return;
    }
    else if (type == 2) {
        CSCommandHandler* h = g_clientExoApp->aiMaster->commandHandler;
        if (h != 0) {
            void* local = obj;
            h->pool.Release(&local);
            return;
        }
        return;
    }
    else if (type == 3 || type == 4) {
        if (obj != 0) {
            static_cast<GameObject*>(obj)->Destroy(1);
            return;
        }
        return;
    }
}
