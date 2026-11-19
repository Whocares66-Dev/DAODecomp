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
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void GetIntByRowIndex(int rowIndex, unsigned int key, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
    void* FindTableByName(void* name);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
};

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
        table = s->FindTable(tableIdx);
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
