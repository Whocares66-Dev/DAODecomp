#include "CVirtualMachine.h"
#include "Animation/AnimationManager.h"
#include <windows.h>

class ClientScriptCommand {
public:
    int GETANIMATIONLENGTH(int id, int nArgs);
};

// FUNCTION: 0x006D2A90
int ClientScriptCommand::GETANIMATIONLENGTH(int id, int nArgs)
{
    ECBase::ECString name;
    if (g_VirtualMachine->StackPopString(&name) == 0) {
        return -0x27f;
    }
    Animation::AnimationManager* mgr = Animation::AnimationManager::Get();
    float length = mgr->GetAnimationLength(name);
    if (g_VirtualMachine->StackPushFloat(length) == 0) {
        return -0x27e;
    }
    return 0;
}
