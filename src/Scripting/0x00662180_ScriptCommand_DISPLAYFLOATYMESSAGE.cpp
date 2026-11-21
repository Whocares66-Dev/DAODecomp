#include <windows.h>

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    ~wstring();
};
}

class CCObject {
public:
    int unk0;
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPopString(std::wstring* out);
    int StackPopInteger(int* out);
    int StackPopFloat(float* out);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

bool __cdecl IsObjectNearCameraFocus(CCObject* obj);

namespace Messages {
bool __cdecl Send(void* param_1, void* param_2);
}

class DisplayFloatyMessage {
public:
    int pad0[12];
    DisplayFloatyMessage(int object, const std::wstring& text, int style, int colour, float duration);
    ~DisplayFloatyMessage();
};

class ScriptCommand {
public:
    int DISPLAYFLOATYMESSAGE(int, int);
};

// FUNCTION: 0x00662180
int ScriptCommand::DISPLAYFLOATYMESSAGE(int, int argc)
{
    unsigned int objectId = 0xffffffff;
    std::wstring text;
    float duration = 0.0f;
    int style = 0;
    int colour = 0xffffff;
    CCObject* obj;

    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&text) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&style) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&colour) == 0)
        return -639;
    if (argc > 4) {
        if (g_pVirtualMachine->StackPopFloat(&duration) == 0)
            return -639;
    }
    obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0) {
        if (IsObjectNearCameraFocus(obj)) {
            Messages::Send(&DisplayFloatyMessage(objectId, text, style, colour, duration), (char*)obj + 0x18);
        }
    }
    return 0;
}





