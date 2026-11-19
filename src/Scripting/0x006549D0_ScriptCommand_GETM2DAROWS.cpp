#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual int vf14();
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
    C2DASource* FindTableByName(std::wstring* name);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CRules* g_rules;

class ScriptCommand {
public:
    int GETM2DAROWS(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006549D0
int ScriptCommand::GETM2DAROWS(int, int argc)
{
    int tableId = -1;
    int value = 0;
    std::wstring name;
    if (g_pVirtualMachine->StackPopInteger(&tableId) == 0)
        return -639;
    if (argc > 1) {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return -639;
    }
    C2DASource* table;
    if (tableId != -1)
        table = g_rules->gdaStore->FindTable(tableId);
    else {
        GdaStore* store = g_rules->gdaStore;
        table = store->FindTableByName(&name);
    }
    if (table != 0)
        value = table->vf14();
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    return 0;
}
