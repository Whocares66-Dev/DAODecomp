// Candidate for 0x00A2DE20 CVirtualMachine::PushScript.

#include "CVirtualMachineScript.h"  // verified class header (tools/adopt.py)
class CVirtualMachine
{
public:
    int pad0[0x64 / 4];
    int nestingLevel;
    CVirtualMachineScript scripts[10];
    int LoadScript(ECBase::ECString* path);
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

    ECBase::ECString& (ECBase::ECString::*assign)(const ECBase::ECString&) = &ECBase::ECString::operator=;
    (scripts[nestingLevel].name.*assign)(scriptState->name);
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

    scripts[nestingLevel].unk214 = scriptState->unk214;
    if (scriptState->code != 0) {
        scripts[nestingLevel].code = scriptState->code;
        scripts[nestingLevel].codeSize = scriptState->codeSize;
    }

    *(int*)scriptState = 0;
    scriptState->code = 0;
    return 0;
}
