#include <windows.h>
// CRules.h omits the nonvirtual lookup defined at 0x004E0590.
#define LoadEnvironmentTables() LoadEnvironmentTables(); void* FindTableByName(void* name)
#include "CRules.h"
#undef LoadEnvironmentTables
namespace table_interface {
#include "C2DASource.h"
}
#define STDWSTRING_GS_BUFFER
#include "StdWString.h"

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
        table = static_cast<C2DASource*>(store->FindTableByName(&name));
    }
    if (table != 0) {
        // Slot 0x14 returns the row count in the game ABI.
        typedef int (__thiscall *RowCount)(table_interface::C2DASource*);
        table_interface::C2DASource* source = reinterpret_cast<table_interface::C2DASource*>(table);
        value = (*reinterpret_cast<RowCount**>(source))[5](source);
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    return 0;
}
