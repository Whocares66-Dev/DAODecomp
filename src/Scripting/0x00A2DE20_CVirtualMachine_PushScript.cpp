// Candidate for 0x00A2DE20 CVirtualMachine::PushScript.

namespace std {
class wstring {
public:
    int pad[7];
    wstring& operator=(const wstring& other);
};
}

class CVirtualMachineStack;

class CVirtualMachineScript
{
public:
    CVirtualMachineStack* savedStack;
    int savedSp;
    int startAddress;
    int savedReturnDepth;
    int savedReturnAddresses[128];
    int savedLevelBaseDepth;
    int field_0x214;
    unsigned char* code;
    int codeSize;
    std::wstring name;
    int pad;
};

class CVirtualMachine
{
public:
    int pad0[0x64 / 4];
    int nestingLevel;
    CVirtualMachineScript scripts[10];
    int LoadScript(std::wstring* path);
    int PushScript(CVirtualMachineScript* scriptState);
};

// FUNCTION: 0x00A2DE20
int CVirtualMachine::PushScript(CVirtualMachineScript* scriptState)
{
    if (scriptState->code == 0) {
        int r = LoadScript(&scriptState->name);
        if (r != 0) {
            return r;
        }
    }
    else {
        nestingLevel = nestingLevel + 1;
        if (nestingLevel >= 10) {
            nestingLevel = nestingLevel - 1;
            return -0x279;
        }
    }

    scripts[nestingLevel].name = scriptState->name;
    scripts[nestingLevel].savedStack = scriptState->savedStack;
    scripts[nestingLevel].savedSp = scriptState->savedSp;
    scripts[nestingLevel].startAddress = scriptState->startAddress;
    scripts[nestingLevel].savedReturnDepth = scriptState->savedReturnDepth;
    scripts[nestingLevel].savedLevelBaseDepth = scriptState->savedLevelBaseDepth;

    int i = 0;
    do {
        scripts[nestingLevel].savedReturnAddresses[i] = scriptState->savedReturnAddresses[i];
        scripts[nestingLevel].savedReturnAddresses[i + 1] = scriptState->savedReturnAddresses[i + 1];
        scripts[nestingLevel].savedReturnAddresses[i + 2] = scriptState->savedReturnAddresses[i + 2];
        scripts[nestingLevel].savedReturnAddresses[i + 3] = scriptState->savedReturnAddresses[i + 3];
        i = i + 4;
    } while (i < 0x80);

    scripts[nestingLevel].field_0x214 = scriptState->field_0x214;
    if (scriptState->code != 0) {
        scripts[nestingLevel].code = scriptState->code;
        scripts[nestingLevel].codeSize = scriptState->codeSize;
    }

    *(int*)scriptState = 0;
    scriptState->code = 0;
    return 0;
}
