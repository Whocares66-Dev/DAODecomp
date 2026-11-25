#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "C2DASource.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"






class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct Rules {
    char pad[4];
    GdaStore* gdaStore;
};
extern Rules* g_rules;
extern const wchar_t DAT_00adee0c[];



// FUNCTION: 0x006D54C0
int ClientScriptCommand::GET2DAINT(int commandId, int argumentCount)
{
    ECBase::ECString popped;
    int value = 0;
    int id = -1;
    int row;
    if (g_VirtualMachine->StackPopInteger(&id) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&row) == 0)
        return -0x27f;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable(id);
    if (table != 0) {
        table->GetIntByRowId(row, ((ECBase::ECString*)&((ECBase::ECString*)&popped)->Trim(DAT_00adee0c))->ToLowerAscii().Crc32(), &value);
    }
    if (g_VirtualMachine->StackPushInteger(value) == 0)
        return -0x27e;
    return 0;
}

