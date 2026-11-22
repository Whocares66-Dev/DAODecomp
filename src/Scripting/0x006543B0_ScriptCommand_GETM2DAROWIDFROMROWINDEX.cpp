#include <windows.h>
#include "C2DASource.h"  // verified class header (tools/adopt.py)
// CRules.h embeds a partial table interface; retain the complete interface above.
#define C2DASource CRulesC2DASource
// Supplement the store's missing nonvirtual declaration; its layout is unchanged.
#define LoadEnvironmentTables() LoadEnvironmentTables(); void* FindTableByName(void* name)
#include "CRules.h"  // verified class header (tools/adopt.py)
#undef LoadEnvironmentTables
#undef C2DASource

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}



class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CRules* g_rules;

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
    int unk0;
    int mode;
};

// FUNCTION: 0x006543B0
int ScriptCommand::GETM2DAROWIDFROMROWINDEX(int, int argc)
{
    int tableIdx = -1;
    if (g_pVirtualMachine->StackPopInteger(&tableIdx) == 0)
        return -639;
    int rowIdx = 0;
    if (g_pVirtualMachine->StackPopInteger(&rowIdx) == 0)
        return -639;
    std::wstring name;
    if (argc > 2) {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return -639;
    }
    C2DASource* table;
    if (tableIdx != -1) {
        GdaStore* s = g_rules->gdaStore;
        table = (C2DASource*)s->FindTable(tableIdx);
    } else {
        GdaStore* s = g_rules->gdaStore;
        table = (C2DASource*)s->FindTableByName(&name);
    }
    int outRow = -1;
    if (table != 0)
        table->GetIntByRowIndex(rowIdx, 0x66fbc936, &outRow);
    if (g_pVirtualMachine->StackPushInteger(outRow) == 0)
        return -638;
    return 0;
}
