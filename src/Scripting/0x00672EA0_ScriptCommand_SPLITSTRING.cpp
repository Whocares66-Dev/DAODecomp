#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

class CVirtualMachine {
public:
    int StackPopString(ECBase::ECString* out);
    int StackPushArray(const ScriptArray* array);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int SPLITSTRING(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00672EA0
int ScriptCommand::SPLITSTRING(int, int)
{
    ECBase::ECString s;
    ECBase::ECDynArray<ECBase::ECString> parts;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    s.Split((void*)L",", &parts);
    // the parts are not passed on: the result is a new empty string list (copied by ScriptArray and never freed)
    ScriptArray* p = new ScriptArray(new ScriptArray::StringArray());
    if (g_pVirtualMachine->StackPushArray(p) == 0)
        return -638;
    delete p;
    return 0;
}
