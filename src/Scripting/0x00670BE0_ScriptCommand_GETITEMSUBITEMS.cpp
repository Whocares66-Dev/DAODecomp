#include <windows.h>

namespace std {
template<class T> class vector {
public:
    int pad[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class CItem {
public:
    char pad0[0x4bc];
    Stub stub;
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

class ScriptArray {
public:
    int pad[2];
    ScriptArray(void* objectVector);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPushArray(int* param);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETITEMSUBITEMS(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00670BE0
int ScriptCommand::GETITEMSUBITEMS(int, int)
{
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CItem* item = (CItem*)g_clientExoApp->GetItemById(id);
    if (item != 0) {
        void* addr = item->stub.GetAddress_0xC();
        ScriptArray* arr = new ScriptArray(addr);
        if (g_pVirtualMachine->StackPushArray((int*)arr) == 0)
            return -638;
    } else {
        std::vector<void*> list(0);
        ScriptArray* arr2 = new ScriptArray(&list);
        if (g_pVirtualMachine->StackPushArray((int*)arr2) == 0)
            return -638;
    }
    return 0;
}
