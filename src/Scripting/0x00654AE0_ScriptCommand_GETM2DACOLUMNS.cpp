#include <windows.h>

class C2DASource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual int GetColumnCount();
};

class GdaStore {
public:
    C2DASource* FindTable(int tableId);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
};

extern CRules* g_rules;

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETM2DACOLUMNS(int, int);
};

// FUNCTION: 0x00654AE0
int ScriptCommand::GETM2DACOLUMNS(int, int)
{
    int id = -1;
    int count = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable(id);
    if (table != 0)
        count = table->GetColumnCount();
    return g_pVirtualMachine->StackPushInteger(count) != 0 ? 0 : -638;
}
