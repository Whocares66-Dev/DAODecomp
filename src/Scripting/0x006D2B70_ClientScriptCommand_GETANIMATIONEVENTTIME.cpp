#include "Animation/AnimationManager.h"
#include <windows.h>




class CVirtualMachine {
public:
    int StackPopString(ECBase::ECString* out);
    int StackPopInteger(int* out);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int GETANIMATIONEVENTTIME(int id, int nArgs);
};

// FUNCTION: 0x006D2B70
int ClientScriptCommand::GETANIMATIONEVENTTIME(int id, int nArgs)
{
    ECBase::ECString name;
    int frame = 0;
    if (g_VirtualMachine->StackPopString(&name) == 0) {
        return -0x27f;
    }
    if (g_VirtualMachine->StackPopInteger(&frame) == 0) {
        return -0x27f;
    }
    Animation::AnimationManager* mgr = Animation::AnimationManager::Get();
    float t = mgr->GetEventTime(name, frame);
    if (g_VirtualMachine->StackPushFloat(t) == 0) {
        return -0x27e;
    }
    return 0;
}
