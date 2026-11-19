#include <windows.h>

class C2DASource {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual int GetColumnCount();
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
};

class CVirtualMachine {
public:
    int StackPopInteger(int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;
extern CRules* g_rules;

class ClientScriptCommand {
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
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void unk3C(int value);
    int GET2DACOLUMNS(int commandId, int argumentCount);
};

// FUNCTION: 0x006D5850
int ClientScriptCommand::GET2DACOLUMNS(int commandId, int argumentCount)
{
    int columns = 0;
    int tableId = -1;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return -0x27f;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable(tableId);
    if (table != 0)
        columns = table->GetColumnCount();
    int r = g_VirtualMachine->StackPushInteger(columns);
    return r != 0 ? 0 : -0x27e;
}
