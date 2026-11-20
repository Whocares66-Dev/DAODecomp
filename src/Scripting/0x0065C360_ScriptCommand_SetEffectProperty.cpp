#include <windows.h>

class CGameEffect {
public:
    virtual ~CGameEffect();
    int pad4[12];
    int animation;   // +0x34
    int pad38;
    int flags;       // +0x3c
    int pad40;
    int abilityId;   // +0x44
    void SetCreator(int id);
};

class CVirtualMachine {
public:
    int StackPopInteger(int* out);
    int StackPopObject(int* out);
    int StackPopEngineStructure(int a, CGameEffect** out);
    int StackPushEngineStructure(int a, CGameEffect* b);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int SETLOCATION(int, int);
    int SETEFFECTPROPERTY(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065C360
int ScriptCommand::SETEFFECTPROPERTY(int prop, int)
{
    CGameEffect* eff;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(3, &eff) == 0)
        return -639;
    if (prop != 0x265) {
        if (g_pVirtualMachine->StackPopInteger(&value) == 0)
            return -638;
    } else {
        int obj;
        if (g_pVirtualMachine->StackPopObject(&obj) == 0)
            return -638;
        value = obj;
    }
    if (eff != 0) {
        switch (prop) {
        case 0x261:
            eff->flags = value;
            break;
        case 0x263:
            eff->animation = value;
            break;
        case 0x26d:
            eff->abilityId = value;
            break;
        case 0x265:
            eff->SetCreator(value);
            break;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(3, eff) == 0)
        return -638;
    if (eff != 0)
        delete eff;
    return 0;
}
