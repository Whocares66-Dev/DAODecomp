#include <windows.h>

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
private:
    wchar_t buf[8];
    int size;
    int res;
    int extra;
};
}

namespace Animation {
class AnimationManager {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void vslot3C();
    virtual void vslot40();
    virtual float vslot44(std::wstring* name);
    static AnimationManager* Get();
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int GETANIMATIONLENGTH(int id, int nArgs);
};

// FUNCTION: 0x006D2A90
int ClientScriptCommand::GETANIMATIONLENGTH(int id, int nArgs)
{
    std::wstring name;
    if (g_VirtualMachine->StackPopString(&name) == 0) {
        return -0x27f;
    }
    Animation::AnimationManager* mgr = Animation::AnimationManager::Get();
    float length = mgr->vslot44(&name);
    if (g_VirtualMachine->StackPushFloat(length) == 0) {
        return -0x27e;
    }
    return 0;
}
