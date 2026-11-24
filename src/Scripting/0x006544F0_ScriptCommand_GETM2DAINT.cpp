#include <windows.h>

#include "ECBase/ECString.h"
#include "CRules.h"

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(ECBase::ECString* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CRules* g_rules;
extern wchar_t DAT_00adee0c[];

class ScriptCommand {
public:
    int RANDOM(int, int);
    int SETCONTROLLABLE(int, int);
    int SETROAMRADIUS(int, int);
    int GETITEMMATERIALPROGRESSION(int, int);
    int GETPREVIOUSCOMMAND(int, int);
    int GETBASEITEMTYPE(int, int);
    int GETCURRENTCOMMAND(int, int);
    int CLEARAMBIENTDIALOGS(int, int);
    int GETCOMMANDBYINDEX(int, int);
    int SETWORLDMAPLOCATIONSTATUS(int, int);
    int PLAYOVERLAYANIMATION(int, int);
    int SETEVENTINTEGER(int, int);
    int SETCOMMANDFLOAT(int, int);
    int SETEVENTLOCATION(int, int);
    int SETEVENTSTRING(int, int);
    int SETEVENTRESOURCE(int, int);
    int SETLOCATION(int, int);
    int GETEVENTRESOURCE(int, int);
    int SETABILITYRESULT(int, int);
    int REGISTEREVENTLISTENER(int, int);
    int GETM2DAROWIDFROMROWINDEX(int, int);
    int GETM2DAINT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006544F0
int ScriptCommand::GETM2DAINT(int, int argc)
{
    unsigned int tableIdx = -1;
    ECBase::ECString name;
    int rowIdx = 0;
    int out = 0;
    ECBase::ECString name2;
    if (g_pVirtualMachine->StackPopInteger((int*)&tableIdx) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&rowIdx) == 0)
        return -639;
    if (argc > 3) {
        if (g_pVirtualMachine->StackPopString(&name2) == 0)
            return -639;
    }
    C2DASource* table = 0;
    if (tableIdx != -1) {
        table = g_rules->gdaStore->FindTable(tableIdx);
    } else {
        GdaStore* store = g_rules->gdaStore;
        table = (C2DASource*)store->FindTableByName(&name2);
    }
    if (table != 0) {
        table->GetIntByRowId(rowIdx, name.Trim(DAT_00adee0c).ToLowerAscii().Crc32(), &out);
    }
    if (g_pVirtualMachine->StackPushInteger(out) == 0)
        return -638;
    return 0;
}
