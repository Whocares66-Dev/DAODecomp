#include <windows.h>
#include "ShowCraftingGUIMessage.h"  // verified class header (tools/adopt.py)

#include <new>

class ScopedCraftingMessage;
inline void* operator new(size_t, ScopedCraftingMessage* storage) throw() { return storage; }

class ScopedCraftingMessage {
public:
    int storage[sizeof(ShowCraftingGUIMessage) / sizeof(int)];
    __forceinline ScopedCraftingMessage(const int& value) {
        int savedValue = value;
        ShowCraftingGUIMessage* msg = new (this) ShowCraftingGUIMessage;
        msg->unk4 = savedValue;
    }
    ~ScopedCraftingMessage() {
        reinterpret_cast<Messages::Message*>(storage)->Message::~Message();
    }
};

namespace Messages {
bool Send(void* param_1, void* param_2);
}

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
        int value = param_1;
        if (value != 0) {
            ScopedCraftingMessage msg(value);
            void* gui = g_clientExoApp->guiSystem;
            Messages::Send(&msg, gui);
        }
    }
    return 0;
}
