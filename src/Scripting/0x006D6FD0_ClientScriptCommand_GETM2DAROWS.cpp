// CRules.h still embeds the shorter C2DASource declaration.
namespace TableInterface {
#include "C2DASource.h"
}
#include <windows.h>
// Complete the store interface locally with the signature from 0x004E0590.
#define LoadEnvironmentTables() LoadEnvironmentTables(); void* FindTableByName(void* name)
#include "CRules.h"
#undef LoadEnvironmentTables
#define STDWSTRING_GS_BUFFER
#include "StdWString.h"

class CVirtualMachine {
public:
    int StackPopInteger(int* out);
    int StackPopString(std::wstring* out);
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
    int GETM2DAROWS(int commandId, int argumentCount);
private:
    int unk04[4];
    int unk14;
};

// FUNCTION: 0x006D6FD0
int ClientScriptCommand::GETM2DAROWS(int commandId, int argumentCount)
{
    int tableId = -1;
    int value = 0;
    std::wstring name;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return -0x27f;
    if (argumentCount > 1) {
        if (g_VirtualMachine->StackPopString(&name) == 0)
            return -0x27f;
    }
    C2DASource* table;
    if (tableId != -1)
        table = g_rules->gdaStore->FindTable(tableId);
    else {
        CRules* rules = g_rules;
        GdaStore* store = rules->gdaStore;
        table = static_cast<C2DASource*>(store->FindTableByName(&name));
    }
    if (table != 0) {
        // vf14 returns the row count in EAX in the game ABI.
        typedef int (__thiscall *RowCount)(TableInterface::C2DASource*);
        TableInterface::C2DASource* source =
            reinterpret_cast<TableInterface::C2DASource*>(table);
        value = (*reinterpret_cast<RowCount**>(source))[0x14 / sizeof(void*)](source);
    }
    if (g_VirtualMachine->StackPushInteger(value) == 0)
        return -0x27e;
    return 0;
}
