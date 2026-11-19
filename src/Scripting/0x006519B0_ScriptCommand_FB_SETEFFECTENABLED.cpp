#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

namespace Renderer {
class FrameBufferEffect {
public:
    void SetEnabled(bool enabled);
};
class FrameBufferEffects {
public:
    FrameBufferEffect* Find(std::wstring* name);
};
}

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern Renderer::FrameBufferEffects* g_currentFrameBufferEffects;

class ScriptCommand {
public:
    int FB_SETEFFECTENABLED(int, int);
};

// FUNCTION: 0x006519B0
int ScriptCommand::FB_SETEFFECTENABLED(int, int)
{
    std::wstring name;
    int enabled;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&enabled) == 0)
        return -639;
    if (g_currentFrameBufferEffects != 0) {
        Renderer::FrameBufferEffect* fx = g_currentFrameBufferEffects->Find(&name);
        if (fx != 0)
            fx->SetEnabled(enabled != 0);
    }
    return 0;
}
