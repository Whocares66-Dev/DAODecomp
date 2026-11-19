#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
};

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

namespace GUI {
class GUIFloatyLayer {
public:
    void SignalDamage(void* object);
};
}

class FloatyLayer {
public:
    static GUI::GUIFloatyLayer* Get();
};

class Stub {
public:
    unsigned char GetByte_0xC();
};

unsigned char __cdecl IsObjectOnScreen(void* object, void* offset, int marginX, int marginY);

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SIGNALDAMAGE(int, int);
};

// FUNCTION: 0x00662310
int ScriptCommand::SIGNALDAMAGE(int, int)
{
    int a = -1;
    int b = -1;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    int object = g_clientExoApp->GetCreatureById(a);
    int object_00 = g_clientExoApp->GetCreatureById(b);
    if (object != 0 && object_00 != 0) {
        if (((Stub*)(object_00 + 0x4f8))->GetByte_0xC()) {
            if (((Stub*)(object + 0x4e8))->GetByte_0xC()) {
                if (IsObjectOnScreen((void*)object_00, 0, 0, 0)) {
                    if (!IsObjectOnScreen((void*)object, 0, 0, 0)) {
                        FloatyLayer::Get()->SignalDamage((void*)object);
                    }
                }
            }
        }
    }
    return 0;
}
