#include <windows.h>

namespace Messages {
class Message {
public:
    Message();
    virtual int GetType();
    virtual Message* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read();
};
bool Send(void* param_1, void* param_2);
}

class ShowCraftingGUIMessage : public Messages::Message {
public:
    int value;
    ShowCraftingGUIMessage(int v) : value(v) {}
    virtual int GetType();
    virtual Messages::Message* Clone();
    virtual void InitType();
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    char pad0[0x158];
    void* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SHOWCRAFTINGGUI(int, int);
};

// FUNCTION: 0x00663AB0
int ScriptCommand::SHOWCRAFTINGGUI(int param_1, int)
{
    if (param_1 == 0x163) {
        param_1 = 0;
        int ok = g_pVirtualMachine->StackPopInteger(&param_1);
        if (ok == 0)
            return -639;
        if (param_1 != 0) {
            ShowCraftingGUIMessage msg(param_1);
            void* gui = g_clientExoApp->guiSystem;
            Messages::Send(&msg, gui);
        }
    }
    return 0;
}
