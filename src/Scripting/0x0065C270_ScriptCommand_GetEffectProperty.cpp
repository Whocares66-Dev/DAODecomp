#include <windows.h>

class EngineStructure {
public:
    virtual void Release(int flag);
    char pad0[0x1c];
    int f20;
    int f24;
    int f28;
    char pad1[0x14];
    int f40;
    int f44;
};

class Stub {
public:
    int GetDword_0x3C();
    int GetDword_0x34();
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, EngineStructure** out);
    int StackPushInteger(int value);
    int StackPushObject(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETEFFECTPROPERTY(int prop, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065C270
int ScriptCommand::GETEFFECTPROPERTY(int prop, int)
{
    EngineStructure* obj;
    if (g_pVirtualMachine->StackPopEngineStructure(3, &obj) == 0)
        return 0xfffffd81;
    int result = -1;
    if (obj != 0) {
        switch (prop) {
        case 0x25c:
            result = obj->f24;
            break;
        case 0x260:
            result = obj->f28;
            break;
        case 0x266:
            result = obj->f20;
            break;
        case 0x26c:
            result = obj->f44;
            break;
        case 0x25d:
            result = ((Stub*)obj)->GetDword_0x3C();
            break;
        case 0x25f:
            result = ((Stub*)obj)->GetDword_0x34();
            break;
        case 0x264:
            result = obj->f40;
            break;
        }
    }
    if (prop != 0x264) {
        if (g_pVirtualMachine->StackPushInteger(result) == 0)
            return 0xfffffd82;
    } else {
        if (g_pVirtualMachine->StackPushObject(result) == 0)
            return 0xfffffd82;
    }
    if (obj != 0)
        obj->Release(1);
    return 0;
}
