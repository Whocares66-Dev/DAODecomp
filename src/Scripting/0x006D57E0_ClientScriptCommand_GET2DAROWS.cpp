#include <windows.h>
#include "C2DASource.h"  // verified class header (tools/adopt.py)
// CRules.h embeds a shorter legacy C2DASource declaration.
#define C2DASource CRulesC2DASource
#include "CRules.h"  // verified class header (tools/adopt.py)
#undef C2DASource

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
    int GET2DAROWS(int commandId, int argumentCount);
};

// FUNCTION: 0x006D57E0
int ClientScriptCommand::GET2DAROWS(int commandId, int argumentCount)
{
    void* rows = 0;
    int tableId = -1;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return -0x27f;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = reinterpret_cast<C2DASource*>(store->FindTable(tableId));
    if (table != 0)
    {
        // vf14 returns the row count in this implementation despite its void declaration.
        typedef void* (__thiscall *RowCountMethod)(C2DASource*);
        rows = reinterpret_cast<RowCountMethod>((*reinterpret_cast<void***>(table))[5])(table);
    }
    int r = g_VirtualMachine->StackPushInteger((int)rows);
    return r != 0 ? 0 : -0x27e;
}
