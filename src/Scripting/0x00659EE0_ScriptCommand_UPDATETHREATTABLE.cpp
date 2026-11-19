#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* v);
    int StackPopFloat(float* v);
};

extern CVirtualMachine* g_pVirtualMachine;

class ThreatTable {
public:
    void ForScript_UpdateThreatTable(unsigned int id, float f);
};

class CCombatData {
public:
    char pad0[0xc];
    ThreatTable threatTable;
};

class CCreature {
public:
    char pad0[0xc60];
    CCombatData* combatData;
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int UPDATETHREATTABLE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00659EE0
int ScriptCommand::UPDATETHREATTABLE(int, int)
{
    int a = -1;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    int c = -1;
    if (g_pVirtualMachine->StackPopObject(&c) == 0)
        return -639;
    float b = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&b) == 0)
        return -639;
    CCreature* cr = g_clientExoApp->GetCreatureById(a);
    if (cr != 0) {
        cr->combatData->threatTable.ForScript_UpdateThreatTable(c, b);
    }
    return 0;
}
